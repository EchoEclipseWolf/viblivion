#include "OnlineBrowser.h"
#ifndef __SWITCH__
#include "../../NativeMods/Catalog/Catalog.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <limits>

namespace settingsui::online {
namespace {
using ModCatalog::Listing;
enum class Page { Browse, Detail, Sources, EditSearch, EditSource };
Rml::ElementDocument *doc;
Rml::Element *panel;
ModBrowserServices services{};
Page page;
unsigned generation;
std::string search, category = "All", sort = "Featured", popup, chosenId, chosenSource, draft, focus,
                    detailReturnAction;
bool compatible = true, shifted = false;
int pageIndex = 0;
float catalogScroll = 0;
constexpr int pageSize = 24;
const std::vector<std::string> sorts = {"Featured", "Recently updated", "Most downloaded", "Newest", "Name"};
const std::vector<std::string> categories = {"All", "Gameplay", "Graphics", "Models", "UI", "Audio", "Utility"};
std::vector<std::string> actions, choices;
std::map<std::string, std::filesystem::path> images;

// The game renderer has rectangular scissoring. Draw the artwork on RmlUi's own
// rounded background mesh so its silhouette follows the RCSS radius at every scale.
class CatalogImage final : public Rml::Element {
public:
    using Rml::Element::Element;

private:
    Rml::Texture texture;
    Rml::Geometry geometry;
    std::optional<Rml::RenderBox> lastBox;

    void OnRender() override {
        const auto box = GetRenderBox(Rml::BoxArea::Content);
        const auto size = box.GetFillSize();
        if (size.x <= 0 || size.y <= 0)
            return;
        if (!lastBox || *lastBox != box) {
            auto *renderer = GetRenderManager();
            texture = renderer->LoadTexture(GetAttribute<Rml::String>("src", ""));
            Rml::Mesh mesh;
            Rml::MeshUtilities::GenerateBackground(mesh, box, Rml::ColourbPremultiplied(255, 255));
            for (auto &vertex : mesh.vertices)
                vertex.tex_coord = (vertex.position - box.GetFillOffset()) / size;
            geometry = renderer->MakeGeometry(std::move(mesh));
            lastBox = box;
        }
        if (texture.GetDimensions().x > 0)
            geometry.Render(GetAbsoluteOffset(Rml::BoxArea::Border), texture);
    }
};
std::string enc(const std::string &s) { return Rml::StringUtilities::EncodeRml(s); }
std::string lower(std::string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z')
            c += 32;
    return s;
}
std::string markup(const std::string &action, const std::string &style, const std::string &body) {
    actions.push_back(action);
    return "<div id='oc-" + action + "' data-online='" + action + "' class='" + style + "'>" + body + "</div>";
}
std::string button(std::string action, std::string label, std::string style = "") {
    return markup(action, "oc-btn " + style, enc(label));
}
std::string valueRow(std::string a, std::string k, std::string v) {
    return markup(a, "oc-choice", "<b>" + k + "</b><span class='oc-value'>" + enc(v) + "</span>");
}
std::string heading(std::string s) { return "<div class='oc-heading'>" + enc(s) + "</div>"; }
std::string muted(std::string s) { return "<div class='oc-muted'>" + enc(s) + "</div>"; }
std::string sizeText(uint64_t n) {
    if (!n)
        return {};
    std::ostringstream out;
    if (n >= 1048576)
        out << std::fixed << std::setprecision(1) << double(n) / 1048576 << " MiB";
    else if (n >= 1024)
        out << (n + 512) / 1024 << " KiB";
    else
        out << n << " B";
    return out.str();
}
std::string countText(uint64_t n) {
    if (n < 1000)
        return std::to_string(n);
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << (n >= 1000000 ? double(n) / 1000000 : double(n) / 1000)
        << (n >= 1000000 ? "m" : "k");
    return out.str();
}
std::string downloadCount(const Listing &entry, bool detail) {
    if (!entry.downloadsKnown)
        return detail ? "GitHub release" : "";
    return "&#8595; " + countText(entry.downloads) + (detail ? " downloads" : "");
}
std::string relativeDate(const std::string &date) {
    if (date.size() != 10)
        return date;
    std::tm published{};
    std::istringstream in(date);
    in >> std::get_time(&published, "%Y-%m-%d");
    if (in.fail())
        return date;
#ifdef _WIN32
    auto timestamp = _mkgmtime(&published);
#else
    auto timestamp = timegm(&published);
#endif
    if (timestamp < 0)
        return date;
    auto days = (std::time(nullptr) / 86400) - (timestamp / 86400);
    if (days < 0)
        return date;
    if (!days)
        return "today";
    if (days == 1)
        return "yesterday";
    auto ago = [](long long n, const char *unit) {
        return std::to_string(n) + " " + unit + (n == 1 ? " ago" : "s ago");
    };
    if (days < 7)
        return ago(days, "day");
    if (days < 30)
        return ago(days / 7, "week");
    if (days < 365)
        return ago(days / 30, "month");
    return ago(days / 365, "year");
}
std::string glyph(const char *code) { return std::string("<span class='oc-glyph'>&#x") + code + ";</span>"; }
std::string iconButton(const std::string &action, const char *code, const std::string &label,
                       const std::string &style = "") {
    return markup(action, "oc-btn oc-icon-btn " + style, glyph(code) + "<span>" + enc(label) + "</span>");
}
std::string image(const Listing &e, bool banner) {
    auto file = ModCatalog::Artwork(e, banner);
    if (file.empty())
        return banner ? "" : "&#xe87b;";
    auto key = "catalogimg-" + file.stem().string();
    images[key] = file;
    return std::string("<catalog-image ") + (banner ? "class='oc-cover' " : "") + "src='" + key + "'/>";
}
std::string art(const Listing &e) { return image(e, true) + "<div class='oc-fade'></div>"; }
std::string emblem(const Listing &e) { return "<div class='oc-emblem'>" + image(e, false) + "</div>"; }
std::string categoryTag(const Listing &e) { return "<div class='oc-category'>" + enc(e.category) + "</div>"; }
std::string status() {
    auto &s = ModCatalog::State().status;
    return s.empty() ? "" : "<div class='oc-status'>" + enc(s) + "</div>";
}
int selected() {
    const auto &entries = ModCatalog::State().mods;
    for (int i = 0; i < int(entries.size()); ++i)
        if (entries[i].id == chosenId && entries[i].source == chosenSource)
            return i;
    return -1;
}
std::vector<int> results() {
    auto &state = ModCatalog::State();
    std::vector<int> ids;
    std::map<std::string, size_t> used;
    for (int i = 0; i < int(state.mods.size()); ++i) {
        auto &e = state.mods[i];
        if (compatible && e.url.empty())
            continue;
        auto pair = used.emplace(e.id, ids.size());
        if (pair.second)
            ids.push_back(i);
        else {
            auto pinned = state.installed.find(e.id);
            if (pinned != state.installed.end() && e.source == pinned->second.source)
                ids[pair.first->second] = i;
        }
    }
    auto query = lower(search);
    ids.erase(
        std::remove_if(ids.begin(), ids.end(),
                       [&](int i) {
                           auto &e = state.mods[i];
                           return (category != "All" && category != e.category) ||
                                  lower(e.name + " " + e.author + " " + e.id + " " + e.summary).find(query) ==
                                      std::string::npos;
                       }),
        ids.end());
    if (sort != "Featured")
        std::stable_sort(ids.begin(), ids.end(), [&](int i, int k) {
            auto &a = state.mods[i];
            auto &b = state.mods[k];
            if (sort == "Most downloaded")
                return a.downloads > b.downloads;
            if (sort == "Recently updated")
                return a.updated > b.updated;
            if (sort == "Newest")
                return a.published > b.published;
            return lower(a.name) < lower(b.name);
        });
    return ids;
}
std::string dropdown(std::string key, std::string label, std::string value,
                     const std::vector<std::string> &options) {
    auto h = markup(key, "oc-choice",
                    "<b>" + label + "</b><div class='oc-tools'><span>" + enc(value) + "</span>" +
                        glyph(popup == key ? "e5ce" : "e5cf") + "</div>");
    if (popup != key)
        return h;
    choices = options;
    h = "<div class='oc-filter open'>" + h + "<div class='oc-pop'>";
    for (size_t i = 0; i < options.size(); ++i)
        h += iconButton("pick" + std::to_string(i), options[i] == value ? "e5ca" : "0020", options[i],
                        options[i] == value ? "chosen" : "");
    return h + "</div></div>";
}
std::string browse() {
    auto &state = ModCatalog::State();
    auto cats = categories;
    for (auto &e : state.mods)
        if (std::find(cats.begin(), cats.end(), e.category) == cats.end())
            cats.push_back(e.category);
    auto rail = heading("Browse Mods") + button("repositories", "Repositories");
    rail += valueRow("search", "Search", search);
    rail += dropdown("category", "Category", category, cats);
    rail += dropdown("sort", "Sort by", sort, sorts);
    rail += valueRow("compatible", "Compatible only", compatible ? "On" : "Off");
    auto rows = results();
    int pages = std::max(1, (int(rows.size()) + pageSize - 1) / pageSize);
    pageIndex = std::clamp(pageIndex, 0, pages - 1);
    auto h =
        "<div class='oc-layout'><div class='oc-rail'>" + rail + "</div><div class='oc-results'><div>" +
        heading(category == "All" ? "All mods" : category + " mods") +
        muted(std::to_string(rows.size()) + (rows.size() == 1 ? " mod" : " mods") + " · sorted by " + sort) +
        "</div>" + status() + "<div class='oc-scroll' id='oc-scroll'><div class='oc-grid'>";
    for (int n = pageIndex * pageSize; n < std::min(int(rows.size()), (pageIndex + 1) * pageSize); ++n) {
        int i = rows[n];
        auto &e = state.mods[i];
        const bool installed = state.installed.count(e.id) || modbrowser::HasPackage(e.id);
        const char* label = installed ? "<span class='oc-installed'>Installed</span>" : "";
        auto content = "<div class='oc-art'>" + art(e) + emblem(e) +
                       "</div><div class='oc-body'><span class='oc-stamp oc-muted'>" +
                       enc(relativeDate(e.updated)) + "</span>" + categoryTag(e) +
                       "<div class='oc-card-title'>" + enc(e.name) + "</div><div class='oc-by'>by " +
                       enc(e.author) + "</div><div class='oc-summary'>" + enc(e.summary) +
                       "</div><div class='oc-line'><div class='oc-tools'>" + label +
                       "<span>" + downloadCount(e, false) + "</span></div><span>" +
                       sizeText(e.bytes) + "</span></div></div>";
        h += markup("card" + std::to_string(i), "oc-card", content);
    }
    if (rows.empty() && !state.busy)
        h += muted(state.mods.empty() ? "No mods available. Check your sources or refresh the catalog."
                                      : "No mods match these filters.");
    return h + "</div></div><div class='oc-pager'>" +
           (pageIndex ? button("prev", "Previous") : "<div class='oc-btn oc-disabled'>Previous</div>") +
           muted("Page " + std::to_string(pageIndex + 1) + " of " + std::to_string(pages)) +
           (pageIndex + 1 < pages ? button("next", "Next") : "<div class='oc-btn oc-disabled'>Next</div>") +
           "</div></div></div>";
}
std::string description(const Listing &entry) {
    std::istringstream lines(entry.description.empty() ? entry.summary : entry.description);
    std::string line, html, paragraph;
    auto flush = [&] {
        if (!paragraph.empty())
            html += "<div class='oc-paragraph'>" + enc(paragraph) + "</div>";
        paragraph.clear();
    };
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty()) {
            flush();
            continue;
        }
        size_t prefix = line.rfind("## ", 0) == 0 ? 3 : line.rfind("# ", 0) == 0 ? 2 : 0;
        if (prefix) {
            flush();
            html += "<div class='oc-subhead'>" + enc(line.substr(prefix)) + "</div>";
        } else if (line.rfind("- ", 0) == 0) {
            flush();
            html += "<div class='oc-bullet'>&#8226;  " + enc(line.substr(2)) + "</div>";
        } else {
            if (!paragraph.empty())
                paragraph += " ";
            paragraph += line;
        }
    }
    flush();
    return html;
}
std::string detail(int i) {
    auto &state = ModCatalog::State();
    auto &e = state.mods[i];
    auto p = state.installed.find(e.id);
    bool installed = p != state.installed.end() && p->second.source == e.source && p->second.digest == e.digest;
    auto install = e.url.empty()                  ? "Unavailable"
                   : installed                    ? "Installed"
                   : p == state.installed.end()   ? "Install"
                   : p->second.source == e.source ? "Update"
                                                  : "Use this source";
    auto h = "<div class='oc-detail' id='oc-scroll'><div class='oc-hero'>" + art(e) +
             "<div class='oc-tools oc-top'>" + iconButton("back", "e5c4", "Back");
    if (services.openUrl)
        h += iconButton("web", "e89e", "Open in browser");
    h += "</div><div class='oc-hero-info'>" + emblem(e) + "<div class='oc-identity'>" + categoryTag(e) +
         "<div class='oc-title'>" + enc(e.name) + " <span class='oc-version'>v" + enc(e.version) +
         "</span></div>" + muted("by " + e.author) + "</div><div>" +
         (state.busy || installed || e.url.empty()
              ? "<div class='oc-btn oc-install oc-disabled'>" + enc(install) + "</div>"
              : iconButton("install", "f090", install, "oc-install")) +
         muted(sizeText(e.bytes)) + "</div></div></div><div class='oc-detail-body'>" +
         "<div class='oc-muted'>" + downloadCount(e, true) + "</div>" + status() +
         "<div class='oc-columns'><div class='oc-prose'>" + description(e) + "</div><div class='oc-facts'>";
    for (auto fact : std::vector<std::pair<std::string, std::string>>{
             {"Version", e.version}, {"Last updated", e.updated}, {"Category", e.category}})
        if (!fact.second.empty())
            h += "<div class='oc-line'><b>" + fact.first + "</b><span>" + enc(fact.second) + "</span></div>";
    h += muted(e.source);
    for (size_t n = 0; n < state.mods.size(); ++n)
        if (state.mods[n].id == e.id && int(n) != i)
            h += button("variant" + std::to_string(n), state.mods[n].source + " · v" + state.mods[n].version);
    return h + "</div></div></div></div>";
}
std::string sources() {
    auto &v = ModCatalog::State();
    auto h = "<div class='oc-settings' id='oc-scroll'>" + heading("Repositories") +
             iconButton("back", "e5c4", "Back to mods");
    h += button("refresh", "Refresh catalog") + status() + heading("Catalog sources") +
             valueRow("community", "Community catalog", v.community ? "On" : "Off");
    for (size_t i = 0; i < v.sources.size(); ++i)
        h += button("remove" + std::to_string(i), "Remove  " + v.sources[i]);
    h += button("add", "Add GitHub repository");
    bool firstUpdate = true;
    for (size_t i = 0; i < v.mods.size(); ++i) {
        const auto &e = v.mods[i];
        auto it = v.installed.find(e.id);
        if (it == v.installed.end() || it->second.source != e.source || e.url.empty() ||
            it->second.digest == e.digest)
            continue;
        if (firstUpdate) {
            h += heading("Available updates");
            firstUpdate = false;
        }
        h += button("update" + std::to_string(i), e.name + " · v" + e.version);
    }
    return h +
           muted("Choose a mod’s source on its detail page. Installed versions stay selected until you change "
                 "them.") +
           "</div>";
}
const std::string keys = "abcdefghijklmnopqrstuvwxyz0123456789-._/# ";
std::string editPage() {
    auto h = "<div class='oc-settings'>" +
             heading(page == Page::EditSource ? "Add GitHub repository" : "Search mods") +
             (page == Page::EditSource ? muted("owner/repository or owner/repository#branch")+status() : "") +
             "<div class='oc-editor'>" + enc(draft) + "&#x258f;</div><div class='oc-tools'>" +
             button("apply", page == Page::EditSource ? "Add repository" : "Search") +
             button("cancel", "Cancel");
    if (services.clipboard)
        h += button("paste", "Paste");
    h += button("erase", "Backspace") + button("shift", shifted ? "Lowercase" : "Uppercase") +
         "</div><div class='oc-keys'>";
    for (size_t i = 0; i < keys.size(); ++i) {
        char c = keys[i];
        if (shifted && c >= 'a' && c <= 'z')
            c -= 32;
        h += button("letter" + std::to_string(i), c == ' ' ? "␣" : std::string(1, c));
    }
    return h + "</div></div>";
}
void highlight(bool scroll) {
    if (std::find(actions.begin(), actions.end(), focus) == actions.end())
        focus = actions.empty() ? "" : actions.front();
    for (const auto &a : actions)
        if (auto *node = panel->GetElementById("oc-" + a)) {
            node->SetClass("focused", a == focus);
            if (scroll && a == focus)
                node->ScrollIntoView({Rml::ScrollAlignment::Nearest});
        }
}
void render(bool reset = false) {
    if (!doc)
        return;
    auto old = panel->GetElementById("oc-scroll");
    float scroll = old && !reset ? old->GetScrollTop() : 0;
    actions.clear();
    choices.clear();
    if (page == Page::Detail && selected() < 0)
        page = Page::Browse;
    std::string h;
    if (page == Page::Browse)
        h = browse();
    else if (page == Page::Detail)
        h = detail(selected());
    else if (page == Page::Sources)
        h = sources();
    else
        h = editPage();
    actions.push_back("close");
    h += "<button id='oc-close' class='window-close' data-online='close' aria-label='Close online mods'>&#215;</button>";
    panel->SetInnerRML(h);
    if (auto *sc = panel->GetElementById("oc-scroll"))
        sc->SetScrollTop(scroll);
    highlight(false);
    generation = ModCatalog::State().generation;
}
void setPage(Page p, std::string nextFocus) {
    if (page == Page::Browse) {
        if (auto *sc = panel->GetElementById("oc-scroll"))
            catalogScroll = sc->GetScrollTop();
    }
    page = p;
    focus = std::move(nextFocus);
    popup.clear();
    render(true);
    if (page == Page::Browse)
        if (auto *sc = panel->GetElementById("oc-scroll"))
            sc->SetScrollTop(catalogScroll);
}
} // namespace
void Open(Rml::ElementDocument *document, ModBrowserServices api) {
    static Rml::ElementInstancerGeneric<CatalogImage> catalogImage;
    Rml::Factory::RegisterElementInstancer("catalog-image", &catalogImage);
    doc = document;
    services = api;
    panel = doc->GetElementById("online");
    doc->SetClass("online-open", true);
    page = Page::Browse;
    focus = "search";
    catalogScroll = 0;
    popup.clear();
    if (!ModCatalog::State().generation)
        ModCatalog::Refresh();
    render(true);
}
void Close() {
    if (!doc)
        return;
    doc->SetClass("online-open", false);
    panel->SetInnerRML("");
    doc = nullptr;
    panel = nullptr;
    actions.clear();
    images.clear();
}
bool Active() { return doc != nullptr; }
bool Back() {
    if (!doc)
        return false;
    if (!popup.empty()) {
        focus = popup;
        popup.clear();
        render();
        return true;
    }
    if (page == Page::Detail)
        setPage(detailReturnAction.rfind("update", 0) == 0 ? Page::Sources : Page::Browse, detailReturnAction);
    else if (page == Page::Sources)
        setPage(Page::Browse, "repositories");
    else if (page == Page::EditSource)
        setPage(Page::Sources, "add");
    else if (page == Page::EditSearch)
        setPage(Page::Browse, "search");
    else
        Close();
    return true;
}
void Click(const std::string &a) {
    if (!doc)
        return;
    if (a == "close") {
        Close();
        return;
    }
    if (a == "back" || a == "cancel") {
        Back();
        return;
    }
    if (a.rfind("update", 0) == 0) {
        auto i = std::stoul(a.substr(6));
        auto &mods = ModCatalog::State().mods;
        if (i < mods.size()) {
            chosenId = mods[i].id;
            chosenSource = mods[i].source;
            detailReturnAction = a;
            setPage(Page::Detail, "back");
        }
        return;
    }
    if (a == "repositories") {
        setPage(Page::Sources, "back");
        return;
    }
    auto &v = ModCatalog::State();
    if (a == "refresh") {
        ModCatalog::Refresh();
        render();
        return;
    }
    if (a == "community") {
        ModCatalog::Community(!v.community);
        render();
        return;
    }
    if (a.rfind("remove", 0) == 0) {
        auto i = std::stoul(a.substr(6));
        if (i < v.sources.size())
            ModCatalog::RemoveSource(v.sources[i]);
        render();
        return;
    }
    if (a == "search" || a == "add") {
        draft = a == "search" ? search : "";
        shifted = false;
        setPage(a == "search" ? Page::EditSearch : Page::EditSource, "apply");
        return;
    }
    if (a == "apply") {
        if (page == Page::EditSource) {
            if (ModCatalog::AddSource(draft)) setPage(Page::Sources, "add");
            else render();
        } else {
            search = draft;
            pageIndex = 0;
            catalogScroll = 0;
            setPage(Page::Browse, "search");
        }
        return;
    }
    if (a == "paste" && services.clipboard)
        draft = services.clipboard().substr(0, 256);
    else if (a == "erase" && !draft.empty())
        draft.pop_back();
    else if (a == "shift")
        shifted = !shifted;
    else if (a.rfind("letter", 0) == 0) {
        size_t i = std::stoul(a.substr(6));
        if (i < keys.size() && draft.size() < 256) {
            char c = keys[i];
            draft += (shifted && c >= 'a' && c <= 'z') ? char(c - 32) : c;
        }
    } else if (a == "category" || a == "sort") {
        popup = popup == a ? "" : a;
    } else if (a.rfind("pick", 0) == 0) {
        auto i = std::stoul(a.substr(4));
        if (i >= choices.size())
            return;
        (popup == "sort" ? sort : category) = choices[i];
        focus = popup;
        popup.clear();
        pageIndex = 0;
        render(true);
        return;
    } else if (a == "compatible") {
        compatible = !compatible;
        pageIndex = 0;
        render(true);
        return;
    } else if (a == "prev" || a == "next") {
        pageIndex += a == "prev" ? -1 : 1;
        render(true);
        return;
    } else if (a.rfind("card", 0) == 0 || a.rfind("variant", 0) == 0) {
        bool card = a[0] == 'c';
        auto i = std::stoul(a.substr(card ? 4 : 7));
        if (i >= v.mods.size())
            return;
        if (card)
            detailReturnAction = a;
        chosenId = v.mods[i].id;
        chosenSource = v.mods[i].source;
        setPage(Page::Detail, "back");
        return;
    } else if (a == "install" && selected() >= 0)
        ModCatalog::Install(v.mods[selected()]);
    else if (a == "web" && services.openUrl && selected() >= 0)
        services.openUrl(ModCatalog::RepositoryUrl(chosenSource));
    focus = a;
    render();
}
bool Text(unsigned key) {
    if (!doc || (page != Page::EditSearch && page != Page::EditSource))
        return false;
    if (key == 13) {
        Click("apply");
        return true;
    }
    if (key == 8 || key == 0x80000000) {
        Click("erase");
        return true;
    }
    if (key >= 32 && key < 127) {
        if (draft.size() < 256)
            draft += char(key);
        render();
        return true;
    }
    return false;
}
void Navigate(Key key) {
    if (key == Key::Confirm) {
        Click(focus);
        return;
    }
    if (!popup.empty() && !choices.empty()) {
        int i = focus.rfind("pick", 0) == 0 ? std::stoi(focus.substr(4)) : -1;
        if (key == Key::Up && i <= 0)
            focus = popup;
        else if (key == Key::Down || key == Key::Up)
            focus = "pick" +
                    std::to_string(std::clamp(i + (key == Key::Down ? 1 : -1), 0, int(choices.size()) - 1));
        else {
            focus = popup;
            popup.clear();
            render();
        }
        highlight(false);
        return;
    }
    if (key == Key::SwitchTab || key == Key::PreviousTab) {
        auto i = std::find(actions.begin(), actions.end(), focus) - actions.begin();
        focus = actions[(i + actions.size() + (key == Key::SwitchTab ? 1 : -1)) % actions.size()];
        highlight(true);
        return;
    }
    auto *from = panel->GetElementById("oc-" + focus);
    if (!from)
        return;
    bool vertical = key == Key::Down || key == Key::Up;
    int sign = key == Key::Down || key == Key::Right ? 1 : -1;
    auto center = [](Rml::Element *e) {
        return Rml::Vector2f(e->GetAbsoluteLeft() + e->GetOffsetWidth() / 2,
                             e->GetAbsoluteTop() + e->GetOffsetHeight() / 2);
    };
    auto start = center(from);
    std::string best;
    float score = std::numeric_limits<float>::max();
    for (auto &a : actions) {
        if (a == focus)
            continue;
        auto *to = panel->GetElementById("oc-" + a);
        if (!to)
            continue;
        auto d = center(to) - start;
        float ahead = sign * (vertical ? d.y : d.x), side = std::abs(vertical ? d.x : d.y);
        if (ahead < 1 || side > ahead * 3)
            continue;
        float cost = ahead + side * 4;
        if (cost < score) {
            score = cost;
            best = a;
        }
    }
    if (!best.empty()) {
        focus = best;
        highlight(true);
    } else if (vertical)
        if (auto *sc = panel->GetElementById("oc-scroll"))
            sc->SetScrollTop(sc->GetScrollTop() + sign * 100);
}
void Update() {
    if (doc && generation != ModCatalog::State().generation)
        render();
}
Texture Image(const Rml::String &name, Rml::Vector2i &size) {
    auto prefix = name.rfind("catalogimg-");
    if (prefix == name.npos)
        return 0;
    auto found = images.find(name.substr(prefix));
    return found == images.end() ? 0 : modbrowser::LoadPng(found->second, size, 2048);
}
} // namespace settingsui::online
#else
namespace settingsui::online {
void Open(Rml::ElementDocument *, ModBrowserServices) {}
void Close() {}
bool Active() { return false; }
bool Back() { return false; }
bool Text(unsigned) { return false; }
void Click(const std::string &) {}
void Navigate(Key) {}
void Update() {}
Texture Image(const Rml::String &, Rml::Vector2i &) { return 0; }
} // namespace settingsui::online
#endif

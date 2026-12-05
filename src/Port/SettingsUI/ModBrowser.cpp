#include "ModBrowser.h"
#include "../../NativeMods/Shortcuts.h"
#include "../../NativeMods/ModSettings.h"
#include <RmlUi/Core/StringUtilities.h>
#include "lodepng.h"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>

namespace settingsui { namespace modbrowser {
namespace {
using NativeMods::MenuOption;
using NativeMods::MenuPackage;
using Clock = std::chrono::steady_clock;
enum Control { Reload, Toggle, Logs, FirstOption };
Rml::Element *list = nullptr, *detail = nullptr;
std::vector<MenuPackage>* packages = nullptr;
LogReader readLogs = nullptr;
int selected = 0, focus = Reload;
bool inDetail = false, showingLogs = false, capturing = false;
std::vector<std::string> lines;
Clock::time_point nextLogRead;
std::string selectedId;
bool* preferMods = nullptr;
bool prioritySelected() { return selected == int(packages->size()); }
std::string priorityLabel() { return *preferMods ? "Prefer F11 mods" : "Prefer game assets"; }

std::string escape(const std::string& s) { return Rml::StringUtilities::EncodeRml(s); }
MenuPackage& current() { return packages->at(selected); }
bool isSwitch(const MenuOption& o) { return o.minimum == 0 && o.maximum == 1 && o.suffix.empty(); }

std::string badge(const MenuPackage& p)
{
    std::string label, style;
    if (p.reload) { label = "Reload on close"; style = "pending"; }
    else if (p.live) {
        const bool active = p.status == "Active";
        label = active == p.enabled ? (active ? "Active" : "Disabled") : (p.enabled ? "On when closed" : "Off when closed");
        style = active == p.enabled ? (active ? "active" : "") : "pending";
    } else if (p.status == "Active" || p.status == "Disabled at startup") {
        const bool active = p.status == "Active";
        label = active == p.enabled ? (active ? "Active" : "Disabled") : (p.enabled ? "On next launch" : "Off next launch");
        style = active == p.enabled ? (active ? "active" : "") : "pending";
    } else { label = "Failed"; style = "failed"; }
    return "<mod-status class='" + style + "'>" + label + "</mod-status>";
}

std::string meta(const MenuPackage& p, bool card)
{
    std::string text;
    if (!p.author.empty()) text = (card ? "" : "by ") + escape(p.author) + " &#183; ";
    if (card && !p.version.empty()) text += "v" + escape(p.version) + " &#183; ";
    return "<mod-meta>" + text + badge(p) + "</mod-meta>";
}

void cards()
{
    std::string html;
    for (size_t i = 0; i < packages->size(); ++i) {
        const auto& p = (*packages)[i];
        const bool chosen = int(i) == selected;
        html += "<mod-entry id='card-" + std::to_string(i) + "' data-mod='" + std::to_string(i) + "' class='"
            + (chosen ? (inDetail ? "current" : "current focused") : "") + "'><mod-icon>";
        if (p.iconPath.empty()) html += "&#xe87b;";
        else html += "<img src='modicon-" + std::to_string(i) + "'/>";
        html += "</mod-icon><mod-info><mod-name>" + escape(p.name) + "</mod-name>" + meta(p, true);
        if (!p.description.empty()) html += "<mod-summary>" + escape(p.description) + "</mod-summary>";
        html += "</mod-info></mod-entry>";
    }
    const auto index = std::to_string(packages->size());
    html += "<mod-entry id='card-" + index + "' data-mod='" + index + "' class='"
        + (prioritySelected() ? (inDetail ? "current" : "current focused") : "")
        + "'><mod-icon>&#xe429;</mod-icon><mod-info><mod-name>Asset priority</mod-name><mod-meta>"
        + priorityLabel() + "</mod-meta></mod-info></mod-entry>";
    const float scroll = list->GetScrollTop();
    list->SetInnerRML(html);
    list->SetScrollTop(scroll);
    if (!inDetail)
        list->GetElementById("card-" + std::to_string(selected))->ScrollIntoView({Rml::ScrollAlignment::Nearest});
}

std::string toolbar(const MenuPackage& p)
{
    const char* hints[] = {p.reload ? "Cancel pending reload" : p.reloadable ? "Reload on close" : "Reload requires a restart",
        p.live ? (p.enabled ? "Disable on close" : "Enable on close") : (p.enabled ? "Disable next launch" : "Enable next launch"), "Package logs"};
    const char* glyphs[] = {"&#xe5d5;", p.enabled ? "&#xe034;" : "&#xe037;", "&#xe26c;"};
    std::string html = "<mod-toolbar>";
    for (int i = Reload; i <= Logs; ++i) {
        const bool available = i == Reload ? p.reloadable && p.enabled : i != Toggle || !p.id.empty();
        const auto index = std::to_string(i);
        html += "<button class='mod-action" + std::string(inDetail && focus == i ? " focused" : "")
            + (available ? "" : " unavailable") + "' data-control='" + index + "' id='control-" + index
            + "' title='" + hints[i] + "' aria-label='" + hints[i] + "'>" + glyphs[i] + "</button>";
    }
    html += "<span id='action-hint' class='action-hint'>";
    if (inDetail && focus <= Logs) html += hints[focus];
    return html + "</span></mod-toolbar>";
}

std::string valueText(const MenuOption& o)
{
    if (o.binding) return escape(NativeMods::chordLabel(o.value));
    return isSwitch(o) ? (o.value ? "On" : "Off") : std::to_string(o.value) + escape(o.suffix);
}

std::string optionRow(const MenuOption& o, int index)
{
    const auto n = std::to_string(index);
    const auto adjust = [&](int dir, const char* symbol) {
        return "<button class='mod-adjust' data-control='" + n + "' data-dir='" + std::to_string(dir) + "'>" + symbol + "</button>";
    };
    const bool toggle = o.binding || isSwitch(o);
    return "<select-button class='mod-option" + std::string(inDetail && focus == index ? " focused" : "") + (o.binding ? " binding" : "")
        + "' id='control-" + n + "' data-control='" + n + "'><key>" + escape(o.label) + "</key>"
        + (toggle ? "" : adjust(-1, "&#8722;")) + "<value id='value-" + n + "'>" + valueText(o) + "</value>"
        + (toggle ? "" : adjust(1, "+")) + "</select-button>";
}

void inspector(bool resetScroll)
{
    if (prioritySelected()) {
        detail->SetInnerRML("<mod-title>Asset priority</mod-title><mod-description>When a mod supplies a file the game also has, "
            "choose which copy to load. Changes apply when you close F11.</mod-description>"
            "<select-button id='control-0' data-control='0' class='mod-option" + std::string(inDetail ? " focused" : "")
            + "'><key>Asset priority</key><value>" + priorityLabel() + "</value></select-button>");
        if (resetScroll) detail->SetScrollTop(0);
        return;
    }
    const float scroll = resetScroll ? 0 : detail->GetScrollTop();
    const auto& p = current();
    std::string html;
    if (showingLogs) {
        html = "<button class='mod-back focused' data-control='2' title='Back' aria-label='Back'>&#xe5c4;</button>"
            "<mod-title>" + escape(p.name) + " <mod-version>Logs</mod-version></mod-title>";
        if (lines.empty()) html += "<mod-description>No messages this session.</mod-description>";
        for (auto it = lines.rbegin(); it != lines.rend(); ++it) html += "<mod-log-line>" + escape(*it) + "</mod-log-line>";
    } else {
        html = toolbar(p) + "<mod-title>" + escape(p.name);
        if (!p.version.empty()) html += " <mod-version>v" + escape(p.version) + "</mod-version>";
        html += "</mod-title>" + meta(p, false);
        if (!p.description.empty()) html += "<mod-description>" + escape(p.description) + "</mod-description>";
        if (p.status != "Active" && p.status != "Off" && p.status != "Disabled at startup")
            html += "<mod-description>" + escape(p.status) + "</mod-description>";
        if (!p.options.empty()) html += "<section-heading>Options</section-heading>";
        for (size_t i = 0; i < p.options.size(); ++i) html += optionRow(p.options[i], FirstOption + int(i));
    }
    detail->SetInnerRML(html);
    detail->SetScrollTop(scroll);
    if (inDetail && !showingLogs)
        if (auto* row = detail->GetElementById("control-" + std::to_string(focus)))
            row->ScrollIntoView({Rml::ScrollAlignment::Nearest});
}

void selectMod(int index)
{
    if (auto* old = list->GetElementById("card-" + std::to_string(selected))) {
        old->SetClass("current", false);
        old->SetClass("focused", false);
    }
    selected = index;
    selectedId = prioritySelected() ? "@host" : current().logKey;
    inDetail = showingLogs = false;
    focus = Reload;
    auto* card = list->GetElementById("card-" + std::to_string(selected));
    card->SetClass("current", true);
    card->SetClass("focused", true);
    card->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    inspector(true);
}

void updateFocus()
{
    list->GetElementById("card-" + std::to_string(selected))->SetClass("focused", !inDetail);
    const int count = prioritySelected() ? 1 : FirstOption + int(current().options.size());
    for (int i = 0; i < count; ++i) {
        auto* control = detail->GetElementById("control-" + std::to_string(i));
        control->SetClass("focused", inDetail && i == focus);
        if (inDetail && i == focus) control->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    }
    Hover(nullptr);
}

void activate(int dir)
{
    if (prioritySelected()) {
        *preferMods = !*preferMods;
        cards();
        inspector(false);
        return;
    }
    auto& p = current();
    if (focus == Logs) {
        showingLogs = !showingLogs;
        lines = readLogs(p.logKey);
        nextLogRead = Clock::now() + std::chrono::milliseconds(500);
    } else if (focus == Reload) {
        if (p.reloadable && p.enabled) p.reload = !p.reload;
    } else if (focus == Toggle) {
        if (!p.id.empty()) { p.enabled = !p.enabled; if (!p.enabled) p.reload = false; }
    } else {
        auto& o = p.options.at(focus - FirstOption);
        if (o.binding) {
            capturing = true;
            detail->GetElementById("value-" + std::to_string(focus))->SetInnerRML("Press key &#183; Esc cancels");
            return;
        }
        o.value = isSwitch(o) ? !o.value : std::clamp(o.value + dir * o.step, o.minimum, o.maximum);
        detail->GetElementById("value-" + std::to_string(focus))->SetInnerRML(valueText(o));
        updateFocus();
        return;
    }
    cards();
    inspector(focus == Logs);
}
}

void Open(Rml::Element* sidebar, Rml::Element* inspectorPane, std::vector<MenuPackage>& mods, LogReader logs, bool& preferModAssets)
{
    preferMods = &preferModAssets;
    list = sidebar; detail = inspectorPane; packages = &mods; readLogs = logs;
    auto it = std::find_if(mods.begin(), mods.end(), [](const MenuPackage& p) { return p.logKey == selectedId; });
    selected = selectedId == "@host" ? int(mods.size()) : it == mods.end() ? 0 : int(it - mods.begin());
    cards();
    selectMod(selected);
}

bool WaitingForKey() { return capturing; }

void BindKey(unsigned chord)
{
    if (!capturing) return;
    auto& option = current().options.at(focus - FirstOption);
    const unsigned scan = chord & 255;
    if (scan == 0x0e) chord = 0; // Backspace clears the binding.
    if (scan != 1) {
        if (NativeMods::chordLabel(chord).empty()) return;
        for (auto& package : *packages) {
            for (auto& other : package.options) {
                if (chord && &other != &option && other.binding && other.value == int(chord)) {
                    detail->GetElementById("value-" + std::to_string(focus))->SetInnerRML("In use &#183; press key");
                    return;
                }
            }
        }
        option.value = chord;
    }
    capturing = false;
    inspector(false);
}

void Close()
{
    capturing = false;
    list = detail = nullptr;
    packages = nullptr;
    preferMods = nullptr;
    lines.clear();
    inDetail = showingLogs = false;
}

void Hover(Rml::Element* target)
{
    if (!detail || showingLogs) return;
    auto* hint = detail->GetElementById("action-hint");
    if (!hint) return;
    while (target && !target->IsClassSet("mod-action")) target = target->GetParentNode();
    if (!target && inDetail && focus <= Logs) target = detail->GetElementById("control-" + std::to_string(focus));
    hint->SetInnerRML(target ? escape(target->GetAttribute<Rml::String>("title", "")) : "");
}

void Click(Rml::Element* target)
{
    if (capturing || !packages) return;
    if (target->HasAttribute("data-mod")) { selectMod(target->GetAttribute<int>("data-mod", 0)); return; }
    inDetail = true;
    focus = target->GetAttribute<int>("data-control", Reload);
    activate(target->GetAttribute<int>("data-dir", 1));
}

void Navigate(Key key)
{
    if (capturing || !packages) return;
    if (showingLogs) {
        if (key == Key::Left || key == Key::Confirm) Back();
        else if (key == Key::Up || key == Key::Down) detail->SetScrollTop(detail->GetScrollTop() + (key == Key::Up ? -60.f : 60.f));
        return;
    }
    if (!inDetail) {
        if (key == Key::Up || key == Key::Down)
            selectMod(std::clamp(selected + (key == Key::Down ? 1 : -1), 0, int(packages->size())));
        else if (key == Key::Confirm || key == Key::Right) { inDetail = true; focus = Reload; updateFocus(); }
        return;
    }
    if (prioritySelected()) {
        if (key == Key::Confirm || key == Key::Right) activate(1);
        else if (key == Key::Left || key == Key::Up) { inDetail = false; updateFocus(); }
        return;
    }
    const int end = Logs + int(current().options.size());
    if (key == Key::Confirm) { activate(1); return; }
    if (focus >= FirstOption && (key == Key::Left || key == Key::Right)) { activate(key == Key::Left ? -1 : 1); return; }
    if (key == Key::Up) {
        if (focus <= Logs) inDetail = false;
        else focus = focus == FirstOption ? Reload : focus - 1;
    } else if (key == Key::Down) {
        if (focus < end) focus = focus <= Logs ? std::min(int(FirstOption), end) : focus + 1;
    } else if (key == Key::Left) {
        if (focus == Reload) inDetail = false;
        else --focus;
    } else if (key == Key::Right && focus < Logs) ++focus;
    updateFocus();
}

bool Back()
{
    if (capturing) { BindKey(1); return true; }
    if (!showingLogs) return false;
    showingLogs = false;
    inspector(true);
    return true;
}

void Update()
{
    if (!showingLogs || Clock::now() < nextLogRead) return;
    nextLogRead = Clock::now() + std::chrono::milliseconds(500);
    auto fresh = readLogs(current().logKey);
    if (fresh != lines) { lines = std::move(fresh); inspector(false); }
}

Texture LoadIcon(const Rml::String& source, Rml::Vector2i& size)
{
    const auto prefix = source.rfind("modicon-");
    if (!packages || prefix == std::string::npos) return 0;
    const auto index = source.substr(prefix + 8);
    if (index.empty() || index.size() > 7 || index.find_first_not_of("0123456789") != std::string::npos) return 0;
    const auto i = std::stoul(index);
    if (i >= packages->size()) return 0;
    std::ifstream file(std::filesystem::u8path((*packages)[i].iconPath), std::ios::binary | std::ios::ate);
    auto length = file.tellg();
    if (length < 33 || length > 1024 * 1024) return 0;
    std::vector<unsigned char> bytes(static_cast<size_t>(length));
    file.seekg(0);
    if (!file.read(reinterpret_cast<char*>(bytes.data()), length)) return 0;
    unsigned w = 0, h = 0;
    lodepng::State state;
    if (lodepng_inspect(&w, &h, &state, bytes.data(), bytes.size()) || !w || !h || w > 512 || h > 512) return 0;
    std::vector<unsigned char> rgba;
    if (lodepng::decode(rgba, w, h, bytes)) return 0;
    for (size_t p = 0; p < rgba.size(); p += 4)
        for (size_t c = p; c < p + 3; ++c) rgba[c] = static_cast<unsigned char>((unsigned(rgba[c]) * rgba[p+3] + 127) / 255);
    size = {int(w), int(h)};
    return Upload(rgba.data(), size.x, size.y);
}
} }

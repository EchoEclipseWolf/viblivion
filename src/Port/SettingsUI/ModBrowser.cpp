#include "ModBrowser.h"
#include "OnlineBrowser.h"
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
ModBrowserServices browser{};
int selected = 0, focus = Reload;
bool editing = false, uppercase = false;
int paletteKey = 0;
std::string draft;
bool onlineFocused = false;
bool inDetail = false, showingLogs = false, capturing = false;
std::vector<std::string> lines;
Clock::time_point nextLogRead;
std::string selectedId;
std::string focusedKey;
uint32_t focusedTarget, focusedKind;
bool* preferMods = nullptr;
bool prioritySelected() { return selected == int(packages->size()); }
std::string priorityLabel() { return *preferMods ? "Prefer F11 mods" : "Prefer game assets"; }

std::string escape(const std::string& s) { return Rml::StringUtilities::EncodeRml(s); }
MenuPackage& current() { return packages->at(selected); }
bool isSwitch(const MenuOption& o) { return !o.slider && o.segments.empty() && o.minimum == 0 && o.maximum == 1 && o.suffix.empty(); }

std::string badge(const MenuPackage& p)
{
    std::string label, style;
    if (p.reload) { label = "Reload on close"; style = "pending"; }
    else if (p.live) {
        label = p.enabled ? "Active" : p.cleanupPending ? "Disabled &#183; cleanup pending" : "Disabled";
        style = p.enabled ? "active" : "";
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

std::string iconSource(const MenuPackage& p)
{
    return "modicon-" + std::to_string(std::hash<std::string>{}(p.iconPath));
}

void cards()
{
    std::string html;
    if (online::Available)
        html = "<mod-entry id='online-entry' data-online='open' class='" + std::string(onlineFocused ? "focused" : "")
            + "'><mod-icon>&#xe2c0;</mod-icon><mod-info><mod-name>Online mods</mod-name><mod-summary>Browse community mods and check for updates.</mod-summary></mod-info></mod-entry>";
    for (size_t i = 0; i < packages->size(); ++i) {
        const auto& p = (*packages)[i];
        const bool chosen = int(i) == selected;
        html += "<mod-entry id='card-" + std::to_string(i) + "' data-mod='" + std::to_string(i) + "' class='"
            + (chosen ? (inDetail || onlineFocused ? "current" : "current focused") : "") + "'><mod-icon>";
        if (p.iconPath.empty()) html += "&#xe87b;";
        else html += "<img src='" + iconSource(p) + "'/>";
        html += "</mod-icon><mod-info><mod-name>" + escape(p.name) + "</mod-name>" + meta(p, true);
        if (!p.description.empty()) html += "<mod-summary>" + escape(p.description) + "</mod-summary>";
        html += "</mod-info></mod-entry>";
    }
    const auto index = std::to_string(packages->size());
    html += "<mod-entry id='card-" + index + "' data-mod='" + index + "' class='"
        + (prioritySelected() ? (inDetail || onlineFocused ? "current" : "current focused") : "")
        + "'><mod-icon>&#xe429;</mod-icon><mod-info><mod-name>Asset priority</mod-name><mod-meta>"
        + priorityLabel() + "</mod-meta></mod-info></mod-entry>";
    const float scroll = list->GetScrollTop();
    list->SetInnerRML(html);
    list->SetScrollTop(scroll);
    if (onlineFocused)
        list->GetElementById("online-entry")->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    else if (!inDetail)
        list->GetElementById("card-" + std::to_string(selected))->ScrollIntoView({Rml::ScrollAlignment::Nearest});
}

std::string toolbar(const MenuPackage& p)
{
    const char* hints[] = {p.reload ? "Cancel pending reload" : p.reloadable ? "Reload on close" : "Reload requires a restart",
        p.live ? (p.enabled ? "Disable now" : "Enable now") : (p.enabled ? "Disable next launch" : "Enable next launch"), "Package logs"};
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

bool interactive(const MenuOption& o)
{
    return o.kind == VIB_PAGE_OPTION || o.kind == VIB_PAGE_BUTTON || o.kind == VIB_PAGE_TEXT;
}

std::string caption(const MenuOption& o)
{
    return escape(o.text.empty() ? o.label : o.label + (o.label.empty() ? "" : "  ") + o.text);
}

enum { PaletteColumns = 10, Shift = 40, Space, Erase, Cancel, Done, PaletteSize };
const char* symbols() { return uppercase ? "ABCDEFGHIJ" "KLMNOPQRST" "UVWXYZ0123" "456789-._'" :
                                           "abcdefghij" "klmnopqrst" "uvwxyz0123" "456789-._'"; }
std::string palette()
{
    std::string html = "<mod-editor id='mod-editor'><mod-draft id='draft'>" + escape(draft) + "&#124;</mod-draft><mod-keys>";
    const char* commands[] = {"Shift", "Space", "Delete", "Cancel", "Done"};
    for (int i = 0; i < PaletteSize; ++i) {
        auto n = std::to_string(i);
        html += "<button class='letter" + std::string(i >= Shift ? " command" : "") +
            (i == paletteKey ? " focused" : "") + "' id='letter-" + n + "' data-letter='" + n + "'>" +
            (i < Shift ? escape(std::string(1, symbols()[i])) : commands[i - Shift]) + "</button>";
    }
    return html + "</mod-keys></mod-editor>";
}

std::string optionRow(const MenuOption& o, int index)
{
    const auto n = std::to_string(index);
    const auto id = " id='control-" + n + "'";
    const auto target = id + " data-control='" + n + "'";
    const auto focused = std::string(inDetail && focus == index ? " focused" : "");
    switch (o.kind) {
    case VIB_PAGE_SECTION: return "<section-heading class='later'>" + escape(o.label) + "</section-heading>";
    case VIB_PAGE_STATUS: return "<mod-description id='caption-" + n + "'>" + escape(o.text) + "</mod-description>";
    case VIB_PAGE_PROGRESS:
        return "<mod-description id='caption-" + n + "'>" + caption(o) + "</mod-description>"
            "<mod-track><mod-fill id='fill-" + n + "' style='width: " + std::to_string(o.fraction * 100) +
            "%;'></mod-fill></mod-track>";
    case VIB_PAGE_BUTTON: return "<button class='choice mod-option" + focused + "'" + target + ">" + escape(o.label) + "</button>";
    case VIB_PAGE_TEXT:
        return "<select-button class='mod-option binding" + focused + "'" + target + "><key>" + escape(o.label) +
            "</key><value id='value-" + n + "'>" + escape(o.text) + "</value></select-button>" + (editing && focus == index ? palette() : "");
    }
    if (!o.segments.empty()) {
        std::string html = "<select-button class='mod-option mod-field" + focused + "'" + target + "><key>" +
            escape(o.label) + "</key><mod-segments>";
        for (size_t i = 0; i < o.segments.size(); ++i) {
            const int value = o.minimum + int(i) * o.step;
            html += "<button id='segment-" + n + "-" + std::to_string(i) + "' class='mod-segment" +
                (value == o.value ? " selected" : "") + "' data-control='" + n + "' data-value='" +
                std::to_string(value) + "'>" + escape(o.segments[i]) + "</button>";
        }
        return html + "</mod-segments></select-button>";
    }
    if (o.slider) {
        return "<select-button class='mod-option mod-field" + focused + "'" + target + "><mod-line><key>" +
            escape(o.label) + "</key><value id='value-" + n + "'>" + valueText(o) + "</value></mod-line>" +
            "<input type='range' class='mod-slider' id='range-" + n + "' data-range='" + n +
            "' min='" + std::to_string(o.minimum) + "' max='" + std::to_string(o.maximum) +
            "' step='" + std::to_string(o.step) + "' value='" + std::to_string(o.value) + "'/></select-button>";
    }
    const auto adjust = [&](int dir, const char* symbol) {
        return "<button class='mod-adjust' data-control='" + n + "' data-dir='" + std::to_string(dir) + "'>" + symbol + "</button>";
    };
    const bool toggle = o.binding || isSwitch(o);
    return "<select-button class='mod-option" + std::string(inDetail && focus == index ? " focused" : "") + (o.binding ? " binding" : "")
        + "' id='control-" + n + "' data-control='" + n + "'><key>" + escape(o.label) + "</key>"
        + (toggle ? "" : adjust(-1, "&#8722;")) + "<value id='value-" + n + "'>"
        + (capturing && focus == index ? "Press key &#183; Esc cancels" : valueText(o)) + "</value>"
        + (toggle ? "" : adjust(1, "+")) + "</select-button>";
}

void inspector(bool resetScroll)
{
    if (prioritySelected()) {
        detail->SetInnerRML("<mod-title>Asset priority</mod-title><mod-description>When a mod supplies a file the game also has, "
            "choose which copy to load. Changes apply when you close the Mod Menu.</mod-description>"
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
        if (!p.options.empty() && !p.customPage) html += "<section-heading>Options</section-heading>";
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
    editing = false;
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
    auto* card = list->GetElementById("card-" + std::to_string(selected));
    card->SetClass("focused", !inDetail);
    if (!inDetail) card->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    const int count = prioritySelected() ? 1 : FirstOption + int(current().options.size());
    for (int i = 0; i < count; ++i) {
        auto* control = detail->GetElementById("control-" + std::to_string(i));
        if (!control) continue;
        control->SetClass("focused", inDetail && i == focus);
        if (inDetail && i == focus) control->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    }
    Hover(nullptr);
}

void finishText(bool accept)
{
    if (accept) current().options.at(focus - FirstOption).text = draft;
    editing = false;
    inspector(false);
}

void eraseChar()
{
    if (draft.empty()) return;
    auto index = draft.size() - 1;
    while (index && (static_cast<unsigned char>(draft[index]) & 0xc0) == 0x80) --index;
    draft.resize(index);
}

void refreshDraft()
{
    detail->GetElementById("draft")->SetInnerRML(escape(draft) + "&#124;");
}

void chooseLetter(int i)
{
    if (i < 0 || i >= PaletteSize) return;
    paletteKey = i;
    if (i == Shift) { uppercase = !uppercase; inspector(false); }
    else if (i == Cancel || i == Done) finishText(i == Done);
    else {
        if (i == Erase) eraseChar();
        else if (draft.size() < 128) draft += i == Space ? ' ' : symbols()[i];
        refreshDraft();
    }
}

void movePalette(Key key)
{
    if (key == Key::Confirm) { chooseLetter(paletteKey); return; }
    int next = paletteKey;
    if (key == Key::Left) --next;
    if (key == Key::Right) ++next;
    if (key == Key::Up) next = next >= Shift ? 30 + (next - Shift) * 2 : next - PaletteColumns;
    if (key == Key::Down) {
        if (next < 30) next += PaletteColumns;
        else if (next < Shift) next = Shift + (next - 30) / 2;
    }
    next = std::clamp(next, 0, int(PaletteSize) - 1);
    detail->GetElementById("letter-" + std::to_string(paletteKey))->SetClass("focused", false);
    paletteKey = next;
    auto* button = detail->GetElementById("letter-" + std::to_string(next));
    button->SetClass("focused", true);
    button->ScrollIntoView({Rml::ScrollAlignment::Nearest});
}

void showValue(const MenuOption& o, int index, bool syncSlider = true)
{
    const std::string n = std::to_string(index);
    if (!o.segments.empty()) {
        for (size_t i = 0; i < o.segments.size(); ++i)
            detail->GetElementById("segment-" + n + "-" + std::to_string(i))->SetClass("selected", o.value == o.minimum + int(i) * o.step);
        return;
    }
    detail->GetElementById("value-" + n)->SetInnerRML(valueText(o));
    if (o.slider && syncSlider) {
        auto* range = detail->GetElementById("range-" + n);
        if (range->GetAttribute<int>("value", o.minimum) != o.value) range->SetAttribute("value", o.value);
    }
}

void setValue(MenuOption& o, int next, bool syncSlider = true)
{
    if (o.liveValue) {
        if (next != o.value && browser.setLive(current().id, o.key, next))
            Update(syncSlider ? -1 : focus);
        return;
    }
    o.value = next;
    showValue(o, focus, syncSlider);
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
        lines = browser.logs(p.logKey);
        nextLogRead = Clock::now() + std::chrono::milliseconds(500);
    } else if (focus == Reload) {
        if (p.reloadable && p.enabled) p.reload = !p.reload;
    } else if (focus == Toggle) {
        if (p.id.empty()) return;
        if (p.live && (!browser.setEnabled || !browser.setEnabled(p.id, !p.enabled))) return;
        p.enabled = !p.enabled;
        if (p.live) {
            p.status = p.enabled ? "Active" : "Off";
            browser.refresh(p);
        }
        if (!p.enabled) p.reload = false;
    } else {
        auto& o = p.options.at(focus - FirstOption);
        if (o.kind == VIB_PAGE_BUTTON) {
            browser.press(p.id, o.key);
            updateFocus();
            return;
        }
        if (o.kind == VIB_PAGE_TEXT) {
            editing = true;
            uppercase = false;
            paletteKey = 0;
            draft = o.text;
            inspector(false);
            detail->GetElementById("mod-editor")->ScrollIntoView({Rml::ScrollAlignment::Nearest});
            return;
        }
        if (o.binding) {
            capturing = true;
            detail->GetElementById("value-" + std::to_string(focus))->SetInnerRML("Press key &#183; Esc cancels");
            return;
        }
        if (o.liveValue) Update();
        const auto next = isSwitch(o) ? !o.value : std::clamp(o.value + dir * o.step, o.minimum, o.maximum);
        setValue(o, next);
        updateFocus();
        return;
    }
    cards();
    inspector(focus == Logs);
}

void rememberControl()
{
    if (packages && inDetail && !prioritySelected() && focus >= FirstOption) {
        const auto& row = current().options.at(focus - FirstOption);
        focusedKey = row.key;
        focusedKind = row.kind;
        focusedTarget = row.target;
    }
}

void restoreSelection(bool resetScroll)
{
    const auto& mods = *packages;
    auto it = std::find_if(mods.begin(), mods.end(), [](const MenuPackage& p) { return p.logKey == selectedId; });
    selected = selectedId == "@host" ? int(mods.size()) : it == mods.end() ? 0 : int(it - mods.begin());
    const auto id = prioritySelected() ? "@host" : current().logKey;
    if (id != selectedId) {
        focus = Reload;
        inDetail = showingLogs = capturing = editing = false;
    } else if (inDetail && !prioritySelected() && focus >= FirstOption) {
        const auto& options = current().options;
        auto row = std::find_if(options.begin(), options.end(), [](const MenuOption& o) {
            return interactive(o) && o.kind == focusedKind && o.key == focusedKey && o.target == focusedTarget;
        });
        focus = row == options.end() ? int(Reload) : FirstOption + int(row - options.begin());
        if (row == options.end() || !row->binding) capturing = false;
        if (row == options.end()) editing = false;
    }
    selectedId = id;
    if (showingLogs && !prioritySelected()) lines = browser.logs(current().logKey);
    cards();
    inspector(resetScroll);
}
}

void Open(Rml::Element* sidebar, Rml::Element* inspectorPane, std::vector<MenuPackage>& mods, ModBrowserServices services, bool& preferModAssets)
{
    preferMods = &preferModAssets;
    list = sidebar; detail = inspectorPane; packages = &mods; browser = services;
    restoreSelection(true);
}

void ReplacePackages(std::vector<MenuPackage>& edits, std::vector<MenuPackage> fresh)
{
    rememberControl();
    edits = std::move(fresh);
    if (packages) restoreSelection(false);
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
    rememberControl();
    onlineFocused = false;
    online::Close();
    capturing = editing = false;
    list = detail = nullptr;
    packages = nullptr;
    preferMods = nullptr;
    lines.clear();
}

bool HasPackage(const std::string& id)
{
    return packages && std::any_of(packages->begin(), packages->end(),
                                   [&](const MenuPackage& package) { return package.id == id; });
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
    if (editing) {
        if (target->HasAttribute("data-letter")) { chooseLetter(target->GetAttribute<int>("data-letter", -1)); return; }
        finishText(false);
        return;
    }
    onlineFocused = false;
    if (target->HasAttribute("data-mod")) { selectMod(target->GetAttribute<int>("data-mod", 0)); return; }
    inDetail = true;
    focus = target->GetAttribute<int>("data-control", Reload);
    if (!prioritySelected() && focus >= FirstOption) {
        auto& o = current().options.at(focus - FirstOption);
        if (o.slider || !o.segments.empty()) {
            if (target->HasAttribute("data-value")) setValue(o, target->GetAttribute<int>("data-value", o.value));
            updateFocus();
            return;
        }
    }
    activate(target->GetAttribute<int>("data-dir", 1));
}

void RangeChanged(Rml::Element* range, int value)
{
    if (!packages || prioritySelected() || showingLogs) return;
    const int index = range->GetAttribute<int>("data-range", -1);
    if (index < FirstOption || index - FirstOption >= int(current().options.size())) return;
    auto& o = current().options[index - FirstOption];
    if (!o.slider || value == o.value || range != detail->GetElementById("range-" + std::to_string(index))) return;
    if (value < o.minimum || value > o.maximum || (value - o.minimum) % o.step) return;
    focus = index;
    inDetail = true;
    setValue(o, value, false);
    updateFocus();
}

bool TextKey(unsigned key)
{
    if (!editing) return false;
    if (key == 0x80000008 || key == 13) finishText(true);
    else if (key == 0x80000000 || key == 8) { eraseChar(); refreshDraft(); }
    else if ((key >= 32 && key < 127) || (key >= 160 && key <= 255)) {
        auto character = Rml::StringUtilities::ToUTF8(static_cast<Rml::Character>(key));
        if (draft.size() + character.size() <= 128) { draft += character; refreshDraft(); }
    }
    else if (key >= 0x80000001 && key <= 0x80000004) {
        const Key dir[] = {Key::Left, Key::Right, Key::Up, Key::Down};
        movePalette(dir[key - 0x80000001]);
    }
    return true;
}

// Page through long runs of read-only rows before moving focus to a distant control.
bool scrollPageToward(int destination, int direction)
{
    if (!current().customPage) return false;
    const float height = detail->GetClientHeight();
    const float scroll = detail->GetScrollTop();
    float remaining = direction > 0 ? detail->GetScrollHeight() - height - scroll : scroll;
    if (auto* row = detail->GetElementById("control-" + std::to_string(destination))) {
        const float top = row->GetAbsoluteTop() - detail->GetAbsoluteTop();
        remaining = direction > 0 ? top + row->GetOffsetHeight() - height : -top;
        if (remaining <= height / 2 && destination != focus) return false;
    }
    if (remaining < 1 || height <= 0) return false;
    detail->SetScrollTop(scroll + direction * std::min(height * 0.75f, remaining));
    return true;
}

void Navigate(Key key)
{
    if (capturing || !packages) return;
    if (editing) { movePalette(key); return; }
    if (showingLogs) {
        if (key == Key::Left || key == Key::Confirm) Back();
        else if (key == Key::Up || key == Key::Down) detail->SetScrollTop(detail->GetScrollTop() + (key == Key::Up ? -60.f : 60.f));
        return;
    }
    if (!inDetail) {
        if (online::Available && (onlineFocused || (key == Key::Up && selected == 0))) {
            auto* entry = list->GetElementById("online-entry");
            if (onlineFocused && (key == Key::Confirm || key == Key::Right)) {
                online::Open(list->GetOwnerDocument(), browser);
            } else if (key == Key::Down) {
                onlineFocused = false;
                entry->SetClass("focused", false);
                selectMod(0);
            } else {
                onlineFocused = true;
                entry->SetClass("focused", true);
                list->GetElementById("card-" + std::to_string(selected))->SetClass("focused", false);
                entry->ScrollIntoView({Rml::ScrollAlignment::Nearest});
            }
            return;
        }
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
    if (key == Key::Confirm) {
        if (focus >= FirstOption) {
            const auto& o = current().options[focus - FirstOption];
            if (o.slider || !o.segments.empty()) return;
        }
        activate(1);
        return;
    }
    if (focus >= FirstOption && (key == Key::Left || key == Key::Right)) {
        if (current().options[focus - FirstOption].kind == VIB_PAGE_OPTION) activate(key == Key::Left ? -1 : 1);
        else if (key == Key::Left) { inDetail = false; updateFocus(); }
        return;
    }
    if (key == Key::Up) {
        int next = focus - 1;
        while (next >= FirstOption && !interactive(current().options[next - FirstOption])) --next;
        if (next < FirstOption) next = Reload;
        if (scrollPageToward(next, -1)) return;
        if (focus <= Logs) inDetail = false;
        else focus = next;
    } else if (key == Key::Down) {
        int next = focus <= Logs ? int(FirstOption) : focus + 1;
        while (next <= end && !interactive(current().options[next - FirstOption])) ++next;
        if (scrollPageToward(next, 1) || next > end) return;
        focus = next;
    } else if (key == Key::Left) {
        if (focus == Reload) inDetail = false;
        else --focus;
    } else if (key == Key::Right && focus < Logs) ++focus;
    updateFocus();
}

bool Back()
{
    if (!packages) return false;
    if (editing) { finishText(false); return true; }
    if (capturing) { BindKey(1); return true; }
    if (showingLogs) {
        showingLogs = false;
        inspector(true);
        return true;
    }
    if (!inDetail) return false;
    inDetail = false;
    updateFocus();
    return true;
}

void Update(int changingSlider)
{
    if (!packages || prioritySelected()) return;
    if (!showingLogs) {
        auto& p = current();
        const bool wasPending = p.cleanupPending;
        if (!browser.refresh(p)) return;
        if (p.cleanupPending != wasPending) { cards(); inspector(false); return; }
        for (size_t i = 0; i < p.options.size(); ++i) {
            const auto& o = p.options[i];
            if (o.kind == VIB_PAGE_TEXT) {
                detail->GetElementById("value-" + std::to_string(FirstOption + i))->SetInnerRML(escape(o.text));
                continue;
            }
            if (o.kind == VIB_PAGE_OPTION) {
                if (!(capturing && focus == FirstOption + int(i)))
                    showValue(o, FirstOption + int(i), changingSlider != FirstOption + int(i));
                continue;
            }
            if (o.kind == VIB_PAGE_BUTTON) {
                detail->GetElementById("control-" + std::to_string(FirstOption + i))->SetInnerRML(escape(o.label));
                continue;
            }
            if (o.kind != VIB_PAGE_STATUS && o.kind != VIB_PAGE_PROGRESS) continue;
            const auto n = std::to_string(FirstOption + i);
            detail->GetElementById("caption-" + n)->SetInnerRML(o.kind == VIB_PAGE_STATUS ? escape(o.text) : caption(o));
            if (o.kind == VIB_PAGE_PROGRESS)
                detail->GetElementById("fill-" + n)->SetProperty("width", std::to_string(o.fraction * 100) + "%");
        }
        return;
    }
    if (Clock::now() < nextLogRead) return;
    nextLogRead = Clock::now() + std::chrono::milliseconds(500);
    auto fresh = browser.logs(current().logKey);
    if (fresh != lines) { lines = std::move(fresh); inspector(false); }
}

Texture LoadIcon(const Rml::String& source, Rml::Vector2i& size)
{
    const auto prefix = source.rfind("modicon-");
    if (!packages || prefix == std::string::npos) return 0;
    const auto key = source.substr(prefix);
    for (const auto& p : *packages)
        if (!p.iconPath.empty() && iconSource(p) == key)
            return LoadPng(std::filesystem::u8path(p.iconPath), size, 512);
    return 0;
}

Texture LoadPng(const std::filesystem::path& path, Rml::Vector2i& size, unsigned maxDimension)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    auto length = file.tellg();
    if (length < 33 || length > (maxDimension == 512 ? 1 : 4) * 1024 * 1024) return 0;
    std::vector<unsigned char> bytes(static_cast<size_t>(length));
    file.seekg(0);
    if (!file.read(reinterpret_cast<char*>(bytes.data()), length)) return 0;
    unsigned w = 0, h = 0;
    lodepng::State state;
    if (lodepng_inspect(&w, &h, &state, bytes.data(), bytes.size()) || !w || !h || w > maxDimension || h > maxDimension) return 0;
    std::vector<unsigned char> rgba;
    if (lodepng::decode(rgba, w, h, bytes)) return 0;
    for (size_t p = 0; p < rgba.size(); p += 4)
        for (size_t c = p; c < p + 3; ++c) rgba[c] = static_cast<unsigned char>((unsigned(rgba[c]) * rgba[p+3] + 127) / 255);
    size = {int(w), int(h)};
    return Upload(rgba.data(), size.x, size.y);
}
} }

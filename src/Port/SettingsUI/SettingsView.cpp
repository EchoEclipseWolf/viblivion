#include "SettingsView.h"
#include "../../../sdk/native/include/viblivion_overlay.h"
#include "MapPolyline.h"
#include <cstring>
#include <map>
#include "ModBrowser.h"
#include "OnlineBrowser.h"
#include "settings_assets.h"
#include <RmlUi/Core.h>
#include <RmlUi/Core/StringUtilities.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iterator>

namespace settingsui {
namespace {
struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<int> indices;
    Rml::Vector2f translation{};
};

class Renderer final : public Rml::RenderInterface {
    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices, Rml::Span<const int> indices) override {
        auto mesh = std::make_unique<Mesh>();
        mesh->indices.assign(indices.begin(), indices.end());
        for (const auto& v : vertices) {
            const auto& c = v.colour;
            uint32_t argb = (uint32_t(c.alpha) << 24) | (uint32_t(c.red) << 16) | (uint32_t(c.green) << 8) | c.blue;
            mesh->vertices.push_back({v.position.x, v.position.y, 0, 1, argb, v.tex_coord.x, v.tex_coord.y});
        }
        return reinterpret_cast<Rml::CompiledGeometryHandle>(mesh.release());
    }
    void RenderGeometry(Rml::CompiledGeometryHandle handle, Rml::Vector2f translation, Rml::TextureHandle texture) override {
        auto& mesh = *reinterpret_cast<Mesh*>(handle);
        if (mesh.translation != translation) {
            auto delta = translation - mesh.translation;
            for (auto& v : mesh.vertices) { v.x += delta.x; v.y += delta.y; }
            mesh.translation = translation;
        }
        Draw(mesh.vertices.data(), int(mesh.vertices.size()), mesh.indices.data(), int(mesh.indices.size()), texture);
    }
    void ReleaseGeometry(Rml::CompiledGeometryHandle h) override { delete reinterpret_cast<Mesh*>(h); }
    Rml::TextureHandle LoadTexture(Rml::Vector2i& size, const Rml::String& source) override { return source.find("catalogimg-") != source.npos ? online::Image(source, size) : modbrowser::LoadIcon(source, size); }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> data, Rml::Vector2i size) override {
        return Upload(data.data(), size.x, size.y);
    }
    void ReleaseTexture(Rml::TextureHandle texture) override { Release(texture); }
    bool scissor = false;
    Rml::Rectanglei region{};
    void ApplyClip() {
        if (scissor) Clip(region.Left(), region.Top(), region.Width(), region.Height());
        else Clip(0, 0, -1, -1);
    }
    void EnableScissorRegion(bool enable) override { scissor = enable; ApplyClip(); }
    void SetScissorRegion(Rml::Rectanglei r) override { region = r; ApplyClip(); }
} renderer;

class System final : public Rml::SystemInterface {
    double GetElapsedTime() override {
        static auto start = std::chrono::steady_clock::now();
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    }
    bool LogMessage(Rml::Log::Type type, const Rml::String& msg) override {
        if (type <= Rml::Log::LT_WARNING) std::fprintf(stderr, "F11 RmlUi: %s\n", msg.c_str());
        return true;
    }
} systemInterface;

Rml::Context* context = nullptr;
Rml::ElementDocument* document = nullptr;
Rml::Element* rows = nullptr;
Rml::Element* choices = nullptr;
std::vector<Item> items;
std::vector<Rml::Element*> rowElements;
std::vector<std::string> previousValues;
float uiScale = 1.f;
bool foreground = false, mouseDown = false, mouseVisible = false;
int selected = -1, mouseX = 0, mouseY = 0;
Action action = Action::None, currentTab = Action::Video;

struct Tab { const char* id; Action action; };
constexpr Tab tabs[] = {
    {"video", Action::Video}, {"audio", Action::Audio}, {"controls", Action::Controls}, {"mods", Action::Mods}
};

struct TabPosition {
    std::string section, label;
    float rowsScroll = 0, choicesScroll = 0;
};
std::map<Action, TabPosition> positions;
TabPosition& position() { return positions[currentTab]; }
bool populated = false, restoreScroll = false;

void rememberPosition()
{
    if (!populated) return;
    auto& pos = position();
    if (!restoreScroll) {
        pos.rowsScroll = rows->GetScrollTop();
        pos.choicesScroll = choices->GetScrollTop();
    }
    if (currentTab != Action::Mods && selected >= 0) {
        pos.section = items[selected].section;
        pos.label = items[selected].label;
    }
    populated = restoreScroll = false;
}

void Select(int index, bool scroll)
{
    if (index < 0 || index >= int(items.size())) return;
    if (selected >= 0) rowElements[selected]->SetPseudoClass("selected", false);
    selected = index;
    rowElements[index]->SetPseudoClass("selected", true);
    if (scroll) rowElements[index]->ScrollIntoView({Rml::ScrollAlignment::Nearest});
    choices->SetInnerRML(items[index].stepper ?
        "<section-heading>" + Rml::StringUtilities::EncodeRml(items[index].label) + "</section-heading>"
        "<button class=\"choice\" id=\"less\">Decrease</button><button class=\"choice\" id=\"more\">Increase</button>" : "");
}
void Change(int dir)
{
    if (selected < 0) return;
    const auto& item = items[selected];
    if (!item.enabled || item.enabled()) item.change(dir);
}

ModBrowserServices onlineServices{};
class Listener final : public Rml::EventListener {
    void ProcessEvent(Rml::Event& e) override {
        if (e.GetId() == Rml::EventId::Change) {
            if (currentTab == Action::Mods && e.GetTargetElement()->HasAttribute("data-range"))
                modbrowser::RangeChanged(e.GetTargetElement(), e.GetParameter<int>("value", 0));
            return;
        }
        if (e.GetId() != Rml::EventId::Click) {
            if (currentTab == Action::Mods) modbrowser::Hover(e.GetId() == Rml::EventId::Mouseover ? e.GetTargetElement() : nullptr);
            return;
        }
        for (auto* target = e.GetTargetElement(); target; target = target->GetParentNode()) {
            const std::string& id = target->GetId();
            if (target->HasAttribute("data-online")) {
                auto command = target->GetAttribute<Rml::String>("data-online", "");
                if (command == "open") online::Open(target->GetOwnerDocument(), onlineServices);
                else online::Click(command);
                return;
            }
            if (online::Active()) continue;
            for (const auto& tab : tabs)
                if (id == tab.id) { action = tab.action; return; }
            if (id == "close") { action = Action::Close; return; }
            if (currentTab == Action::Mods) {
                if (target->HasAttribute("data-mod") || target->HasAttribute("data-control") || target->HasAttribute("data-letter")) {
                    modbrowser::Click(target);
                    return;
                }
                continue;
            }
            if (id == "less" || id == "more") { Change(id == "less" ? -1 : 1); return; }
            int index = target->GetAttribute<int>("data-row", -1);
            if (index >= 0 && index < int(items.size())) {
                Select(index, false);
                if (!items[index].stepper) Change(1);
                return;
            }
        }
    }
} listener;
}

static bool ready;
static bool initRml()
{
    if (ready) return true;
    Rml::SetRenderInterface(&renderer);
    Rml::SetSystemInterface(&systemInterface);
    if (!Rml::Initialise()) return false;
    bool fonts = Rml::LoadFontFace({FiraSans_Regular, sizeof(FiraSans_Regular)}, "Fira Sans",
        Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Normal, true)
        && Rml::LoadFontFace({FiraSansCondensed_Bold, sizeof(FiraSansCondensed_Bold)}, "Fira Sans Condensed",
            Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Bold);
    fonts = fonts && Rml::LoadFontFace({MaterialSymbolsRounded_Regular, sizeof(MaterialSymbolsRounded_Regular)}, "Mod Icons",
        Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Normal);
    if (!fonts) Rml::Shutdown();
    return ready = fonts;
}

static void shutdownRml()
{
    if (ready) Rml::Shutdown();
    ready = false;
}

#include "Panels.inl"

bool Open()
{
    if (context) return true;
    if (!initRml()) return false;
    context = Rml::CreateContext("F11", {1280, 720});
    std::string rml = menurml;
    rml.insert(rml.find("</head>"), std::string("<style>") + themercss + menurcss + modsrcss + onlinercss + "</style>");
    document = context ? context->LoadDocumentFromMemory(rml) : nullptr;
    if (!document) { Close(); return false; }
    rows = document->GetElementById("rows");
    choices = document->GetElementById("choices");
    if (!rows || !choices) { Close(); return false; }
    document->AddEventListener(Rml::EventId::Click, &listener);
    document->AddEventListener(Rml::EventId::Change, &listener);
    document->AddEventListener(Rml::EventId::Mouseover, &listener);
    document->AddEventListener(Rml::EventId::Mouseout, &listener);
    document->Show();
    foreground = true;
    return true;
}

void Close()
{
    rememberPosition();
    modbrowser::Close();
    rowElements.clear();
    previousValues.clear();
    items.clear();
    document = nullptr;
    rows = choices = nullptr;
    context = nullptr;
    selected = -1;
    mouseDown = mouseVisible = false;
    action = Action::None;
    Rml::RemoveContext("F11");
    if (!hud) shutdownRml();
}

bool ModTextKey(unsigned key) { return currentTab == Action::Mods && (online::Active() ? online::Text(key) : modbrowser::TextKey(key)); }
bool WaitingForKey() { return currentTab == Action::Mods && modbrowser::WaitingForKey(); }
void BindKey(unsigned chord) { modbrowser::BindKey(chord); }
bool IsOpen() { return context != nullptr; }
bool IsVisible() { return context ? foreground : submissions || HasMapLayer() || hud; }
void SetForeground(bool visible) { foreground = visible; }

void Populate(Action tab, const std::vector<Item>& newItems)
{
    rememberPosition();
    modbrowser::Close();
    rows->SetClass("mod-list", tab == Action::Mods);
    choices->SetClass("mod-detail", tab == Action::Mods);
    document->SetClass("browsing-mods", tab == Action::Mods);
    currentTab = tab;
    items = newItems;
    selected = -1;
    for (const auto& entry : tabs)
        document->GetElementById(entry.id)->SetPseudoClass("selected", tab == entry.action);
    std::string markup, lastSection;
    for (int i = 0; i < int(items.size()); ++i) {
        const auto& section = items[i].section;
        if (i == 0 || section != lastSection) {
            markup += "<section-heading class=\"" + std::string(i ? "later" : "") + "\">"
                + Rml::StringUtilities::EncodeRml(section.empty() ? (tab == Action::Audio ? "Volume" : "Display") : section) + "</section-heading>";
            lastSection = section;
        }
        markup += "<select-button data-row=\"" + std::to_string(i) + "\"><key>"
            + Rml::StringUtilities::EncodeRml(items[i].label) + "</key><value></value></select-button>";
    }
    rows->SetInnerRML(markup);
    rows->SetScrollTop(0);
    choices->SetInnerRML("");
    rowElements.clear();
    for (int i = 0; i < rows->GetNumChildren(); ++i) {
        auto* child = rows->GetChild(i);
        if (child->HasAttribute("data-row")) rowElements.push_back(child);
    }
    auto& pos = position();
    for (int i = 0; i < int(items.size()); ++i) {
        if (items[i].label == pos.label && items[i].section == pos.section) { Select(i, false); break; }
    }
    populated = true;
    restoreScroll = true;
    previousValues.assign(items.size(), "");
    RefreshValues();
}

void PopulateMods(std::vector<NativeMods::MenuPackage>& packages, ModBrowserServices services, bool& preferModAssets)
{
    Populate(Action::Mods, {});
    onlineServices = services;
    modbrowser::Open(rows, choices, packages, services, preferModAssets);
}

bool HandleBack() { return currentTab == Action::Mods && (online::Active() ? online::Back() : modbrowser::Back()); }

void Navigate(Key key)
{
    if (WaitingForKey()) return;
    if (!document) return;
    if (online::Active()) { online::Navigate(key); return; }
    if (key == Key::SwitchTab || key == Key::PreviousTab) {
        constexpr int count = std::size(tabs);
        const int step = key == Key::SwitchTab ? 1 : -1;
        for (int i = 0; i < count; ++i) {
            if (tabs[i].action == currentTab) {
                action = tabs[(i + step + count) % count].action;
                break;
            }
        }
        return;
    }
    if (currentTab == Action::Mods) { modbrowser::Navigate(key); return; }
    if (items.empty()) return;
    if (key == Key::Down || key == Key::Up)
        Select(std::clamp(selected + (key == Key::Down ? 1 : -1), 0, int(items.size()) - 1), true);
    else {
        if (selected < 0) Select(0, true);
        Change(key == Key::Left ? -1 : 1);
    }
}
void Pointer(float x, float y, bool down, float wheel, bool visible)
{
    if (!context) return;
    const auto size = context->GetDimensions();
    int px = int(x * size.x), py = int(y * size.y);
    if (visible && (!mouseVisible || px != mouseX || py != mouseY))
        context->ProcessMouseMove(px, py, 0);
    if (!visible && mouseVisible) context->ProcessMouseLeave();
    mouseX = px; mouseY = py; mouseVisible = visible;
    if (visible && down && !mouseDown) context->ProcessMouseButtonDown(0, 0);
    if (!down && mouseDown) context->ProcessMouseButtonUp(0, 0);
    if (visible && wheel) context->ProcessMouseWheel(wheel, 0);
    mouseDown = visible && down;
}
Action TakeAction() { Action result = action; action = Action::None; return result; }

void SetScale(float scale) { uiScale = scale; }

void Resize(int width, int height)
{
    screenW = width;
    screenH = height;
    if (!context) return;
    if (context->GetDimensions() != Rml::Vector2i(width, height)) context->SetDimensions({width, height});
    // Dusklight's reference panel is 64dp from each edge at 125% (1216 x 896).
    float dp = std::max(0.65f, height / (currentTab == Action::Mods ? 896.0f : 720.0f) * uiScale);
    if (context->GetDensityIndependentPixelRatio() != dp) context->SetDensityIndependentPixelRatio(dp);
}

void RefreshValues()
{
    if (currentTab == Action::Mods) { online::Update(); if (!online::Active()) modbrowser::Update(); }
    for (size_t i = 0; i < items.size(); ++i) {
        auto value = items[i].read();
        if (value != previousValues[i]) {
            rowElements[i]->GetChild(1)->SetInnerRML(Rml::StringUtilities::EncodeRml(value));
            previousValues[i] = std::move(value);
        }
        rowElements[i]->SetPseudoClass("disabled", items[i].enabled && !items[i].enabled());
    }
}

void Render()
{
    if (!context) { drawPanels(); return; }
    context->Update();
    if (restoreScroll) {
        rows->SetScrollTop(position().rowsScroll);
        choices->SetScrollTop(position().choicesScroll);
        restoreScroll = false;
    }
    context->Render();
    if (mouseVisible) {
        Clip(0, 0, -1, -1);
        const float size = 17.0f * context->GetDensityIndependentPixelRatio();
        const float x = float(mouseX), y = float(mouseY);
        const Vertex cursor[] = {{x,y,0,1,0xff383525,0,0},{x,y+size,0,1,0xff383525,0,0},
            {x+size*.72f,y+size*.72f,0,1,0xff383525,0,0},{x+1,y+2,0,1,0xffe0dbc8,0,0},
            {x+1,y+size-3,0,1,0xffe0dbc8,0,0},{x+size*.72f-3,y+size*.72f-1,0,1,0xffe0dbc8,0,0}};
        const int indices[] = {0,1,2,3,4,5};
        Draw(cursor, 6, indices, 6, 0);
    }
}
}

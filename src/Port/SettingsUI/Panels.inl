// Noninteractive, package-owned RmlUi panels. Layout and text persist across frames.
namespace
{
struct Panel {
    uint64_t frame = 0;
    bool above = false;
    float x = 0, y = 0;
    int left = -1, top = -1;
    struct Row {
        std::string label, value;
        int width = -1;
    };
    std::string title, caption;
    std::vector<Row> rows;
    bool changed = true;
    Rml::Element* element = nullptr;
};
std::map<std::pair<std::string, unsigned>, Panel> panels;
uint64_t panelFrame = 0;
unsigned submissions = 0;
Rml::Context* hud = nullptr;
Rml::ElementDocument* sheet = nullptr;
int screenW = 1280, screenH = 720;
const char* panelRml = R"(<rml><head><style>
body { font-family: Fira Sans; font-size: 14dp; color: #ede9da; }
div { display:block; }
.card { position:absolute; width:400dp; background-color:#161915ed; padding:11dp 14dp;
    border:1dp #776f54; border-top:2dp #cfb870; border-radius:6dp; }
.head { font-family:Fira Sans Condensed; font-weight:bold; font-size:21dp; line-height:25dp; }
.caption { color:#dec58a; font-size:13dp; margin-bottom:7dp; }
.line { display:flex; flex-direction:row; justify-content:space-between; line-height:19dp; }
.label, .head, .caption { white-space:nowrap; overflow:hidden; text-overflow:ellipsis; }
.value { color:#fff3cc; margin-left:6dp; flex-shrink:0; }
.track { width:100%; height:4dp; background-color:#43443b; margin:2dp 0 7dp; }
.fill { height:4dp; background-color:#dfbf72; }
.tag .label { white-space:normal; word-break:break-all; }
.tag { width:260dp; padding:5dp 9dp; background-color:#141812df; }
.tag .head { font-size:17dp; line-height:20dp; }
.tag .caption { margin-bottom:1dp; }
.map-legend { position:absolute; padding:8dp 17dp 11dp; color:#f4eed9; pointer-events:none;
    background-color:#0e2523ed; border:1dp #bda86e; border-radius:8dp; }
.map-row, .map-hints, .map-hint { display:flex; flex-direction:row; align-items:center;
    justify-content:space-between; white-space:nowrap; overflow:hidden; }
.map-title { font-family:Fira Sans Condensed; font-weight:bold; font-size:22dp; color:#ffe4a4; }
.map-status { color:#d5f9e7; font-size:16dp; }
.map-rail { height:4dp; margin:6dp 0 9dp; background-color:#54635b; border-radius:2dp; }
.map-fill { height:4dp; background-color:#66ffba; border-radius:2dp; }
.map-hint { font-size:15dp; }
.map-key { color:#12312c; background-color:#a4f6d2; border-radius:4dp; min-width:15dp;
    text-align:center; font-family:Fira Sans Condensed; font-weight:bold; font-size:15dp;
    padding:1dp 5dp; margin-right:6dp; }
.map-legend.compact { padding:4dp 11dp 6dp; }
.compact .map-rail { margin:3dp 0 5dp; }
.compact .map-title { font-size:18dp; }
.compact .map-hint, .compact .map-status, .compact .map-key { font-size:14dp; }
.compact .map-key { margin-right:4dp; }
</style></head><body></body></rml>)";

std::string panelText(const char* text)
{
    if (!text) return {};
    size_t len = 0;
    while (len < 192 && text[len])
        ++len;
    return Rml::StringUtilities::EncodeRml(std::string(text, len));
}

void setContents(Panel& p)
{
    std::string markup = "<div class='head'>" + panelText(p.title.c_str()) + "</div>";
    if (!p.caption.empty()) markup += "<div class='caption'>" + panelText(p.caption.c_str()) + "</div>";
    for (const auto& row : p.rows) {
        markup += "<div class='line'><div class='label'>" + panelText(row.label.c_str()) + "</div>";
        if (!row.value.empty()) markup += "<div class='value'>" + panelText(row.value.c_str()) + "</div>";
        markup += "</div>";
        if (row.width >= 0)
            markup += "<div class='track'><div class='fill' style='width:" + std::to_string(row.width) +
                      "%;'></div></div>";
    }
    p.element->SetInnerRML(markup);
    p.changed = false;
}

} // namespace

#include "MapOverlay.inl"

namespace
{
void releasePanels()
{
    panels.clear();
    for (auto& layer : mapLayers)
        layer.legend = nullptr;
    if (!hud) return;
    Rml::RemoveContext("panels");
    sheet = nullptr;
    hud = nullptr;
    if (!context) shutdownRml();
}

struct Box {
    int x, y, w, h;
};
void drawPanels()
{
    if (!submissions && !HasMapLayer())
    {
        releasePanels();
        return;
    }
    if (!hud) {
        if (!initRml()) return;
        hud = Rml::CreateContext("panels", {screenW, screenH});
        sheet = hud ? hud->LoadDocumentFromMemory(panelRml) : nullptr;
        if (!sheet) {
            releasePanels();
            return;
        }
        sheet->Show();
    }
    const float scale = std::max(.6f, std::min(screenW / 1000.f, screenH / 860.f));
    if (hud->GetDimensions() != Rml::Vector2i(screenW, screenH)) hud->SetDimensions({screenW, screenH});
    if (hud->GetDensityIndependentPixelRatio() != scale) hud->SetDensityIndependentPixelRatio(scale);
    drawMaps(scale);
    for (auto it = panels.begin(); it != panels.end();) {
        auto& p = it->second;
        if (p.frame != panelFrame) {
            if (p.element) sheet->RemoveChild(p.element);
            it = panels.erase(it);
            continue;
        }
        if (!p.element) p.element = sheet->AppendChild(sheet->CreateElement("div"));
        p.element->SetClass("card", true);
        p.element->SetClass("tag", p.above);
        if (p.changed) setContents(p);
        ++it;
    }
    hud->Update();
    std::vector<Box> boxes;
    for (bool tags : {false, true}) {
        for (auto& item : panels) {
            auto& p = item.second;
            if (p.above != tags) continue;
            int w = int(p.element->GetOffsetWidth()), h = int(p.element->GetOffsetHeight());
            int x = int(p.x * screenW) - (tags ? w / 2 : 0);
            int y = int(p.y * screenH) - (tags ? h + 6 : 0);
            x = std::clamp(x, 3, std::max(3, screenW - w - 3));
            y = std::clamp(y, 3, std::max(3, screenH - h - 3));
            if (tags) {
                // Lift labels in a crowd while keeping each centered over its actor.
                for (const auto& b : boxes)
                    if (x < b.x + b.w && x + w > b.x && y < b.y + b.h && y + h > b.y && b.y > h + 6)
                        y = b.y - h - 4;
            }
            boxes.push_back({x, y, w, h});
            if (p.left != x) p.element->SetProperty("left", std::to_string(x) + "px");
            if (p.top != y) p.element->SetProperty("top", std::to_string(y) + "px");
            p.left = x;
            p.top = y;
        }
    }
    hud->Update();
    hud->Render();
}
} // namespace

void ClearPanels()
{
    ++panelFrame;
    submissions = 0;
    mapCount = 0;
    mapPoints = 0;
}

void SubmitPanel(const char* owner, const VibPanel& panel)
{
    if (context || submissions >= 2048) return;
    ++submissions;
    auto& p = panels[{owner, panel.id}];
    p.frame = panelFrame;
    p.x = panel.x;
    p.y = panel.y;
    p.above = panel.anchor == VIB_PANEL_ABOVE_POINT;
    auto copy = [&](std::string& dest, const char* text) {
        if (!text) text = "";
        size_t n = 0;
        while (n < 192 && text[n])
            ++n;
        if (dest.compare(0, dest.size(), text, n)) {
            dest.assign(text, n);
            p.changed = true;
        }
    };
    copy(p.title, panel.title);
    copy(p.caption, panel.caption);
    if (p.rows.size() != panel.count) {
        p.rows.resize(panel.count);
        p.changed = true;
    }
    for (uint32_t i = 0; i < panel.count; ++i) {
        const auto& line = panel.lines[i];
        auto& row = p.rows[i];
        copy(row.label, line.label);
        copy(row.value, line.value);
        int width = line.fraction >= 0 ? int(std::min(line.fraction, 1.f) * 100 + .5f) : -1;
        if (width != row.width) {
            row.width = width;
            p.changed = true;
        }
    }
}

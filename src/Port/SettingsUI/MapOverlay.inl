// Back-buffer geometry and a read-only legend. No Tile, focus, input handler,
// world geometry, or collision object is attached to the game.
namespace
{
struct MapLayer
{
    bool (*view)(MapView&);
    VibMapLayer style{};
    std::vector<VibMapPoint> points;
    std::string markup, status;
    Rml::Element* legend = nullptr;
    int progress = -1, width = -1, left = -1, top = -1;
};
MapLayer mapLayers[4];
unsigned mapCount = 0, mapPoints = 0;

uint32_t mapColor(uint32_t rgb, float opacity)
{
    unsigned a = unsigned(std::lround(opacity * 255.f));
    auto part = [=](unsigned shift) { return ((((rgb >> shift) & 255) * a + 127) / 255) << shift; };
    return (a << 24) | part(16) | part(8) | part(0);
}

// Feather the edges of both the ink and its dark outline. Chunking bounds the
// number of streamed vertices even for a full save on a small handheld.
struct MapMesh
{
    std::vector<Vertex> vertices;
    std::vector<int> indices;
    void flush()
    {
        if (!indices.empty())
            Draw(vertices.data(), int(vertices.size()), indices.data(), int(indices.size()), 0);
        vertices.clear();
        indices.clear();
    }
    void line(float ax, float ay, float bx, float by, float radius, uint32_t ink, uint32_t edge)
    {
        float dx = bx - ax, dy = by - ay;
        const float length = std::sqrt(dx * dx + dy * dy);
        if (length < .001f)
            return;
        dx /= length;
        dy /= length;
        const float cap = radius * .65f;
        ax -= dx * cap;
        ay -= dy * cap;
        bx += dx * cap;
        by += dy * cap;
        const float core = std::max(0.f, radius - .4f);
        const float offsets[] = {-radius - 1.7f, -radius - .55f, -core, core, radius + .55f, radius + 1.7f};
        const uint32_t colors[] = {0, edge, ink, ink, edge, 0};
        for (int i = 0; i < 6; ++i)
        {
            const int n = int(vertices.size());
            const float x = -dy * offsets[i], y = dx * offsets[i];
            vertices.push_back({ax + x, ay + y, 0, 1, colors[i], 0, 0});
            vertices.push_back({bx + x, by + y, 0, 1, colors[i], 0, 0});
            if (i)
                indices.insert(indices.end(), {n - 2, n - 1, n, n, n - 1, n + 1});
        }
        if (vertices.size() >= 12288)
            flush();
    }
    void diamond(float x, float y, float radius, uint32_t color)
    {
        const int n = int(vertices.size());
        vertices.push_back({x, y - radius, 0, 1, color, 0, 0});
        vertices.push_back({x + radius, y, 0, 1, color, 0, 0});
        vertices.push_back({x, y + radius, 0, 1, color, 0, 0});
        vertices.push_back({x - radius, y, 0, 1, color, 0, 0});
        indices.insert(indices.end(), {n, n + 1, n + 2, n, n + 2, n + 3});
    }
    void arrival(float x, float y, float t, float dp)
    {
        // An expanding broken halo, with eight motes turning away from it.
        const float fade = 1 - t * t;
        const float radius = (9 + 20 * (1 - (1 - t) * (1 - t))) * dp;
        const auto light = mapColor(0xd6ffff, fade), rim = mapColor(0x553394, .85f * fade);
        for (int i = 0; i < 48; ++i)
        {
            const float a = i * .1308997f + t * 1.25f;
            const float dx = std::cos(a), dy = std::sin(a);
            if (i % 6 < 4)
                line(x + radius * dx, y + radius * dy, x + radius * std::cos(a + .131f),
                     y + radius * std::sin(a + .131f), 1.1f * dp, light, rim);
            if (i % 6 == 0)
            {
                const float arm = radius + dp * (5 + (i % 12 ? 4 : 12) * t);
                const float sx = x + arm * dx, sy = y + arm * dy;
                diamond(sx, sy, 4 * dp * fade, mapColor(0x7248e6, .6f * fade));
                diamond(sx, sy, 2 * dp * fade, light);
            }
        }
    }
    void pointer(float x, float y, float dx, float dy, float radius, uint32_t color)
    {
        const int n = int(vertices.size());
        const float u = radius * dx, v = radius * dy;
        vertices.push_back({x + u, y + v, 0, 1, color, 0, 0});
        vertices.push_back({x - .7f * u - .8f * v, y - .7f * v + .8f * u, 0, 1, color, 0, 0});
        vertices.push_back({x - .35f * u, y - .35f * v, 0, 1, color, 0, 0});
        vertices.push_back({x - .7f * u + .8f * v, y - .7f * v - .8f * u, 0, 1, color, 0, 0});
        indices.insert(indices.end(), {n, n + 1, n + 2, n, n + 2, n + 3});
    }
};

void drawMapPath(const MapLayer& layer, const MapView& view, float dp)
{
    static MapMesh mesh;
    const auto& s = layer.style;
    const int left = int(std::ceil(std::max(0.f, view.left) * screenW));
    const int top = int(std::ceil(std::max(0.f, view.top) * screenH));
    const int right = int(std::min(1.f, view.right) * screenW);
    const int bottom = int(std::min(1.f, view.bottom) * screenH);
    if (left >= right || top >= bottom || !s.opacity)
        return;
    Clip(left, top, right - left, bottom - top);
    auto px = [&](float x) { return (view.originX + view.scaleX * x) * screenW; };
    auto py = [&](float y) { return (view.originY + view.scaleY * y) * screenH; };
    const auto ink = mapColor(s.rgb, s.opacity), edge = mapColor(0x07322c, .91f * s.opacity);
    const float r = std::max(.55f, .5f * dp * s.width);
    auto line = [&](unsigned start, float x, float y) {
        const float ax = px(s.units * layer.points[start].x), ay = py(s.units * layer.points[start].y);
        const float pad = r + 2;
        if (std::max(ax, x) >= left - pad && std::min(ax, x) <= right + pad && std::max(ay, y) >= top - pad &&
            std::min(ay, y) <= bottom + pad)
            mesh.line(ax, ay, x, y, r, ink, edge);
    };
    MapSegments(layer.points.data(), s.count, s.units * view.scaleX * screenW, s.units * view.scaleY * screenH,
                [&](unsigned start, unsigned end) {
                    line(start, px(s.units * layer.points[end].x), py(s.units * layer.points[end].y));
                });
    auto inside = [&](float x, float y) { return x >= left && x <= right && y >= top && y <= bottom; };
    const float cx = .5f * (left + right), cy = .5f * (top + bottom);
    const bool room = std::min(right - left, bottom - top) > 64 * dp;
    auto edgeScale = [&](float x, float y, float inset) {
        return std::max(std::abs(x - cx) / (cx - left - inset * dp), std::abs(y - cy) / (cy - top - inset * dp));
    };
    auto pointer = [&](float x, float y, float inset, float size, uint32_t color) {
        const float dx = x - cx, dy = y - cy, length = std::sqrt(dx * dx + dy * dy);
        const float scale = edgeScale(x, y, inset);
        const float tx = cx + dx / scale, ty = cy + dy / scale;
        mesh.pointer(tx, ty, dx / length, dy / length, size * dp, 0xff102f29);
        mesh.pointer(tx, ty, dx / length, dy / length, (size - 4) * dp, color);
    };
    if (&layer == mapLayers)
    {
        // Keep distant objectives readable without panning the journal away
        // from the trail. Leave the outermost edge for the player's arrow.
        for (unsigned i = 0; room && i < view.iconCount; ++i)
        {
            const auto& icon = view.icons[i];
            if (icon.type != VIB_MAP_QUEST)
                continue;
            const float x = px(icon.x * 8.f), y = py(icon.y * 8.f);
            if (!inside(x, y))
                pointer(x, y, 31, 10, icon.state == 2 ? 0xffff7373 : 0xff70f691);
        }
        if (view.pulsePhase >= 0)
        {
            const float x = px(view.pulseX), y = py(view.pulseY);
            const float scale = room && !inside(x, y) ? edgeScale(x, y, 15) : 1.f;
            mesh.arrival(cx + (x - cx) / scale, cy + (y - cy) / scale, view.pulsePhase, dp);
        }
    }
    if (s.marker)
    {
        const float x = px(s.marker_x), y = py(s.marker_y);
        if (s.count)
            line(s.count - 1, x, y);
        if (inside(x, y))
        {
            mesh.diamond(x, y, 12 * dp, mapColor(s.rgb, .28f));
            mesh.diamond(x, y, 9 * dp, 0xff102f29);
            mesh.diamond(x, y, 7 * dp, 0xffffdc86);
            mesh.diamond(x, y, 4 * dp, 0xff164238);
            mesh.diamond(x, y, 2 * dp, 0xffffffff);
        }
        else if (room)
            pointer(x, y, 15, 12, 0xffffdc86);
    }
    mesh.flush();
    Clip(0, 0, -1, -1);
}

void drawMaps(float dp)
{
    MapView view{};
    const bool open = mapCount && mapLayers[0].view(view);
    // On larger journal scales the location and date occupy the upper left.
    const bool compact = view.top * screenH < 214 * dp;
    int top = int((compact ? 4 : 18) * dp);
    for (unsigned i = 0; i < std::size(mapLayers); ++i)
    {
        auto& layer = mapLayers[i];
        const bool visible = open && i < mapCount && layer.style.map_id == view.id;
        if (visible)
            drawMapPath(layer, view, dp);
        if (!visible || layer.markup.empty())
        {
            if (layer.legend)
                sheet->RemoveChild(layer.legend);
            layer.legend = nullptr;
            continue;
        }
        if (!layer.legend)
        {
            layer.legend = sheet->AppendChild(sheet->CreateElement("div"));
            layer.legend->SetClass("map-legend", true);
            layer.legend->SetInnerRML(layer.markup);
            layer.legend->GetChild(0)->GetChild(1)->SetInnerRML(layer.status);
            layer.progress = layer.width = layer.left = layer.top = -1;
        }
        layer.legend->SetClass("compact", compact);
        const int center = int((view.left + view.right) * .5f * screenW);
        const int width =
            std::max(1, int(compact ? std::min(728.f * dp, std::max(screenW - center - 60.f * dp,
                                                                    std::min(545.f * dp, screenW - 36.f * dp)))
                                    : std::min(806.f * dp, screenW - 58.f * dp)));
        const int left =
            compact ? std::max(4, screenW - width - int(32 * dp))
                    : std::clamp(center - width / 2 - int(18 * dp), 4, std::max(4, screenW - width - int(36 * dp) - 4));
        auto place = [&](const char* key, int& last, int value) {
            if (last == value)
                return;
            layer.legend->SetProperty(key, std::to_string(value) + "px");
            last = value;
        };
        place("width", layer.width, width);
        place("left", layer.left, left);
        place("top", layer.top, top);
        const int progress = int(width * layer.style.progress + .5f);
        if (layer.progress != progress)
        {
            layer.legend->GetChild(1)->GetChild(0)->SetProperty("width", std::to_string(progress) + "px");
            layer.progress = progress;
        }
        top += int((compact ? 70 : 95) * dp);
    }
}
} // namespace

bool HasMapLayer() { return mapCount != 0; }

bool MapPadChords()
{
    MapView view{};
    for (unsigned i = 0; i < mapCount; ++i)
        if (mapLayers[i].style.pad_chords && mapLayers[i].view(view) && mapLayers[i].style.map_id == view.id)
            return true;
    return false;
}

bool SubmitMapLayer(const VibMapLayer& s, bool (*view)(MapView&))
{
    MapView current{};
    if (context || mapCount == std::size(mapLayers) || s.count > VIB_MAP_MAX_POINTS - mapPoints || !view(current) ||
        current.id != s.map_id)
        return false;
    auto& layer = mapLayers[mapCount++];
    mapPoints += s.count;
    layer.style = s;
    layer.style.points = nullptr;
    layer.style.title = layer.style.status = nullptr;
    layer.style.hints = nullptr;
    layer.view = view;
    layer.points.resize(s.count);
    if (s.count)
        std::memcpy(layer.points.data(), s.points, s.count * sizeof(VibMapPoint));
    std::string markup;
    if (s.title && *s.title)
    {
        markup = "<div class='map-row'><div class='map-title'>" + panelText(s.title) +
                 "</div><div class='map-status'></div></div><div class='map-rail'><div "
                 "class='map-fill'></div></div><div class='map-hints'>";
        for (unsigned i = 0; i < s.hint_count; ++i)
        {
            markup += "<div class='map-hint'><div class='map-key'>" + panelText(s.hints[i].key) + "</div><div>" +
                      panelText(s.hints[i].action) + "</div></div>";
        }
        markup += "</div>";
    }
    if (layer.legend && markup != layer.markup)
    {
        sheet->RemoveChild(layer.legend);
        layer.legend = nullptr;
    }
    std::string status = panelText(s.status);
    if (layer.legend && status != layer.status)
        layer.legend->GetChild(0)->GetChild(1)->SetInnerRML(status);
    layer.status = std::move(status);
    layer.markup = std::move(markup);
    return true;
}

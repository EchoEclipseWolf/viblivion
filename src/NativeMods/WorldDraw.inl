// Main-thread frame services; each geometry handle belongs to one package.
NavigationSnapshot navigation;
bool navigationUsed;
uint32_t VIB_MOD_CALL listPathCells(const VibPathCell** out)
{
    if (!out) return 0;
    *out = nullptr;
    if (!inFrame) return 0;
    navigationUsed = true;
    navigation.prepare(display->scanNavigation);
    return navigation.list(out);
}
int VIB_MOD_CALL readPathCell(uint32_t id, VibPathGraph* out)
{
    if (!inFrame || !out) return 0;
    navigationUsed = true;
    navigation.prepare(display->scanNavigation);
    return navigation.read(id, out);
}

struct DrawGroup { void* mesh; uint32_t revision; size_t vertices; bool seen; };
struct DrawOwner { std::map<uint64_t, DrawGroup> groups; size_t vertices = 0; };
std::map<void*, DrawOwner> drawOwners;
thread_local void* drawingPackage;
struct DrawBuilder {
    std::vector<VibDrawVertex> lines, triangles;
    uint64_t id;
    uint32_t revision;
    bool open = false, failed = false;
} builder;

int VIB_MOD_CALL beginGroup(void* owner, uint64_t id, uint32_t revision)
{
    if (!owner || owner != drawingPackage || builder.open) return 0;
    auto& groups = drawOwners[owner].groups;
    auto found = groups.find(id);
    if (found != groups.end()) {
        found->second.seen = true;
        if (found->second.revision == revision) return 1;
    }
    if (found == groups.end() && groups.size() >= 2048) return 0;
    builder.lines.clear();
    builder.triangles.clear();
    builder.id = id;
    builder.revision = revision;
    builder.failed = false;
    builder.open = true;
    return 2;
}
int VIB_MOD_CALL appendVertices(void* owner, uint32_t mode, const VibDrawVertex* vertices, uint32_t count)
{
    if (!owner || owner != drawingPackage || !builder.open || builder.failed) return 0;
    if (!vertices || !count || (mode != VIB_LINES && mode != VIB_TRIANGLES) ||
        count % (mode == VIB_LINES ? 2 : 3) || count > 262144 - builder.lines.size() - builder.triangles.size()) {
        builder.failed = true;
        return 0;
    }
    for (uint32_t i = 0; i < count; ++i) {
        const auto& v = vertices[i];
        if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z) || v.rgb > 0xffffff) {
            builder.failed = true;
            return 0;
        }
    }
    auto& dst = mode == VIB_LINES ? builder.lines : builder.triangles;
    dst.insert(dst.end(), vertices, vertices + count);
    return 1;
}
void VIB_MOD_CALL cancelGroup(void* owner)
{
    if (owner && owner == drawingPackage) builder.open = false;
}

int VIB_MOD_CALL finishGroup(void* owner)
{
    if (!owner || owner != drawingPackage || !builder.open) return 0;
    builder.open = false;
    if (builder.failed) return 0;
    auto& state = drawOwners.at(owner);
    size_t count = builder.lines.size() + builder.triangles.size();
    auto old = state.groups.find(builder.id);
    size_t previous = old != state.groups.end() ? old->second.vertices : 0;
    if (state.vertices - previous + count > 1048576) return 0;
    void* mesh = nullptr;
    if (count) {
        mesh = display->buildGeometry(builder.lines, builder.triangles);
        if (!mesh) return 0;
    }
    if (old != state.groups.end() && old->second.mesh) display->dropGeometry(old->second.mesh);
    state.groups[builder.id] = {mesh, builder.revision, count, true};
    state.vertices = state.vertices - previous + count;
    return 1;
}

void releaseGeometry(void* owner)
{
    auto it = drawOwners.find(owner);
    if (it == drawOwners.end()) return;
    for (auto& group : it->second.groups)
        if (group.second.mesh) display->dropGeometry(group.second.mesh);
    drawOwners.erase(it);
}

void sweepGeometry(bool clear)
{
    for (auto it = drawOwners.begin(); it != drawOwners.end();) {
        auto& state = it->second;
        for (auto g = state.groups.begin(); g != state.groups.end();) {
            if (!clear && g->second.seen) {
                g->second.seen = false;
                ++g;
            } else {
                if (g->second.mesh) display->dropGeometry(g->second.mesh);
                state.vertices -= g->second.vertices;
                g = state.groups.erase(g);
            }
        }
        if (state.groups.empty()) it = drawOwners.erase(it); else ++it;
    }
}

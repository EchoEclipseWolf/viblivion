// Package registrations survive suspension. Only scene objects have frame lifetime.
struct EffectChain {
    Package* base = nullptr;
    Package* nextBase = nullptr;
    std::vector<Package*> after;
};
std::map<std::string, EffectChain> effectChains;
bool effectChainsDirty = false;

bool validEffectSlot(const std::string& slot)
{
    auto separator = slot.find(':');
    if (separator == std::string::npos) return validId(slot);
    return validId(slot.substr(0, separator)) && validId(slot.substr(separator + 1));
}

bool precedes(const Package& a, const Package& b, const std::string& slot)
{
    const auto& x = a.effects.at(slot);
    const auto& y = b.effects.at(slot);
    if (x.mode != y.mode) return x.mode == VIB_EFFECT_REPLACE; // replace before fallback
    if (x.priority != y.priority) return x.priority > y.priority;
    return a.id < b.id;
}

void rebuildEffectChains()
{
    effectChains.clear();
    effectChainsDirty = false;
    for (auto& [id, p] : packages) {
        if (!p.running()) continue;
        for (const auto& [slot, handler] : p.effects) {
            auto& chain = effectChains[slot];
            if (handler.mode == VIB_EFFECT_APPEND) chain.after.push_back(&p);
            else if (!chain.base || precedes(p, *chain.base, slot)) {
                chain.nextBase = chain.base;
                chain.base = &p;
            } else if (!chain.nextBase || precedes(p, *chain.nextBase, slot)) chain.nextBase = &p;
        }
    }
    for (auto& [slot, chain] : effectChains)
        std::sort(chain.after.begin(), chain.after.end(), [&](Package* a, Package* b) { return precedes(*a, *b, slot); });
}

int VIB_MOD_CALL addEffect(void* owner, const char* slot, int32_t priority, unsigned mode, VibEffectCallback call, void* user)
{
    auto* p = static_cast<Package*>(owner);
    return p && std::this_thread::get_id() == mainThread && p->state == State::Loading && !p->modifierOnly &&
        slot && validEffectSlot(slot) && mode <= VIB_EFFECT_FALLBACK && call && p->effects.size() < 64 &&
        p->effects.emplace(slot, EffectHandler{priority, mode, call, user}).second;
}

int VIB_MOD_CALL configureEffect(void* owner, const char* slot, int32_t priority, unsigned mode)
{
    if (!inFrame || !owner || owner != drawingPackage || !slot || mode > VIB_EFFECT_FALLBACK) return 0;
    auto& handlers = static_cast<Package*>(owner)->effects;
    auto h = handlers.find(slot);
    if (h == handlers.end()) return 0;
    if (h->second.priority != priority || h->second.mode != mode) {
        h->second.priority = priority;
        h->second.mode = mode;
        rebuildEffectChains();
    }
    return 1;
}

const char* VIB_MOD_CALL effectWinner(void* owner, const char* slot, int omitSelf)
{
    if (!slot || std::this_thread::get_id() != mainThread) return nullptr;
    if (!effectChainsDirty && owner && static_cast<Package*>(owner)->state == State::Active) {
        auto it = effectChains.find(slot);
        if (it == effectChains.end()) return nullptr;
        auto* base = it->second.base;
        if (omitSelf && base == owner) base = it->second.nextBase;
        return base ? base->id.c_str() : nullptr;
    }
    const Package* best = nullptr;
    for (const auto& [id, p] : packages) {
        if (!p.running() || (omitSelf && &p == owner)) continue;
        auto h = p.effects.find(slot);
        if (h != p.effects.end() && h->second.mode != VIB_EFFECT_APPEND && (!best || precedes(p, *best, slot))) best = &p;
    }
    return best ? best->id.c_str() : nullptr;
}

struct SpriteBatch { void* mesh = nullptr; std::vector<VibSceneSprite> sprites; };
struct EffectVisual {
    Package* source = nullptr;
    std::map<std::string, SpriteBatch> batches;
    const std::string* lastTexture = nullptr;
    SpriteBatch* lastBatch = nullptr;
    bool seen = false;
    bool snowSubmitted = false;
    unsigned submitted = 0, casts = 0;
};
using EffectMeshes = std::map<std::string, EffectVisual>;
std::map<Package*, EffectMeshes> effectMeshes;
thread_local EffectVisual* submitting = nullptr;
thread_local void* effectOwner = nullptr;
thread_local const VibEffectPoint* weatherWind = nullptr;
thread_local const VibEffectFrame* snowFrame = nullptr;
EffectVisual* snowOwner = nullptr;

int VIB_MOD_CALL submitBlizzard(void* owner, const VibBlizzardSettings* s)
{
    if (!submitting || owner != effectOwner || !snowFrame || !weatherWind || !s || !display || !display->blizzard ||
        submitting->snowSubmitted || (snowOwner && snowOwner != submitting) || s->particles < 1000 ||
        s->particles > 200000 || !s->visible || s->visible > 8 || !s->simulation || s->simulation > 8 ||
        !s->collision || s->collision > 8 || !s->quality || s->quality > 4 || !s->budget_ms || s->budget_ms > 8 ||
        s->height < 64 || s->height > 1472 || !s->wall_time || s->wall_time > 4 || s->paths > 1 || s->wind > 200 ||
        s->gusts > 200 || s->flakes > 200 || s->powder > 200)
        return 0;
    if (!display->blizzard(snowFrame, weatherWind, s))
        return 0;
    submitting->snowSubmitted = true;
    snowOwner = submitting;
    return 1;
}

void retireBlizzard(EffectVisual& visual)
{
    if (snowOwner != &visual)
        return;
    display->blizzard(nullptr, nullptr, nullptr);
    snowOwner = nullptr;
}

int VIB_MOD_CALL readWeatherWind(void* owner, VibEffectPoint* out)
{
    if (!submitting || owner != effectOwner || !weatherWind || !out)
        return 0;
    *out = *weatherWind;
    return 1;
}

void dropBatches(EffectVisual& visual)
{
    retireBlizzard(visual);
    for (auto& [texture, batch] : visual.batches)
        if (batch.mesh) display->dropGeometry(batch.mesh);
}

void releaseEffectMeshes(Package* p)
{
    for (auto owner = effectMeshes.begin(); owner != effectMeshes.end();) {
        auto& slots = owner->second;
        for (auto it = slots.begin(); it != slots.end();) {
            if (owner->first == p || it->second.source == p) {
                dropBatches(it->second);
                it = slots.erase(it);
            } else ++it;
        }
        if (slots.empty()) owner = effectMeshes.erase(owner); else ++owner;
    }
}

bool finitePoint(VibEffectPoint p) { return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z); }
struct Emission { Package* source; VibEffectFrame frame; };
std::map<std::string, Emission> emissions;
unsigned ownerEmissions = 0;
int VIB_MOD_CALL emitEffect(void* owner, const char* id, const VibEffectFrame* frame)
{
    if (!inFrame || !owner || owner != drawingPackage || !id || !validId(id) || !frame ||
        ownerEmissions >= 32 || !finitePoint(frame->anchor) || !std::isfinite(frame->seconds) ||
        frame->seconds < 0 || !(frame->intensity >= 0 && frame->intensity <= 1)) return 0;
    auto* p = static_cast<Package*>(owner);
    if (!emissions.emplace(p->id + ":" + id, Emission{p, *frame}).second) return 0;
    ++ownerEmissions;
    return 1;
}
int VIB_MOD_CALL submitSprite(void* owner, const char* texture, const VibSceneSprite* s)
{
    if (!submitting || owner != effectOwner || !s || !finitePoint(s->position) || !(s->radius > 0 && s->radius <= 65536) ||
        !(s->opacity >= 0 && s->opacity <= 1) || !(s->u0 >= 0 && s->u0 < s->u1 && s->u1 <= 1) ||
        !(s->v0 >= 0 && s->v0 < s->v1 && s->v1 <= 1) || s->rgb > 0xffffff || !texture || submitting->submitted >= 4096) return 0;
    if (!submitting->lastTexture || *submitting->lastTexture != texture) {
        std::string path(texture);
        if (path.size() > 240 || path.compare(0, 9, "textures/") || path.find("..") != std::string::npos ||
            path.find_first_of("\\:") != std::string::npos || path.back() == '/') return 0;
        auto& batches = submitting->batches;
        if (batches.size() >= 16 && !batches.count(path)) return 0;
        auto it = batches.try_emplace(std::move(path)).first;
        submitting->lastTexture = &it->first;
        submitting->lastBatch = &it->second;
    }
    submitting->lastBatch->sprites.push_back(*s);
    ++submitting->submitted;
    return 1;
}
int VIB_MOD_CALL castSegment(void* owner, VibEffectPoint from, VibEffectPoint to, VibEffectPoint* hit)
{
    return submitting && owner == effectOwner && hit && finitePoint(from) && finitePoint(to) &&
        submitting->casts++ < 128 && display->castSegment(from, to, *hit);
}

void reject(Package&, const std::string&);
bool invokeEffect(Package& p, const char* slot, VibEffectFrame frame, Package* source)
{
    if (!p.running()) return false;
    auto& slots = effectMeshes[&p];
    frame.restarted = !slots.count(slot);
    auto& visual = slots[slot];
    visual.source = source;
    visual.seen = true;
    visual.snowSubmitted = false;
    visual.casts = visual.submitted = 0;
    visual.lastTexture = nullptr;
    visual.lastBatch = nullptr;
    effectOwner = &p;
    submitting = &visual;
    snowFrame = !source && std::strcmp(slot, "weather.snow") == 0 ? &frame : nullptr;
    const auto handler = p.effects.at(slot);
    bool ok = handler.call(handler.user, slot, &frame) != 0;
    snowFrame = nullptr;
    submitting = nullptr;
    effectOwner = nullptr;
    if (!visual.snowSubmitted)
        retireBlizzard(visual);
    if (!ok) {
        releaseEffectMeshes(&p);
        reject(p, "effect callback failed");
        return false;
    }
    for (auto it = visual.batches.begin(); it != visual.batches.end();) {
        auto& batch = it->second;
        if (batch.sprites.empty()) {
            if (batch.mesh) display->dropGeometry(batch.mesh);
            it = visual.batches.erase(it);
        } else {
            batch.mesh = display->updateSprites(batch.mesh, it->first.c_str(), batch.sprites);
            batch.sprites.clear();
            ++it;
        }
    }
    return true;
}

bool drawEffect(const EffectChain& chain, const char* slot, VibEffectFrame frame, Package* source)
{
    bool replaced = chain.base && invokeEffect(*chain.base, slot, frame, source);
    for (auto* p : chain.after) invokeEffect(*p, slot, frame, source);
    return replaced;
}

void sweepEffectVisuals(bool authored, bool clear)
{
    for (auto owner = effectMeshes.begin(); owner != effectMeshes.end();) {
        auto& slots = owner->second;
        for (auto it = slots.begin(); it != slots.end();) {
            auto& visual = it->second;
            if ((visual.source != nullptr) != authored) { ++it; continue; }
            if (!clear && visual.seen) { visual.seen = false; ++it; }
            else { dropBatches(visual); it = slots.erase(it); }
        }
        if (slots.empty()) owner = effectMeshes.erase(owner); else ++owner;
    }
}

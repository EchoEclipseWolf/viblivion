// Game-side producers for the generic details, input and overlay services.
#if defined(VIBLIVION)
#include "NativeMods/Activity.h"
#include "NativeMods/Shortcuts.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/Package.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Port/SettingsUI/SettingsView.h"
#include "OBSE/Access.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESActorBase.h"
#include "GameGeography.inl"
#include "GameWorldMap.inl"

static int VIB_MOD_CALL ActorProfile(uint32_t id, VibActorProfile* out)
{
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(id));
    if (!actor || actor->GetDeleted()) return 0;
    auto* base = actor->GetActorBase(false);
    if (!base || base->GetDeleted()) return 0;
    const char* name = actor->GetFullName();
    std::snprintf(out->name, sizeof(out->name), "%s", name ? name : "");
    out->level = actor->GetLevel();
    out->services = OBSEAccess::TESAIForm_AIData(base).iServiceFlags;
    if (auto* cell = actor->GetSaveParentCell()) out->save_cell_id = cell->GetFormID();
    out->essential = base->GetEssential();
    out->dead = actor->IsDead(false);
    if (auto* role = actor->GetClass()) {
        out->guard = role->IsGuard();
        out->class_id = role->GetFormID();
        std::snprintf(out->class_name, sizeof(out->class_name), "%s", role->TESFullName::GetFullName());
    }
    return 1;
}

static int VIB_MOD_CALL ActorSkills(uint32_t id, float* out)
{
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(id));
    if (!actor || actor->GetDeleted() || !actor->GetActorBase(false)) return 0;
    for (int i = ActorValue::ARMORER; i <= ActorValue::SPEECHCRAFT; ++i)
        out[i - ActorValue::ARMORER] = actor->GetActorFloatValue(static_cast<ActorValue::Index>(i));
    return 1;
}

static int VIB_MOD_CALL InspectActor(uint32_t id, VibActorDetails* out)
{
    if (!ReadNativeModActor(id, &out->actor)) return 0;
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(id));
    out->level = actor->GetLevel();
    out->magicka = actor->GetActorFloatValue(ActorValue::MAGICKA);
    out->fatigue = actor->GetActorFloatValue(ActorValue::FATIGUE);
    for (unsigned i = 0; i < 8; ++i)
        out->attributes[i] = actor->GetActorFloatValue(static_cast<ActorValue::Index>(i));
    if (auto* package = actor->GetCurrentPackage()) {
        out->package_id = package->GetFormID();
        NativeMods::CopyFormName(package, out->package_name, sizeof(out->package_name));
        if (unsigned(package->GetPackType()) < 33)
            std::snprintf(out->package_type, sizeof(out->package_type), "%s", package->GetPackageTypeName());
    }
    return 1;
}

static int VIB_MOD_CALL ActorAnchor(uint32_t id, float* x, float* y, float* z)
{
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(id));
    if (!actor || actor->GetDeleted() || actor->GetDisabled() || !actor->Get3D() ||
        !actor->Get3D()->GetParent())
        return 0;
    if (!tes || (tes->GetInterior() ? actor->GetParentCell() != tes->GetInterior()
                                    : actor->GetWorldSpace() != tes->GetWorldSpace()))
        return 0;
    const auto& loc = actor->GetLocationOnReference();
    *x = loc.x;
    *y = loc.y;
    *z = loc.z + actor->GetHeight();
    return 1;
}

static int VIB_MOD_CALL ProjectPoint(float x, float y, float z, float* sx, float* sy)
{
    if (Interface::GetMenuMode() || Interface::IsConsoleVisible()) return 0;
    auto* camera = Main::WorldRootCamera();
    if (!camera) return 0;
    const float* m = camera->GetWorldToCameraMatrix();
    auto dot = [&](unsigned i) { return x * m[i] + y * m[i + 1] + z * m[i + 2] + m[i + 3]; };
    float w = dot(12);
    if (!(w > 0.001f)) return 0;
    const float depth = dot(8) / w;
    if (!(depth >= 0 && depth <= 1)) return 0;
    *sx = .5f + .5f * dot(0) / w;
    *sy = .5f - .5f * dot(4) / w;
    return *sx >= 0 && *sx <= 1 && *sy >= 0 && *sy <= 1;
}

static bool ShortcutPressed(uint32_t chord)
{
    auto* keys = appMain ? appMain->GetControls() : nullptr;
    return keys && keys->GetKeyboardButton(chord & 255, 1) &&
           (chord & ~255u) == NativeMods::modifierMask(keys) && !settingsui::IsOpen() &&
           !Interface::IsConsoleVisible();
}
#include "GameNavigation.inl"
#include "GameWorldDraw.inl"
#include "GameSceneParticles.inl"
#include "GameBlizzard.inl"
#include "OBSE/Commands_PathGrid.h"
static TESObjectREFR* LoadedReference(uint32_t id)
{
    if (!tes || !pPlayer || !pSaveLoadGame || pSaveLoadGame->GetLoading())
        return nullptr;
    auto* ref = dynamic_cast<TESObjectREFR*>(LookupFormByID(id));
    if (!ref || ref->GetDeleted() || ref->GetDisabled() || !ref->GetParentCell() || !ref->GetObjectReference() ||
        ref->GetObjectReference()->GetDeleted())
        return nullptr;
    if (auto* interior = tes->GetInterior())
        return ref->GetParentCell() == interior ? ref : nullptr;
    auto* world = tes->GetWorldSpace();
    if (!world || ref->GetWorldSpace() != world)
        return nullptr;
    if (ref->GetParentCell() == world->GetPersistentCell())
        return tes->IsCoordInLoadedArea(ref->GetLocationOnReference()) ? ref : nullptr;
    return ref->GetParentCell()->GetAttached() ? ref : nullptr;
}

static bool ActivateReference(uint32_t id, uint32_t expectedBase)
{
    auto* ref = LoadedReference(id);
    if (!ref || ref == pPlayer || ref->GetDestroyed() ||
        (expectedBase && ref->GetObjectReference()->GetFormID() != expectedBase))
        return false;
    return ref->Activate(pPlayer, false, nullptr, 1);
}

static bool PlayReferenceShader(uint32_t id, uint32_t shaderId, float seconds)
{
    auto* ref = LoadedReference(id);
    auto* shader = dynamic_cast<TESEffectShader*>(LookupFormByID(shaderId));
    if (!ref || !ref->Get3D() || !shader || shader->GetDeleted())
        return false;
    auto* effect = new MagicShaderHitEffect(ref, shader, seconds);
    if (!effect->Init())
    {
        delete effect;
        return false;
    }
    g_processManager.AddTempEffect(effect);
    return true;
}

static const NativeMods::DisplayHooks gameDisplay{
    {InspectActor, ActorAnchor},
    ProjectPoint,
    settingsui::ClearPanels,
    settingsui::SubmitPanel,
    ShortcutPressed,
    ScanNavigation,
    BuildWorldGeometry,
    DropSceneObject,
    SetAttachedPathEdge,
    UpdateSceneSprites,
    CastSceneSegment,
    ActorProfile,
    ActorSkills,
    &gameGeography,
    ReadActorPose,
    ActivateReference,
    [](const char* text, float seconds) { return Interface::ShowNotify(text, seconds, nullptr, nullptr); },
    PlayReferenceShader,
    UpdateBlizzard,
    ReadMapFrame,
    DrawMapLayer,
    ShortcutHeld,
    MapMenu::Playback,
    MapMenu::Snapshot,
    [] { return NativeMods::MapTravelSerial(); },
    MapMenu::Replay};
static auto* displayHooks = &gameDisplay;
#else
static const NativeMods::DisplayHooks* displayHooks = nullptr;
#endif

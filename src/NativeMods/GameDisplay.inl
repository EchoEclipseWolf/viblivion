// Game-side producers for the generic details, input and overlay services.
#if defined(VIBLIVION)
#include "NativeMods/Activity.h"
#include "NativeMods/Shortcuts.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/Package.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Port/SettingsUI/SettingsView.h"
#include "OBSE/Access.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESActorBase.h"
#include "GameGeography.inl"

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
#include "OBSE/Commands_PathGrid.h"
static const NativeMods::DisplayHooks gameDisplay{{InspectActor, ActorAnchor},
                                                  ProjectPoint,
                                                  settingsui::ClearPanels,
                                                  settingsui::SubmitPanel,
                                                  ShortcutPressed,
                                                  ScanNavigation, BuildWorldGeometry,
                                                  DropSceneObject, SetAttachedPathEdge, UpdateSceneSprites, CastSceneSegment,
                                                  ActorProfile, ActorSkills, &gameGeography, ReadActorPose};
static auto* displayHooks = &gameDisplay;
#else
static const NativeMods::DisplayHooks* displayHooks = nullptr;
#endif

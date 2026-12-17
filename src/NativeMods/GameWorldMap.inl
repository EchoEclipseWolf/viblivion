#include "Oblivion/Interface/Menus/MapMenu.h"
#include "NativeMods/MapTravel.h"
#include "TESShared/BSTimer.h"
#ifdef VIBLIVION_SDL
#include "Port/Platform.h"
#endif

static bool ShortcutHeld(uint32_t chord)
{
    auto* keys = appMain ? appMain->GetControls() : nullptr;
    return keys && keys->GetKeyboardButton(chord & 255, 0) && (chord & ~255u) == NativeMods::modifierMask(keys) &&
           !settingsui::IsOpen() && !Interface::IsConsoleVisible();
}

static bool ReadMapFrame(VibMapFrame& frame)
{
    if (!tes || !pPlayer || !pPlayer->GetParentCell() || !pSaveLoadGame || pSaveLoadGame->GetLoading())
        return false;
    frame.frame = Main::QFrameCount();
    frame.seconds = appTimer.GetSeconds();
    frame.paused = Interface::GetMenuMode() || Interface::IsConsoleVisible() || settingsui::IsOpen();
    // Use the same position as the journal arrow, including while mounted.
    auto* world = pPlayer->GetWorldSpace();
    if (world && world == tes->GetWorldSpace() && !tes->GetInterior() && !pPlayer->GetParentCell()->GetInterior())
    {
        const auto& pos = pPlayer->GetLocationOnReference();
        frame.x = pos.x;
        frame.y = pos.y;
        frame.world_id = world->GetFormID();
        if (auto* parent = world->GetParentWorld())
            frame.parent_id = parent->GetFormID();
    }
    settingsui::MapView view;
    if (!frame.paused || !MapMenu::GetWorldMapView(view))
        return true;
    frame.map_id = view.id;
#ifdef VIBLIVION_SDL
    auto* controls = appMain->GetControls();
    if (controls && controls->IsPadInUse())
    {
        frame.gamepad = VIB_MAP_PAD_Y;
        const auto family = port::InputPadFamily(controls->uiActivePad);
        if (family == port::PAD_FAMILY_PLAYSTATION)
            frame.gamepad = VIB_MAP_PAD_TRIANGLE;
#ifndef __SWITCH__
        // Native Switch maps by label. Desktop SDL maps by position.
        if (family == port::PAD_FAMILY_NINTENDO)
            frame.gamepad = VIB_MAP_PAD_X;
#endif
        // XGamePad indices as in GamepadUI::Dispatch. Observe held states only.
        const unsigned buttons[] = {8, 13, 5, 4, 2, 1};
        for (unsigned i = 0; i < 6; ++i)
            if (controls->GetPadButtonState(buttons[i]) & 1)
                frame.buttons |= 1u << i;
    }
#endif
    return true;
}

static bool DrawMapLayer(const VibMapLayer& layer)
{
    return settingsui::SubmitMapLayer(layer, MapMenu::GetWorldMapView);
}

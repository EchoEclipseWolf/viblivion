#include "Oblivion/Interface/SettingsMenu.h"

#if defined(VIBLIVION) && !defined(XENON)
#include <algorithm>
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
#include <SDL_misc.h>
#include <SDL_clipboard.h>
#endif
#include "NativeMods/ModSettings.h"
#include "NativeMods/Records.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "NativeMods/Shortcuts.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/DynamicSnow.h"

#ifdef VIBLIVION_SDL
extern SettingT<INISettingCollection> bLowerStickRunThreshold;
extern SettingT<INISettingCollection> bAnalogMovement;
#endif

namespace {
// F11 is a singleton. Keep edits through tab switches until the overlay closes.
std::vector<NativeMods::MenuPackage> modEdits;
bool preferModAssets;
unsigned pendingRecordFields;
bool pendingBarterRefresh;

void RefreshGameplayMenus(unsigned changed)
{
    if (changed & (1u << VIB_PLAYER_STRENGTH_CAPACITY)) {
        Tile* inventory = Tile::GetMenuByClass(Interface::eInventoryMenu);
        Tile* container = Tile::GetMenuByClass(Interface::eContainerMenu);
        if (pPlayer && (inventory || container)) {
            // Refresh the displayed limit without discarding the current item or drag state.
            float carried, capacity;
            pPlayer->GetInventoryEncumbrance(carried, capacity);
            if (inventory) inventory->Set(Tile::eUser7, (SInt32)capacity);
            if (container) container->Set(Tile::eUser14, (SInt32)capacity);
        }
    }
    if (changed & (1u << VIB_PLAYER_SPELL_COST)) SettingsMenu::QueueRecordRefresh(1u << VIB_RECORD_SPELL_COST);
    if (changed & NativeMods::RefreshBarter) pendingBarterRefresh = true;
}

bool SetPackageEnabled(const std::string& id, bool enabled)
{
    unsigned changed = 0;
    if (!NativeMods::SetLiveEnabled(id, enabled, changed)) return false;
    RefreshGameplayMenus(changed);
    return true;
}

// An empty modal gives the game its usual pause and input ownership. RmlUi draws every visible control.
const char modal[] = "<menu name=\"QuickSettings\"><class>1031</class><stackingtype>&no_click_past;</stackingtype>"
                     "<explorefade>0.03</explorefade></menu>";

std::string Text(Tile* tile, int trait = Tile::eString)
{
    const char* text = tile ? tile->GetString(trait) : nullptr;
    return text ? text : "";
}

std::string Label(Tile* root, const std::string& name, const char* fallback)
{
    std::string label = Text(Tile::SearchForTileByName(root, name.c_str()));
    while (!label.empty() && (label.back() == ':' || label.back() == ' '))
        label.pop_back();
    return label.empty() ? fallback : label;
}
}

void SettingsMenu::QueueRecordRefresh(unsigned fields)
{
    pendingRecordFields |= fields;
}

bool SettingsMenu::HandleShortcuts(InterfaceManager& ui)
{
    Tile* root = Tile::GetMenuByClass(CLASS);
    const unsigned changed = NativeMods::PollCatalog();
    RefreshGameplayMenus(changed);
    if ((changed & NativeMods::RefreshModList) && settingsui::IsOpen())
        settingsui::modbrowser::ReplacePackages(modEdits, NativeMods::MenuPackages(modEdits));
    // A confirmation or quantity dialog still holds pointers to the selected row.
    if ((pendingRecordFields || pendingBarterRefresh) && !Tile::GetMenuByClass(Interface::eMessageMenu) &&
        !Tile::GetMenuByClass(Interface::eQuantityMenu) && !Tile::GetMenuByClass(CLASS)) {
        const bool items = (pendingRecordFields & ((1u << VIB_RECORD_WEIGHT) | (1u << VIB_RECORD_VALUE) |
            (1u << VIB_RECORD_WEAPON_DAMAGE))) != 0;
        if (items) InventoryMenu::UpdateList();
        if (items || pendingBarterRefresh) ContainerMenu::UpdateList();
        if (pendingRecordFields & (1u << VIB_RECORD_SPELL_COST)) {
            MagicMenu::UpdateList();
            if (auto* tile = Tile::GetMenuByClass(Interface::eSpellPurchaseMenu))
                static_cast<SpellPurchaseMenu*>(tile->GetMenu())->UpdateSpellList();
            if (auto* tile = Tile::GetMenuByClass(Interface::eSpellMakingMenu))
                static_cast<SpellMakingMenu*>(tile->GetMenu())->UpdateAddedEffects();
        }
        pendingRecordFields = 0;
        pendingBarterRefresh = false;
    }
    Controls* controls = appMain->GetControls();
    bool toggle = controls->GetKeyboardButton(0x57, 1) != 0; // F11, pressed this frame.
    if (root)
    {
        settingsui::SetForeground(ui.GetEnterStackTop() == CLASS);
        if (ui.GetEnterStackTop() != CLASS)
            return root->GetMenu()->xFadeState == FADING_OUT;
        SettingsMenu* menu = static_cast<SettingsMenu*>(root->GetMenu());
        if (settingsui::WaitingForKey()) {
            for (unsigned scan = 1; scan <= 0x58; ++scan) {
                if (controls->GetKeyboardButton(scan, 1))
                    settingsui::BindKey(scan | NativeMods::modifierMask(controls));
            }
            return true;
        }
        if (toggle || (controls->GetKeyboardButton(0x01, 1) && !settingsui::HandleBack()))
            menu->Close();
        else
        {
            if (menu->source && menu->source != Tile::GetMenuByClass(menu->tab == Video ? Interface::eVideoMenu : Interface::eAudioMenu))
                menu->SetTab(menu->tab);
            settingsui::SetScale(ui.QUIScale());
#ifdef VIBLIVION_SDL
            const bool mouse = !Controls::PadUI();
#else
            const bool mouse = true;
#endif
            settingsui::Pointer(ui.GetCursorX() / ui.GetScreenWidth(), ui.GetCursorY() / ui.GetScreenHeight(),
                controls->GetMouseButton(0, 0) != 0, -ui.GetMouseWheel() / 120.0f, mouse);
            ui.GetCursor()->Set(Tile::eVisible, 1.0f);
            switch (settingsui::TakeAction())
            {
            case settingsui::Action::Close: menu->Close(); return true;
            case settingsui::Action::Mods: if (menu->tab != Mods) menu->SetTab(Mods); break;
            case settingsui::Action::Video: if (menu->tab != Video) menu->SetTab(Video); break;
            case settingsui::Action::Audio: if (menu->tab != Audio) menu->SetTab(Audio); break;
            case settingsui::Action::Controls: if (menu->tab != ControlsTab) menu->SetTab(ControlsTab); break;
            default: break;
            }
            settingsui::RefreshValues();
        }
        return true;
    }
    if (!toggle || (ui.GetMenuMode() != 1 && ui.GetMenuMode() != 2)
        || ui.GetEnterStack(8) || Interface::IsConsoleVisible()
        || Interface::IsMenuIDVisible(Interface::eLoadingMenu, FADE_NOT_HIDDEN))
        return false;
    Open(ui);
    return true;
}

SettingsMenu::Tab SettingsMenu::lastTab = SettingsMenu::Unopened;

void SettingsMenu::Open(InterfaceManager& ui)
{
    if (Tile::GetMenuByClass(CLASS)) return;
    const bool fromPause = ui.GetEnterStackTop() == Interface::ePauseMenu;
    Tab initial = lastTab;
    if (initial == Unopened)
        initial = fromPause ? Mods : (ui.GetEnterStackTop() == Interface::eAudioMenu ? Audio : Video);
    float depth = Tile::GetMaximumDepth();
    settingsui::SetScale(ui.QUIScale());
    if (!settingsui::Open()) return;
    Tile* root = ui.GetMenusRoot()->ReadXMLText("QuickSettings.xml", modal);
    if (!root) { settingsui::Close(); return; }
    SettingsMenu* menu = dynamic_cast<SettingsMenu*>(root->GetMenu());
    if (!menu)
    {
        delete root;
        settingsui::Close();
        return;
    }
    menu->SetMenuTile(static_cast<TileMenu*>(root));
    root->Set(Tile::eDepth, depth);
    Main::SnapshotVideoSettings();
    modEdits = NativeMods::MenuPackages();
    preferModAssets = NativeMods::PreferModAssets();
    menu->SetTab(initial);
    if (fromPause) PauseMenu::Hide();
    menu->PrepForVisibility(false);
}

SettingsMenu::~SettingsMenu()
{
    if (settingsui::IsOpen()) settingsui::Close();
    ReleaseSource();
}

void SettingsMenu::ReleaseSource()
{
    items.clear();
    if (ownsSource && Tile::GetMenuByClass(tab == Video ? Interface::eVideoMenu : Interface::eAudioMenu) == source)
        delete source;
    source = nullptr;
    ownsSource = false;
}

void SettingsMenu::Close()
{
    if (xFadeState == FADING_OUT)
        return;
    if (settingsui::IsOpen()) settingsui::Close();
    ReleaseSource();
    pMenu->Set(Tile::eVisible, 2.0f);
    pMenu->Set(0x1772, 2.0f); // The normal menu stack pops now and deletes the tiles after the fade.
    StartFadeOut();
    if (InterfaceManager::Instance(false, true)->GetEnterStackTop() == Interface::ePauseMenu)
        PauseMenu::Show();
    RefreshGameplayMenus(NativeMods::ApplyMenu(modEdits, preferModAssets));
}

void SettingsMenu::SetTab(Tab next)
{
    ReleaseSource();
    lastTab = tab = next;
    if (tab == ControlsTab) {
#ifdef VIBLIVION_SDL
        items.push_back({"360-degree stick movement", false,
            [] { return bAnalogMovement.uValue.b ? "On" : "Off"; },
            [](int) {
                bAnalogMovement.uValue.b = !bAnalogMovement.uValue.b;
                VideoMenu::QueueSettingsSave();
            }, {}, "Controller movement"});
        items.push_back({"Run at 80% stick tilt", false,
            [] { return bLowerStickRunThreshold.uValue.b ? "On" : "Off"; },
            [](int) {
                bLowerStickRunThreshold.uValue.b = !bLowerStickRunThreshold.uValue.b;
                VideoMenu::QueueSettingsSave();
            }, {}, "Controller movement"});
#else
        items.push_back({"360-degree stick movement", false, [] { return "Unavailable"; }, {}, [] { return false; }, "Controller movement"});
        items.push_back({"Run at 80% stick tilt", false, [] { return "Unavailable"; }, {}, [] { return false; }, "Controller movement"});
#endif
        settingsui::Populate(settingsui::Action::Controls, items);
        return;
    }
    if (tab == Mods) {
        settingsui::ModBrowserServices browser{NativeMods::PackageLog, NativeMods::RefreshPage, NativeMods::SetLiveOption, NativeMods::PressPageButton, SetPackageEnabled};
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
        browser.openUrl = [](const std::string& url) { SDL_OpenURL(url.c_str()); };
        browser.clipboard = []() {
            char* value = SDL_GetClipboardText();
            std::string text = value ? value : "";
            SDL_free(value);
            return text;
        };
#endif
        settingsui::PopulateMods(modEdits, browser, preferModAssets);
        return;
    }
    const int id = tab == Video ? Interface::eVideoMenu : Interface::eAudioMenu;
    source = Tile::GetMenuByClass(id);
    if (!source)
    {
        // Borrow an open stock page, including its pending changes. Otherwise create its native controls
        // once and take the private page out of input, drawing and the menu manager's idle traversal.
        const bool created = tab == Video ? VideoMenu::Create() : AudioMenu::Create();
        source = Tile::GetMenuByClass(id);
        ownsSource = source != nullptr;
        if (source && created)
        {
            Menu* native = source->GetMenu();
            InterfaceManager::ClearTimer(native);
            InterfaceManager::Instance(false, true)->PopFromEnterStack(id, true);
            native->SetIsModal(0);
            native->xFadeState = FADE_HIDDEN;
            source->Set(Tile::eVisible, 1.0f);
            source->SetParent(nullptr, nullptr);
        }
        else
            ReleaseSource();
    }
    if (source)
    {
        if (tab == Video)
            AddVideoItems();
        else
            AddAudioItems();
    }
    // Overlay-only controls can append an Item here with their own read/change callbacks.
    settingsui::Populate(tab == Audio ? settingsui::Action::Audio : settingsui::Action::Video, items);
}

void SettingsMenu::AddSlider(const std::string& label, Tile* bar, bool percent, std::function<void()> apply)
{
    if (!bar)
        return;
    items.push_back({label, true, [bar, percent] {
        return std::to_string((int)(bar->GetFloat(Tile::eUser7) + 0.5f)) + (percent ? "%" : "");
    }, [bar, percent, apply](int dir) {
        float step = percent ? 5.0f : 1.0f;
        const float before = bar->GetFloat(Tile::eUser7);
        bar->Set(Tile::eUser5, dir * step);
        bar->Set(Tile::eUser5, 0.0f);
        if (bar->GetFloat(Tile::eUser7) != before)
            apply();
    }, [bar] { return bar->GetFloat(Tile::eUser13) != 1.0f; }});
}

void SettingsMenu::AddAudioItems()
{
    auto* audio = static_cast<AudioMenu*>(source->GetMenu());
    static const struct { const char* key; const char* label; int id; } volumes[] = {
        {"master", "Master Volume", AudioMenu::eMasterScrollBar}, {"music", "Music Volume", AudioMenu::eMusicScrollBar},
        {"voice", "Voice Volume", AudioMenu::eVoiceScrollBar}, {"effect", "Effects Volume", AudioMenu::eEffectsScrollBar},
        {"foot", "Footstep Volume", AudioMenu::eFootStepsScrollBar}
    };
    for (const auto& volume : volumes)
        AddSlider(Label(source, std::string("audio_") + volume.key + "_label", volume.label),
            audio->GetTileByID(volume.id), true, [audio] {
                audio->DoIdle();
                AudioMenu::SaveVolumes(); // Copies the live mixer levels into the shared settings.
                VideoMenu::QueueSettingsSave();
            });
}

void SettingsMenu::AddVideoItems()
{
    auto* video = static_cast<VideoMenu*>(source->GetMenu());
    const char* section = "Resolution";
    for (int index = 0; ; ++index)
    {
        const char* portLabel = nullptr;
        int leftID = 0, trait = 0;
        const char* key = VideoMenu::SettingsRow(index, portLabel, leftID, trait);
        if (!key)
            break;
        const std::string prefix = std::string("video_") + key;
        if (!strcmp(key, "uiscale")) section = "Display";
        else if (!strcmp(key, "antialias")) section = "Rendering";
        else if (!strcmp(key, "fov")) section = "View distance";
        else if (!strcmp(key, "texsize")) section = "Detail";
        else if (!strcmp(key, "intshad")) section = "Shadows and lighting";
        else if (!strcmp(key, "water_detail")) section = "Water and effects";
        if (portLabel)
        {
            bool window = !strcmp(key, "window");
            bool stepper = !window && strcmp(key, "showfps") && strcmp(key, "vsync") && strcmp(key, "adaptive");
            items.push_back({portLabel, stepper, [this, trait] { return Text(source, trait); },
                [this, video, leftID, trait](int dir) {
                    const std::string before = Text(source, trait);
                    video->DoPortClick(leftID + (dir > 0), true);
                    if (Text(source, trait) != before)
                        VideoMenu::QueueSettingsSave();
                }, {}, section});
            continue;
        }
        const std::string label = Label(source, prefix + "_label", key);
        auto find = [&](const char* suffix) { return Tile::SearchForTileByName(source, (prefix + suffix).c_str()); };
        if (Tile* bar = find("_slider"))
        {
            AddSlider(label, bar, strcmp(key, "intshad") && strcmp(key, "extshad"), [video, bar] {
                video->ApplyOverlayControl((int)bar->GetFloat(Tile::eID));
            });
            items.back().section = section;
        }
        else if (Tile* button = find("_button"))
        {
            items.push_back({label, false, [button] { return Text(button); }, [button, video](int) {
                video->ClickOverlayControl(button);
            }, [button] { return button->GetFloat(Tile::eUser1) != 1.0f; }, section});
        }
        else
        {
            Tile* left = find("_left"), *right = find("_right"), *value = find("_text");
            if (left && right && value)
                items.push_back({label, true, [value] { return Text(value); }, [left, right, video](int dir) {
                    Tile* button = dir < 0 ? left : right;
                    video->ClickOverlayControl(button);
                }, {}, section});
        }
    }
    // Display switches come first. Preserve Oblivion's order within each section.
    auto display = std::find_if(items.begin(), items.end(), [](const settingsui::Item& i) { return i.section == "Display"; });
    auto after = std::find_if(display, items.end(), [](const settingsui::Item& i) { return i.section != "Display"; });
    std::rotate(items.begin(), display, after);
    items.push_back({"Deformable snow", false,
        [] { return DynamicSnow::Enabled() ? "On" : "Off"; },
        [](int) { DynamicSnow::Toggle(); VideoMenu::QueueSettingsSave(); }, {}, "Snow"});
    items.push_back({"Snow depth", true,
        [] { return std::to_string(int(DynamicSnow::Depth() + 0.5f)) + " units"; },
        [](int dir) { DynamicSnow::AdjustDepth(dir); VideoMenu::QueueSettingsSave(); }, DynamicSnow::Enabled, "Snow"});
    items.push_back({"Max visible distance", true,
        [] { return std::to_string(DynamicSnow::Distance()) + " units"; },
        [](int dir) { DynamicSnow::AdjustDistance(dir); VideoMenu::QueueSettingsSave(); }, DynamicSnow::Enabled, "Snow"});
    items.push_back({"Track lifetime", true,
        [] { return std::to_string(int(DynamicSnow::Lifetime() + 0.5f)) + " s"; },
        [](int dir) { DynamicSnow::AdjustLifetime(dir); VideoMenu::QueueSettingsSave(); }, DynamicSnow::Enabled, "Snow"});
}

bool SettingsMenu::DoKey(SInt32 key)
{
    using settingsui::Key;
    if (settingsui::ModTextKey((UInt32)key)) return true;
    switch ((UInt32)key)
    {
    case 0x80000001: settingsui::Navigate(Key::Left); break;
    case 0x80000002: settingsui::Navigate(Key::Right); break;
    case 0x80000003: settingsui::Navigate(Key::Up); break;
    case 0x80000004: settingsui::Navigate(Key::Down); break;
    case 0x80000008: settingsui::Navigate(Key::Confirm); break;
    case 9: settingsui::Navigate(Key::SwitchTab); break;
    default: break;
    }
    return true;
}

bool SettingsMenu::DoGamepad(Interface::enumGamepadButtons button, float)
{
    if (InterfaceManager::Instance(false, true)->GetEnterStackTop() != CLASS) return false;
    using settingsui::Key;
    switch (button)
    {
    case Interface::eButtonDPadUp: settingsui::Navigate(Key::Up); break;
    case Interface::eButtonDPadDown: settingsui::Navigate(Key::Down); break;
    case Interface::eButtonDPadLeft: settingsui::Navigate(Key::Left); break;
    case Interface::eButtonDPadRight: settingsui::Navigate(Key::Right); break;
    case Interface::eButtonA: settingsui::Navigate(Key::Confirm); break;
    case Interface::eButtonB: if (!settingsui::HandleBack()) Close(); break;
    case Interface::eButtonLB: settingsui::Navigate(Key::PreviousTab); break;
    case Interface::eButtonRB: settingsui::Navigate(Key::SwitchTab); break;
    default: break;
    }
    return true;
}
#endif

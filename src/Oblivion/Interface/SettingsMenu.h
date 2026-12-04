#pragma once

#if defined(TES4_PTR64) && !defined(XENON)
#include "Oblivion/Interface/Menu.h"
#include "Port/SettingsUI/SettingsView.h"

class InterfaceManager;

class SettingsMenu : public Menu
{
public:
    enum { CLASS = 1031 }; // Free PC menu slot between ClassMenu and SkillsMenu.
    ~SettingsMenu() override;
    static bool HandleShortcuts(InterfaceManager& ui);
    SInt32 GetClass() override { return CLASS; }
    bool DoKey(SInt32 key) override;
    bool DoGamepad(Interface::enumGamepadButtons button, float) override;

private:
    enum Tab { Video, Audio };
    enum class VideoApply { None, Display, Selection };
    static void Open(InterfaceManager& ui);
    void Close();
    void SetTab(Tab next);
    void ReleaseSource();
    void AddVideoItems();
    void AddAudioItems();
    void QueueVideoApply(VideoApply change);
    void FlushVideoChanges();
    void AddSlider(const std::string& label, Tile* bar, bool percent, std::function<void()> apply);
    Tab tab = Video;
    Tile* source = nullptr;
    bool ownsSource = false;
    VideoApply pendingVideoApply = VideoApply::None;
    UInt32 lastVideoEditMs = 0;
    std::vector<settingsui::Item> items;
};
#endif

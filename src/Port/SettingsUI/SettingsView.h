#pragma once
#include <functional>
#include <string>
#include <vector>
#include <cstdint>

struct VibPanel;
struct VibMapLayer;
struct VibMapIcon;
namespace NativeMods { struct MenuPackage; }

namespace settingsui {
struct Item {
    std::string label;
    bool stepper;
    std::function<std::string()> read;
    std::function<void(int)> change;
    std::function<bool()> enabled;
    std::string section;
};
enum class Action { None, Video, Audio, Controls, Mods, Close };
enum class Key { Up, Down, Left, Right, Confirm, SwitchTab, PreviousTab };

void ClearPanels();
void SubmitPanel(const char* owner, const VibPanel& panel);
// Normalized viewport and affine transform, sampled again after menu input.
struct MapView
{
    uint32_t id;
    float left, top, right, bottom;
    float originX, originY, scaleX, scaleY;
    float pulseX = 0, pulseY = 0, pulsePhase = -1;
    const VibMapIcon* icons = nullptr; // borrowed for the current map draw
    unsigned iconCount = 0;
};
bool SubmitMapLayer(const VibMapLayer& layer, bool (*view)(MapView&));
bool HasMapLayer();
bool MapPadChords();
bool WaitingForKey();
bool ModTextKey(unsigned key);
void BindKey(unsigned chord);
bool Open();
void Close();
bool IsOpen();
bool IsVisible();
void SetForeground(bool visible);
void RefreshValues();
void Populate(Action tab, const std::vector<Item>& items);
using LogReader = std::vector<std::string> (*)(const std::string&);
struct ModBrowserServices {
    LogReader logs;
    bool (*refresh)(NativeMods::MenuPackage&);
    bool (*setLive)(const std::string&, const std::string&, int);
    bool (*press)(const std::string&, const std::string&);
    bool (*setEnabled)(const std::string&, bool) = nullptr;
    void (*openUrl)(const std::string&) = nullptr;
    std::string (*clipboard)() = nullptr;
};
void PopulateMods(std::vector<NativeMods::MenuPackage>& packages, ModBrowserServices services, bool& preferModAssets);
namespace modbrowser {
void ReplacePackages(std::vector<NativeMods::MenuPackage>& edits, std::vector<NativeMods::MenuPackage> fresh);
}
bool HandleBack();
void Navigate(Key key);
void Pointer(float x, float y, bool down, float wheel, bool visible);
Action TakeAction();
void SetScale(float scale);
void Resize(int width, int height);
void Render();

// RmlUi owns layout, events, scrolling, text, and geometry. The port only submits premultiplied triangles.
struct Vertex { float x, y, z, rhw; uint32_t color; float u, v; };
using Texture = uintptr_t;
Texture Upload(const unsigned char* rgba, int width, int height);
void Release(Texture texture);
void Draw(const Vertex* vertices, int count, const int* indices, int indexCount, Texture texture);
void Clip(int x, int y, int width, int height);
}

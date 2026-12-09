#pragma once
#include "SettingsView.h"
#include <RmlUi/Core.h>
#include <filesystem>

namespace settingsui { namespace modbrowser {
void Open(Rml::Element* list, Rml::Element* detail, std::vector<NativeMods::MenuPackage>& packages, ModBrowserServices services, bool& preferModAssets);
bool WaitingForKey();
bool TextKey(unsigned key);
void BindKey(unsigned chord);
void Close();
void Hover(Rml::Element* target);
void Click(Rml::Element* target);
void RangeChanged(Rml::Element* range, int value);
void Navigate(Key key);
bool Back();
bool HasPackage(const std::string& id);
void Update(int changingSlider = -1);
Texture LoadPng(const std::filesystem::path& path, Rml::Vector2i& size, unsigned maxDimension);
Texture LoadIcon(const Rml::String& source, Rml::Vector2i& size);
} }

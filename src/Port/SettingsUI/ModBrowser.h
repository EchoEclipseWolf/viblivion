#pragma once
#include "SettingsView.h"
#include <RmlUi/Core.h>

namespace settingsui { namespace modbrowser {
void Open(Rml::Element* list, Rml::Element* detail, std::vector<NativeMods::MenuPackage>& packages, LogReader logs, bool& preferModAssets);
bool WaitingForKey();
void BindKey(unsigned chord);
void Close();
void Hover(Rml::Element* target);
void Click(Rml::Element* target);
void Navigate(Key key);
bool Back();
void Update();
Texture LoadIcon(const Rml::String& source, Rml::Vector2i& size);
} }

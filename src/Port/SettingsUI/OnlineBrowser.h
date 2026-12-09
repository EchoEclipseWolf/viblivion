#pragma once
#include "ModBrowser.h"
namespace settingsui::online {
#ifdef __SWITCH__
constexpr bool Available = false;
#else
constexpr bool Available = true;
#endif
void Open(Rml::ElementDocument *doc, ModBrowserServices services);
void Close();
bool Active();
bool Back();
bool Text(unsigned key);
void Click(const std::string &action);
void Navigate(Key key);
void Update();
Texture Image(const Rml::String &name, Rml::Vector2i &size);
} // namespace settingsui::online

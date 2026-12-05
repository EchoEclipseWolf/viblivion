#pragma once
#include "../../sdk/native/include/viblivion_overlay.h"
#include <string>

namespace NativeMods
{
inline std::string chordLabel(unsigned chord)
{
    static const char* keys[] = {"",  "",  "1", "2",   "3",     "4", "5", "6",         "7", "8",    "9", "0",
                                 "-", "=", "",  "Tab", "Q",     "W", "E", "R",         "T", "Y",    "U", "I",
                                 "O", "P", "[", "]",   "Enter", "",  "A", "S",         "D", "F",    "G", "H",
                                 "J", "K", "L", ";",   "'",     "",  "",  "Backslash", "Z", "X",    "C", "V",
                                 "B", "N", "M", ",",   ".",     "/", "",  "",          "",  "Space"};
    if (chord == 0) return "Unbound";
    if (chord > 2047) return {};
    const unsigned key = chord & 255;
    std::string name;
    if (key < sizeof(keys) / sizeof(*keys)) name = keys[key];
    if (key >= 0x3b && key <= 0x44) name = "F" + std::to_string(key - 0x3a);
    if (key == 0x58) name = "F12";
    if (name.empty()) return {};
    std::string mods;
    if (chord & VIB_CTRL) mods += "Ctrl+";
    if (chord & VIB_ALT) mods += "Alt+";
    if (chord & VIB_SHIFT) mods += "Shift+";
    return mods + name;
}
template <class Controls> unsigned modifierMask(Controls* controls)
{
    auto down = [controls](unsigned key) { return controls->GetKeyboardButton(key, 0) != 0; };
    return ((down(0x2a) || down(0x36)) ? VIB_SHIFT : 0) | ((down(0x1d) || down(0x9d)) ? VIB_CTRL : 0) |
           ((down(0x38) || down(0xb8)) ? VIB_ALT : 0);
}
} // namespace NativeMods

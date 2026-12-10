#pragma once

#include <cstdint>

namespace NativeMods { struct EspEdits; }
class TESSkill;

namespace PortableSkills {
uint32_t Bind(TESSkill* skill, const NativeMods::EspEdits& edits);
void Invalidate();
void Forget(TESSkill* skill);
TESSkill* Find(uint32_t code);
uint32_t Code(TESSkill* skill);
const char* Name(TESSkill* skill);
float Level(TESSkill* skill);
float Progression(TESSkill* skill);
bool Advance(TESSkill* skill);
}

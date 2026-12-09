#pragma once

#include <cstdint>

class TESObjectMISC;
class TESSkill;

namespace PortableSkills {
// The X-Skills SKIL record names its actor-value token by file-local form ID.
// v16b assigns the skill a slot in 0x60..0xfe for byte-sized game fields.
constexpr uint32_t firstCode = 0x60, lastCode = 0xfe;
uint32_t Bind(TESSkill* skill, uint32_t tokenId);
void Forget(TESSkill* skill);
TESSkill* Find(uint32_t code);
uint32_t Code(TESSkill* skill);
TESObjectMISC* Token(TESSkill* skill);
float Level(TESSkill* skill);
float Progression(TESSkill* skill);
bool Advance(TESSkill* skill);
}

#pragma once

#ifdef VIBLIVION
class NiGeometry;
class NiGeometryBufferData;
class TESLandTexture;
class PlayerCharacter;
class NiPoint3;

namespace rhi
{
class Device;
}

namespace DynamicSnow
{
constexpr int LandVertexCount = 17 * 17;

bool Enabled();
float Depth();
float Lifetime();
int Distance();
void Toggle();
void AdjustDepth(int direction);
void AdjustLifetime(int direction);
void AdjustDistance(int direction);

void Attach(NiGeometry* geometry, TESLandTexture* base, TESLandTexture* const* layers, float* const* weights);
void Update(PlayerCharacter* player, float seconds);
void Reset();
void Impact(const NiPoint3& position, float area, bool fire);
bool Draw(rhi::Device* device, NiGeometry* geometry, NiGeometryBufferData* buffer);
}  // namespace DynamicSnow
#endif

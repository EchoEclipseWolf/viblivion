#pragma once
#include "RHI/Blizzard.h"
#include "RHI/RHI.h"

namespace NativeMods
{
// Called before the render thread releases the main thread during scene culling.
const rhi::BlizzardFrame* CurrentBlizzard();
}  // namespace NativeMods

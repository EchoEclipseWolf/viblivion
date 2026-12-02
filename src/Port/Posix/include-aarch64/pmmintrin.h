// x86 intrinsics header on aarch64: SSE through SSE4.2 on NEON (sse2neon), with x86 results for min/max with NaN,
// reciprocal square roots and division (closer to what Havok's SSE paths were tuned on).
#ifndef SSE2NEON_PRECISE_MINMAX
#define SSE2NEON_PRECISE_MINMAX 1
#define SSE2NEON_PRECISE_SQRT 1
#define SSE2NEON_PRECISE_DIV 1
#endif
#include "ThirdParty/sse2neon/sse2neon.h"

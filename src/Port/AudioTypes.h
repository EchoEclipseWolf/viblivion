// DirectSound and DirectShow names the audio headers store, so shared headers need neither dsound.h nor strmif.h.
#ifndef PORT_AUDIOTYPES_H
#define PORT_AUDIOTYPES_H

#include "Types.h"

struct IDirectSound8;
struct IDirectSoundBuffer;
struct IDirectSound3DBuffer;
struct IDirectSound3DListener;
struct IGraphBuilder;
struct IBasicAudio;

namespace port
{
    struct DSCaps   // DSCAPS
    {
        UInt32 dwSize, dwFlags, dwMinSecondarySampleRate, dwMaxSecondarySampleRate, dwPrimaryBuffers;
        UInt32 dwMaxHwMixingAllBuffers, dwMaxHwMixingStaticBuffers, dwMaxHwMixingStreamingBuffers;
        UInt32 dwFreeHwMixingAllBuffers, dwFreeHwMixingStaticBuffers, dwFreeHwMixingStreamingBuffers;
        UInt32 dwMaxHw3DAllBuffers, dwMaxHw3DStaticBuffers, dwMaxHw3DStreamingBuffers;
        UInt32 dwFreeHw3DAllBuffers, dwFreeHw3DStaticBuffers, dwFreeHw3DStreamingBuffers;
        UInt32 dwTotalHwMemBytes, dwFreeHwMemBytes, dwMaxContigFreeHwMemBytes;
        UInt32 dwUnlockTransferRateHwBuffers, dwPlayCpuOverheadSwBuffers, dwReserved1, dwReserved2;
    };
    static_assert(sizeof(DSCaps) == 96, "DSCAPS layout");
}

#endif

// x64 port: binkw32.dll is 32-bit only. These stand in for its __imp_Bink* imports; BinkOpen fails, so
// MoviePlayer skips every movie as missing.
#ifdef _WIN64

extern "C"
{
    static void* __cdecl StubBinkOpen(const char*, unsigned int) { return 0; }
    static int __cdecl StubBinkZero() { return 0; }
    static void __cdecl StubBinkVoid() {}

    // x64 C names carry no leading underscore.
    void* __imp_BinkOpen = (void*)&StubBinkOpen;
    void* __imp_BinkClose = (void*)&StubBinkVoid;
    void* __imp_BinkCopyToBufferRect = (void*)&StubBinkZero;
    void* __imp_BinkDoFrame = (void*)&StubBinkZero;
    void* __imp_BinkNextFrame = (void*)&StubBinkVoid;
    void* __imp_BinkOpenDirectSound = (void*)&StubBinkZero;   // returns a BINKSNDOPEN; null is fine
    void* __imp_BinkPause = (void*)&StubBinkZero;
    void* __imp_BinkSetSoundSystem = (void*)&StubBinkZero;
    void* __imp_BinkWait = (void*)&StubBinkZero;
}

#endif

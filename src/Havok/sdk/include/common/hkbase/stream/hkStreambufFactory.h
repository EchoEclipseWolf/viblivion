// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/hkStreamBufFactory.h).
#ifndef HK_SDK_HKBASE_STREAM_HKSTREAMBUFFACTORY_H
#define HK_SDK_HKBASE_STREAM_HKSTREAMBUFFACTORY_H
#include <hkbase/hkBase.h>
#include <hkbase/singleton/hkSingleton.h>
#include <hkmath/hkMath.h>
class hkStreamReader;
class hkStreamWriter;

// Type location src: TDU PDB.
class hkStreambufFactory : public hkSingleton<hkStreambufFactory>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    // Type location src: inferred.
    enum StdStream { STDOUT = 1, STDERR = 2 };
    hkStreambufFactory(hkStreambufFactory*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreambufFactory() {}
    virtual hkStreamWriter* openConsole(hkStreambufFactory::StdStream) = 0;
    virtual hkStreamReader* openReader(const char*) = 0;
    virtual hkStreamWriter* openWriter(const char*) = 0;
    /* implicit destructor in 3.1 (scalar deleting dtor stores only hkBaseObject's vtable) */
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x00533D60 XB1.2.1 ? PC1.2 0x00533C20 PC1.1 0x00528A90 PC1.0 0x00528FB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00534400 XB1.2.1 0x82288AC8 PC1.2 0x0079DF50 PC1.1 0x00528EA0 PC1.0 0x005293F0 XB1.0 ?.

#endif

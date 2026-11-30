// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/hkDefaultStreambufFactory.h).
#ifndef HK_SDK_HKBASE_STREAM_HKDEFAULTSTREAMBUFFACTORY_H
#define HK_SDK_HKBASE_STREAM_HKDEFAULTSTREAMBUFFACTORY_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreambufFactory.h>
#include <hkmath/hkMath.h>
class hkReferencedObject;
class hkStreamReader;
class hkStreamWriter;

// Type location src: TDU PDB.
class hkDefaultStreambufFactory : public hkStreambufFactory
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    static hkReferencedObject* create();
    hkDefaultStreambufFactory(hkDefaultStreambufFactory*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkDefaultStreambufFactory() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB060 XB1.2.1 0x827CB360 PC1.2 0x007133F0 PC1.1 0x0078C6C0 PC1.0 0x0078C920 XB1.0 ?.
    virtual hkStreamWriter* openConsole(hkStreambufFactory::StdStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB090 XB1.2.1 ? PC1.2 0x00713450 PC1.1 0x0078C6F0 PC1.0 0x0078C950 XB1.0 ?.
    virtual hkStreamReader* openReader(const char*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB240 XB1.2.1 0x827CB900 PC1.2 0x00713600 PC1.1 0x0078C8A0 PC1.0 0x0078CB00 XB1.0 ?.
    virtual hkStreamWriter* openWriter(const char*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkDefaultStreambufFactory();
};

#endif

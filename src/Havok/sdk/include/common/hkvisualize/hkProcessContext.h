// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkProcessContext.h).
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKPROCESSCONTEXT_H
#define HK_SDK_COMMON_HKVISUALIZE_HKPROCESSCONTEXT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkVisualDebugger;

// Type location src: FNV PDB.
// CLASS hkProcessContext. Name src: TDU PDB
class hkProcessContext
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkProcessContext() : m_owner(HK_NULL) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB180 XB1.2.1 0x827DFCD0 PC1.2 0x00723440 PC1.1 0x0079BE00 PC1.0 0x0079C070 XB1.0 ?.
    virtual ~hkProcessContext();
    virtual const char* getType() = 0;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CB170 XB1.2.1 ? PC1.2 0x00723430 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    virtual void setOwner(hkVisualDebugger* vdb);
    hkVisualDebugger* m_owner;  // +0x4. Name src: OR PDB
    hkInplaceArray<char*,4> m_monitorStreamBegins;  // +0x8. Name src: OR PDB
    hkInplaceArray<char*,4> m_monitorStreamEnds;  // +0x24. Name src: OR PDB
};


#endif

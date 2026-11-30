// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkprocess.h).
#ifndef HK_VISUALIZE_PROCESS_H
#define HK_VISUALIZE_PROCESS_H
#include <hkbase/hkBase.h>
class hkDebugDisplayHandler;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;

// Type location src: FNV PDB.
class hkProcess
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkProcess(hkBool selectable) : m_selectable(selectable) {}  // Name src: OR PDB.
    virtual ~hkProcess() {}
    virtual int getProcessTag() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands) { commands = HK_NULL; numCommands = 0; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void consumeCommand(hkUint8 command) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void init() {}
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void step(float frameTimeInMs) {}
    hkBool m_selectable;  // +0x4. Name src: OR PDB
    hkDisplaySerializeIStream* m_inStream;       // +0x8. Name src: OR PDB
    hkDisplaySerializeOStream* m_outStream;      // +0xC. Name src: OR PDB
    hkDebugDisplayHandler* m_displayHandler;  // +0x10. Name src: OR PDB
    hkProcessHandler* m_processHandler; // +0x14. Name src: OR PDB
};

#endif

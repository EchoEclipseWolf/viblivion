// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkVisualDebugger.h).
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKVISUALDEBUGGER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKVISUALDEBUGGER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/stopwatch/hkStopwatch.h>
class hkClass;
class hkProcessContext;
class hkSocket;
class hkStreamReader;
class hkStreamWriter;
class hkString;
class hkVtableClassRegistry;

class hkServerProcessHandler;
// hkVisualDebuggerClient, hkVisualDebuggerTrackedObject: formerly inferred headers.
// Type location src: inferred.
struct hkVisualDebuggerClient
{
    hkSocket* m_socket;  // +0x0. Name src: OR PDB
    hkServerProcessHandler* m_processHandler;  // +0x4. Name src: OR PDB
};


// Type location src: inferred.
struct hkVisualDebuggerTrackedObject
{
    void* m_ptr;  // +0x0. Name src: OR PDB
    const hkClass* m_class;  // +0x4. Name src: OR PDB
};


// Type location src: FNV PDB.
// CLASS hkVisualDebugger. Name src: TDU PDB
class hkVisualDebugger : public hkReferencedObject
{
	friend class hkInspectProcess;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA540 XB1.2.1 0x827DEAA8 PC1.2 0x00722820 PC1.1 0x0079B1B0 PC1.0 0x0079B420 XB1.0 ?.
    hkVisualDebugger(const hkArray<hkProcessContext*>& contexts, hkVtableClassRegistry* reg);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008C9E20 XB1.2.1 0x827DE018 PC1.2 0x00722100 PC1.1 0x0079AA90 PC1.0 0x0079AD00 XB1.0 ?.
    void serve(int listenPort);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CA2A0 XB1.2.1 0x827DE6D0 PC1.2 0x00722580 PC1.1 0x0079AF10 PC1.0 0x0079B180 XB1.0 ?.
    void shutdown();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA3C0 XB1.2.1 0x827DE870 PC1.2 0x007226A0 PC1.1 0x0079B030 PC1.0 0x0079B2A0 XB1.0 ?.
    void addDefaultProcess(const char* viewerName);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA450 XB1.2.1 0x827DE948 PC1.2 0x00722730 PC1.1 0x0079B0C0 PC1.0 0x0079B330 XB1.0 ?.
    void addTrackedObject(void*, const hkClass&, const char*);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA1D0 XB1.2.1 0x827DE570 PC1.2 0x007224B0 PC1.1 0x0079AE40 PC1.0 0x0079B0B0 XB1.0 ?.
    void removeTrackedObject(void*);
    virtual void step(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAA60 XB1.2.1 0x827DF108 PC1.2 0x00722D40 PC1.1 0x0079B6D0 PC1.0 0x0079B940 XB1.0 ?.
    virtual void pollForNewClients();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CA770 XB1.2.1 0x827DED50 PC1.2 0x00722A50 PC1.1 0x0079B3E0 PC1.0 0x0079B650 XB1.0 ?.
    virtual ~hkVisualDebugger();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkProcessContext*>& getContexts() { return m_contexts; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkVisualDebuggerTrackedObject>& getTrackedObjects() { return m_trackedObjects; }
    // unsupported signature (base(1,0) (base(1,0)*,const hkClass*,hkBool,base(1,0)*) cc=0): addTrackedObjectCallback base(1,0) (base(1,0) (base(1,0)*,const hkClass*,hkBool,base(1,0)*) cc=0*,base(1,0)*) cc=0
    // unsupported signature (base(1,0) (base(1,0)*,const hkClass*,hkBool,base(1,0)*) cc=0): removeTrackedObjectCallback base(1,0) (base(1,0) (base(1,0)*,const hkClass*,hkBool,base(1,0)*) cc=0*) cc=0
    typedef void (HK_CALL* TrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, void* userHandle);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA4D0 XB1.2.1 0x827DEA08 PC1.2 0x007227B0 PC1.1 0x0079B140 PC1.0 0x0079B3B0 XB1.0 ?.
    void addTrackedObjectCallback(TrackedObjectCallback callback, void* userHandle);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA250 XB1.2.1 ? PC1.2 0x00722530 PC1.1 0x0079AEC0 PC1.0 0x0079B130 XB1.0 ?.
    void removeTrackedObjectCallback(TrackedObjectCallback callback);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVtableClassRegistry* getClassReg() { return m_classReg; }
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008C9F30 XB1.2.1 0x827DE178 PC1.2 0x00722210 PC1.1 0x0079ABA0 PC1.0 0x0079AE10 XB1.0 ?.
    void deleteClient(int);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CA940 XB1.2.1 0x827DEFC0 PC1.2 0x00722C20 PC1.1 0x0079B5B0 PC1.0 0x0079B820 XB1.0 ?.
    void createClient(hkSocket*, hkStreamReader*, hkStreamWriter*);
    hkSocket* m_server;  // +0x8. Name src: OR PDB
    hkArray<hkVisualDebuggerClient> m_clients;  // +0xC. Name src: OR PDB
    hkArray<hkProcessContext*> m_contexts;  // +0x18. Name src: OR PDB
    hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;  // +0x24. Name src: OR PDB
    hkArray<void (HK_CALL*)(void*,hkClass const*,hkBool,void *)> m_trackCallbacks;  // +0x30
    hkArray<void*> m_trackCallbackHandles;  // +0x3C. Name src: OR PDB
    hkVtableClassRegistry* m_classReg;  // +0x48. Name src: OR PDB
    hkArray<hkString*> m_defaultProcesses;  // +0x4C. Name src: OR PDB
    hkBool m_amTimingFrame;  // +0x58. Name src: OR PDB
    hkStopwatch m_frameTimer;  // +0x60. Name src: OR PDB
};


#endif

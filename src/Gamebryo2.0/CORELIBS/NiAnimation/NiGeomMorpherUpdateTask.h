// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherUpdateTask.h).
#ifndef GAMEBRYO_NIGEOMMORPHERUPDATETASK_H
#define GAMEBRYO_NIGEOMMORPHERUPDATETASK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

class NiGeomMorpherController;
class NiGeometry;

// Type location src: OR PDB.
// CLASS NiGeomMorpherUpdateTask. Name src: EXE
class NiGeomMorpherUpdateTask : public NiTask
{
    template <class T, class TAlloc> friend class NiTPoolContainer;
    template <class T, class TAlloc> friend class NiTPool;
    friend void __cdecl ReleaseGeomMorpherUpdateTask(NiGeomMorpherUpdateTask* task);
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EBB10 XB1.2.1 ? PC1.2 0x00986400 PC1.1 0x007B3DB0 PC1.0 0x007B3ED0 XB1.0 ?.
    NiGeomMorpherUpdateTask();
public:
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x006EBF20 XB1.2.1 ? PC1.2 0x00986770 PC1.1 0x007B4170 PC1.0 0x007B4290 XB1.0 ?.
    static NiGeomMorpherUpdateTask* GetFreeObject();
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006EBC20 XB1.2.1 ? PC1.2 0x00986510 PC1.1 0x007B3EB0 PC1.0 0x007B3FD0 XB1.0 ?.
    void SetController(NiGeomMorpherController* pkController, NiGeometry* pkTarget);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EBB30 XB1.2.1 ? PC1.2 0x00986420 PC1.1 0x007B3DD0 PC1.0 0x007B3EF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+!NiParallelUpdateTaskManager::bEnd&&).
    // FUNCTION PC1.2.1 0x006EBBF0 XB1.2.1 ? PC1.2 0x009864E0 PC1.1 0x007B3E80 PC1.0 0x007B3FA0 XB1.0 ?.
    virtual void DoTask();
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (ReleaseObject -> ReleaseGeomMorpherUpdateTask).
    // FUNCTION PC1.2.1 0x006EC010 XB1.2.1 ? PC1.2 0x00986860 PC1.1 0x007B4260 PC1.0 0x007B4380 XB1.0 ?.
    virtual bool Clear();

protected:
    static NiTObjectPool<NiGeomMorpherUpdateTask> ms_kPool;
    static NiCriticalSection ms_kPoolCriticalSection;

    NiPointer<NiGeomMorpherController> m_spMorphController; // 0C. Name src: Gamebryo 2.3.0.1
    NiPointer<NiGeometry> m_spTarget;                       // 10. Name src: Gamebryo 2.3.0.1
};

#endif

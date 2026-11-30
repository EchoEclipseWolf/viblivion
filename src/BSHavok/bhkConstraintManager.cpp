// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConstraintManager.cpp).
#include "BSHavok/bhkAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConstraintManager.h"
#include "BSHavok/bhkGenericConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkPointToPathConstraint.h"
#include "BSHavok/bhkPoweredHingeConstraint.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/hkConstraintOwner.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include <new.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <xmmintrin.h>

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008E7FD0 XB1.2.1 0x8280A1D0 PC1.2 0x007401C0 PC1.1 0x007B5790 PC1.0 0x007B56E0 XB1.0 ?.
hkConstraintData* bhkConstraintManager::Clone(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkConstraintData* pdata = 0;
    hkConstraintCinfo* pi = GetInfo(apData->getType());
    if (pi)
    {
        pi->SetData(apData);
        pi->CloneData(0, arCloneData);
        pdata = (hkConstraintData*)pi->pData;
        pdata->addReference();
        pi->~hkConstraintCinfo();
        operator delete(pi);
    }
    return pdata;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008E8040 XB1.2.1 0x8280A280 PC1.2 0x00740230 PC1.1 0x007B5800 PC1.0 0x007B5750 XB1.0 ?.
hkConstraintData* bhkConstraintManager::LoadBinary(NiStream& arStream)
{
    hkConstraintData* pdata = 0;
    UInt32 itype;
    NiStreamLoadBinary(arStream.Istr(), itype);
    hkConstraintCinfo* pi = GetInfo(itype);
    if (pi)
    {
        pi->LoadBinary(arStream);
        pdata = (hkConstraintData*)pi->pData;
        pdata->addReference();
        pi->~hkConstraintCinfo();
        operator delete(pi);
    }
    return pdata;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008E80C0 XB1.2.1 0x8280A338 PC1.2 0x007402B0 PC1.1 0x007B5880 PC1.0 0x007B57D0 XB1.0 ?.
void bhkConstraintManager::SaveBinary(NiStream& arStream, hkConstraintData* apData)
{
    UInt32 itype = apData->getType();
    hkConstraintCinfo* pi = GetInfo(itype);
    pi->SetData(apData);
    NiStreamSaveBinary(arStream.Ostr(), itype);
    pi->SaveBinary(arStream);
    pi->~hkConstraintCinfo();
    operator delete(pi);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E7E60 XB1.2.1 0x82809E28 PC1.2 0x00740050 PC1.1 0x007B5620 PC1.0 0x007B5570 XB1.0 ?.
hkConstraintCinfo* bhkConstraintManager::GetInfo(UInt32 aiType)
{
    switch (aiType)
    {
    case 0:
        return new hkBallAndSocketConstraintCinfo;
    case 1:
        return new hkHingeConstraintCinfo;
    case 2:
        return new hkLimitedHingeConstraintCinfo;
    case 3:
        return new hkPointToPathConstraintCinfo;
    case 4:
        return new hkPoweredHingeConstraintCinfo;
    case 6:
        return new hkPrismaticConstraintCinfo;
    case 7:
        return new hkRagdollConstraintCinfo;
    case 8:
        return new hkStiffSpringConstraintCinfo;
    case 9:
        return new hkWheelConstraintCinfo;
    case 10:
        return new hkGenericConstraintCinfo;
    case 12:
        return new hkBreakableConstraintCinfo;
    case 13:
        return new hkMalleableConstraintCinfo;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E7D80 XB1.2.1 ? PC1.2 0x0073FF70 PC1.1 0x007B5540 PC1.0 0x007B5490 XB1.0 ?.
const char* bhkConstraintManager::GetTypeName(UInt32 aiType)
{
    switch (aiType)
    {
    case 0:
        return "hkBallAndSocketConstraint";
    case 1:
        return "hkHingeConstraint";
    case 2:
        return "hkLimitedHingeConstraint";
    case 3:
        return "hkPointToPathConstraint";
    case 4:
        return "hkPoweredHingeConstraint";
    case 6:
        return "hkPrismaticConstraint";
    case 7:
        return "hkRagdollConstraint";
    case 8:
        return "hkStiffSpringConstraintC";
    case 9:
        return "hkWheelConstraint";
    case 10:
        return "hkGenericConstraint";
    case 12:
        return "hkBreakableConstraint";
    case 13:
        return "hkMalleableConstraint";
    }
    return "Unknown";
}


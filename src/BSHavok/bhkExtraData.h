// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkExtraData.h).
#ifndef BSHAVOK_BHKEXTRADATA_H
#define BSHAVOK_BHKEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkExtraData. Name src: EXE
class bhkExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BCE60 XB1.2.1 ? PC1.2 0x00715220 PC1.1 0x0078E3C0 PC1.0 0x0078E6A0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x008BCDE0 XB1.2.1 0x827CE398 PC1.2 0x007151A0 PC1.1 0x0078E350 PC1.0 0x0078E630 XB1.0 ?.
    bhkExtraData();
    // Creates an extra data object without a name.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BCF80 XB1.2.1 0x827CE460 PC1.2 0x00715340 PC1.1 0x0078E4D0 PC1.0 0x0078E7B0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD010 XB1.2.1 0x827CE2F0 PC1.2 0x007153D0 PC1.1 0x0078E560 PC1.0 0x0078E840 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetControllers(NiTimeController* apController);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC990 XB1.2.1 0x827CE0C8 PC1.2 0x00714D40 PC1.1 0x0078DFD0 PC1.0 0x0078E220 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC9B0 XB1.2.1 0x827CE160 PC1.2 0x00714D70 PC1.1 0x0078E000 PC1.0 0x0078E240 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD190 XB1.2.1 0x827CE5F0 PC1.2 0x00715550 PC1.1 0x0078E6C0 PC1.0 0x0078E9A0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD1D0 XB1.2.1 0x827CE650 PC1.2 0x00715590 PC1.1 0x0078E700 PC1.0 0x0078E9E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BCF10 XB1.2.1 0x827CE1D0 PC1.2 0x007152D0 PC1.1 0x0078E460 PC1.0 0x0078E740 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC980 XB1.2.1 0x827CE0C0 PC1.2 0x00714D30 PC1.1 0x0078DFC0 PC1.0 0x0078E210 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& cloning);
    // FUNCTION PC1.2.1 0x008BCE70 XB1.2.1 0x827CE270 PC1.2 0x00715230 PC1.1 0x0078E3D0 PC1.0 0x0078E6B0 XB1.0 ?.
    virtual ~bhkExtraData();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAllControllers() { pControllerA.RemoveAll(); }
    // Appends a controller to the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD090 XB1.2.1 0x827CE4B8 PC1.2 0x00715450 PC1.1 0x0078E5D0 PC1.0 0x0078E8B0 XB1.0 ?.
    void PrependController(NiTimeController* apController);
protected:
    // Copies the extra data and clones its controllers.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD130 XB1.2.1 0x827CE570 PC1.2 0x007154F0 PC1.1 0x0078E660 PC1.0 0x0078E940 XB1.0 ?.
    void CopyMembers(bhkExtraData* pDest, NiCloningProcess& arCloneData);

    NiTLargeArray<NiPointer<NiTimeController> > pControllerA; // 0x0C. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FAED0 XB1.2.1 ? PC1.2 0x00714D60 PC1.1 0x0078DFF0 PC1.0 F0x00743BD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkExtraData::SetControllers(NiTimeController* apController)
{}

#endif

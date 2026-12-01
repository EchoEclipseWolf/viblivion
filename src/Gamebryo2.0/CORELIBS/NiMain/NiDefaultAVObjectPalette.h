// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h).
#ifndef GAMEBRYO_NIDEFAULTAVOBJECTPALETTE_H
#define GAMEBRYO_NIDEFAULTAVOBJECTPALETTE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

class NiAVObject;

template <> NiTPointerMap<char const *, NiAVObject *>::~NiTPointerMap();
#ifndef __clang__   // never defined: MSVC still uses the primary body, clang would not
template <> NiTStringTemplateMap<NiTPointerMap<char const *, NiAVObject *>, NiAVObject * >::~NiTStringTemplateMap();
#endif

// Type location src: OR PDB.
// CLASS NiDefaultAVObjectPalette. Name src: EXE
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716A40 XB1.2.1 ? PC1.2 0x008E23C0 PC1.1 0x00729160 PC1.0 0x007293C0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5410 XB1.2.1 0x8260A6E8 PC1.2 0x008E2240 PC1.1 0x007042C0 PC1.0 0x00704520 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006C5360 XB1.2.1 0x8260A648 PC1.2 0x008E2170 PC1.1 0x00704220 PC1.0 0x00704480 XB1.0 ?.
    NiDefaultAVObjectPalette(NiAVObject* pkScene = 0);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00716690 XB1.2.1 0x8260A330 PC1.2 0x008E1CE0 PC1.1 0x00728DB0 PC1.0 0x00729010 XB1.0 ?.
    void ResetAndFillFromScenegraph();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007169C0 XB1.2.1 0x8267E0D0 PC1.2 0x008E2340 PC1.1 0x007290F0 PC1.0 0x00729350 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007166B0 XB1.2.1 0x8260A378 PC1.2 0x008E1D50 PC1.1 0x00728DE0 PC1.0 0x00729040 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716760 XB1.2.1 0x8260A098 PC1.2 0x008E1E00 PC1.1 0x00728E90 PC1.0 0x007290F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716530 XB1.2.1 0x82609FD0 PC1.2 0x008E1B80 PC1.1 0x00728C50 PC1.0 0x00728EB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00716830 XB1.2.1 0x8260A448 PC1.2 0x008E1FC0 PC1.1 0x00728F60 PC1.0 0x007291C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00716460 XB1.2.1 0x82609EA8 PC1.2 0x008E1AB0 PC1.1 0x00728B80 PC1.0 0x00728DE0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006C5430 XB1.2.1 0x8260A7F0 PC1.2 0x008E2250 PC1.1 0x007042E0 PC1.0 0x00704530 XB1.0 ?.
    virtual NiAVObject* GetAVObject(const char* pcName);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5460 XB1.2.1 0x8260A838 PC1.2 0x008E2280 PC1.1 0x00704310 PC1.0 0x00704560 XB1.0 ?.
    virtual void SetAVObject(const char* pcName, NiAVObject* pkObj);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5420 XB1.2.1 0x8260A6F8 PC1.2 F0x004D8990 PC1.1 0x007042D0 PC1.0 0x0066AC90 XB1.0 ?.
    virtual void SetScene(NiAVObject* pkScene);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004D9B40 XB1.2.1 ? PC1.2 F0x004D9B40 PC1.1 F0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
    virtual NiAVObject* GetScene();
    // FUNCTION PC1.2.1 0x006C5490 XB1.2.1 0x82603BA8 PC1.2 0x008E22B0 PC1.1 0x00704360 PC1.0 0x007045B0 XB1.0 ?.
    virtual ~NiDefaultAVObjectPalette();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiDefaultAVObjectPalette* dest,
        NiCloningProcess& cloning);

    NiTStringPointerMap<NiAVObject*> m_kHash; // 08. Name src: Gamebryo 1.2.2.6
    NiAVObject* m_pkScene;              // 1C. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.inl"

class NiAVObject;
class NiAVObjectPalette;
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x007165B0 XB1.2.1 0x8260A1C0 PC1.2 0x008E1C00 PC1.1 0x00728CD0 PC1.0 0x00728F30 XB1.0 ?.
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiAVObjectPalette* apPalette);

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Atmosphere.h).
#ifndef TESSHARED_ATMOSPHERE_H
#define TESSHARED_ATMOSPHERE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/Sky/SkyObject.h"
#include "Types.h"

class BSFogProperty;
class NiNode;
class NiTriShape;
// Type location src: OR PDB.
// CLASS Atmosphere. Name src: EXE
class Atmosphere : public SkyObject
{
public:
    // FUNCTION PC1.2.1 0x0053AE60 XB1.2.1 ? PC1.2 0x0053AED0 PC1.1 0x0052F8D0 PC1.0 0x0052FE70 XB1.0 ?.
    Atmosphere();
// FUNCTION PC1.2.1 0x0053AF60 XB1.2.1 0x8228F2F8 PC1.2 0x0053AFD0 PC1.1 0x0052F9C0 PC1.0 0x0052FF60 XB1.0 ?.
virtual ~Atmosphere();
    // Copies the sky colours into the fog globals and refreshes the camera frustum.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053B0E0 XB1.2.1 0x8228F6D8 PC1.2 0x0053B150 PC1.1 0x0052FB20 PC1.0 0x005300D0 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);
    // Builds the atmosphere quad (unless HDR is on), loads Atmosphere.nif and keeps the fog property.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053B3F0 XB1.2.1 0x8228F3D0 PC1.2 0x0053B460 PC1.1 0x0052FDF0 PC1.0 0x005303A0 XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot, class BSFogProperty* apFog);
    // First held object; shares its body with other getters of a field at 08.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    NiRefObject* GetAthmosphereGeo();
    // Second held object; shares its body with other getters of a field at 0C.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    BSFogProperty* GetFog();
    // Sky quad; shares its body with other getters of a field at 14.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0095F870 XB1.2.1 ? PC1.2 F0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 0x005300C0 XB1.0 ?.
    NiRefObject* GetSkyQuadGeo();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateFogDistance(bool abUpdate);

protected:
    NiPointer<NiTriShape> spAtmosphere;  // 08. Name src: OR PDB
    NiPointer<BSFogProperty> spFog;  // 0C. Name src: OR PDB
    NiPointer<NiNode> spSkyQuadNode;  // 10. Name src: OR PDB
    NiPointer<NiTriShape> spSkyQuad;  // 14. Name src: OR PDB
    bool bUpdateFogDistance;                                // 18 set when the clip distance is invalid. Name src: OR PDB
};

#endif

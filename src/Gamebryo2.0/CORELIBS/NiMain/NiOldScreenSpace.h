// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h).
#ifndef GAMEBRYO_NISCREENPOLYGON_H
#define GAMEBRYO_NISCREENPOLYGON_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiStream;

class NiPoint2;

class NiObject;

class NiColorA;

class NiProperty;
class NiPropertyState;

// Type location src: OR PDB.
// CLASS NiScreenPolygon. Name src: EXE
class NiScreenPolygon : public NiObject
{
public:
    enum { VERTEX_MASK = 1, COLOR_MASK = 2, TEXTURE_MASK = 4,
        EVERYTHING_MASK = 7 };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiScreenPolygon();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007390D0 XB1.2.1 0x82634AF0 PC1.2 0x008FC150 PC1.1 0x007DFE50 PC1.0 0x007DFD80 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00738DC0 XB1.2.1 0x82634860 PC1.2 0x008FBE40 PC1.1 0x007DFB50 PC1.0 0x007DFA80 XB1.0 ?.
    NiScreenPolygon(UInt16 usVertices, const NiPoint3* pkVertex,
        const NiPoint2* pkTexture, const NiColorA* pkColor);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00738F60 XB1.2.1 0x82634320 PC1.2 0x008FBFE0 PC1.1 0x007DFD00 PC1.0 0x007DFC30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00739C40 XB1.2.1 0x82634A50 PC1.2 0x008FCCC0 PC1.1 0x007E0B70 PC1.0 0x007E0AA0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00739CD0 XB1.2.1 0x82635570 PC1.2 0x008FCD50 PC1.1 0x007E0BF0 PC1.0 0x007E0B20 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00739160 XB1.2.1 0x82634B70 PC1.2 0x008FC1E0 PC1.1 0x007DFED0 PC1.0 0x007DFE00 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00739200 XB1.2.1 0x82634330 PC1.2 0x008FC280 PC1.1 0x007DFF60 PC1.0 0x007DFE90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00739EC0 XB1.2.1 0x82635830 PC1.2 0x008FCF40 PC1.1 0x007E0DB0 PC1.0 0x007E0CE0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00739240 XB1.2.1 0x82634C08 PC1.2 0x008FC2C0 PC1.1 0x007DFFA0 PC1.0 0x007DFED0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0073A780 XB1.2.1 0x82635A30 PC1.2 0x008FD7A0 PC1.1 0x007E15C0 PC1.0 0x007E14F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 0x00738F70 XB1.2.1 0x82634278 PC1.2 0x008FBFF0 PC1.1 0x007DFD10 PC1.0 0x007DFC40 XB1.0 ?.
    virtual ~NiScreenPolygon();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPropertyState* GetPropertyState() const { return m_spPropertyState; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AttachPropertyAt(UInt32 index, NiProperty* property);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DetachAllProperties();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetVertexCount() const { return m_usVertices; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetVertices() { return m_pkVertex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2* GetTextures() { return m_pkTexture; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA* GetColors() { return m_pkColor; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkAsChanged(UInt16 flags) { m_usDirtyFlags |= flags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearRevisionID() { m_usDirtyFlags = 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetRevisionID() const { return m_usDirtyFlags; }

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00739010 XB1.2.1 ? PC1.2 0x008FC090 PC1.1 0x007DFDA0 PC1.0 0x007DFCD0 XB1.0 ?.
    void CopyMembers(NiScreenPolygon* dest, NiCloningProcess& cloning);

public:
    NiPointer<NiPropertyState> m_spPropertyState; // 08. Name src: Gamebryo 1.2.2.6
    UInt16 m_usVertices;                          // 0C. Name src: Gamebryo 1.2.2.6
protected:
    UInt16 m_usDirtyFlags;                        // 0E. Name src: Gamebryo 1.2.2.6
public:
    NiPoint3* m_pkVertex;                         // 10. Name src: Gamebryo 1.2.2.6
    NiPoint2* m_pkTexture;                        // 14. Name src: Gamebryo 1.2.2.6
    NiColorA* m_pkColor;                          // 18. Name src: Gamebryo 1.2.2.6
};

// Type location src: OR PDB.
// CLASS NiScreenGeometryData. Name src: EXE
class NiScreenGeometryData : public NiTriShapeData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Type location src: OR PDB.
    // CLASS ScreenElement. Name src: Gamebryo 1.2.2.6
    class ScreenElement
    {
    public:
        // FUNCTION PC1.2.1 0x007387D0 XB1.2.1 ? PC1.2 0x008FB7B0 PC1.1 0x007DF4B0 PC1.0 0x007DF410 XB1.0 ?.
        ScreenElement();
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007387F0 XB1.2.1 ? PC1.2 0x008FB7D0 PC1.1 0x007DF4D0 PC1.0 0x007DF430 XB1.0 ?.
        virtual ~ScreenElement();
        void SetScreenElement(UInt32 vertexCount, NiPoint2* vertices,
            NiColorA* colors, NiPoint2* textures, UInt16 textureSets);
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt16 GetVertexCount() const { return m_usNumVerts; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt16 GetTextureSets() const { return m_usNumTexCoordSets; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiPoint2* GetVertices() const { return m_pkVerts; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiColorA* GetColors() const { return m_pkColors; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiPoint2* GetTextures() const { return m_pkTexCoords; }

        UInt16 m_usNumVerts;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usNumTexCoordSets;  // Name src: Gamebryo 1.2.2.6
        NiPoint2* m_pkVerts;  // Name src: Gamebryo 1.2.2.6
        NiColorA* m_pkColors;  // Name src: Gamebryo 1.2.2.6
        NiPoint2* m_pkTexCoords;  // Name src: Gamebryo 1.2.2.6
    };

    // FUNCTION PC1.2.1 0x00738A40 XB1.2.1 0x826340E0 PC1.2 0x008FBAC0 PC1.1 0x007DF7E0 PC1.0 0x007DF710 XB1.0 ?.
    NiScreenGeometryData();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00738AD0 XB1.2.1 0x82634160 PC1.2 0x008FBB50 PC1.1 0x007DF860 PC1.0 0x007DF790 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073AC20 XB1.2.1 0x82636330 PC1.2 0x008FDC40 PC1.1 0x007E1A50 PC1.0 0x007E1980 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00739A00 XB1.2.1 0x826351B8 PC1.2 0x008FCA80 PC1.1 0x007E0940 PC1.0 0x007E0870 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00738B50 XB1.2.1 0x82634660 PC1.2 0x008FBBD0 PC1.1 0x007DF8D0 PC1.0 0x007DF800 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073A660 XB1.2.1 0x82635410 PC1.2 0x008FD680 PC1.1 0x007E14A0 PC1.0 0x007E13D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0073AB30 XB1.2.1 0x826361F0 PC1.2 0x008FDB50 PC1.1 0x007E1960 PC1.0 0x007E1890 XB1.0 ?.
    virtual ~NiScreenGeometryData();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738AE0 XB1.2.1 0x82634170 PC1.2 0x008FBB60 PC1.1 0x007DF870 PC1.0 0x007DF7A0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ScreenElement* GetScreenElement(UInt32 uiIndex) const
    { return m_kScreenElements.GetAt(uiIndex); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool RemoveScreenElement(UInt32 uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAllScreenElements();
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiTPool -> NiTObjectPool).
    // FUNCTION PC1.2.1 0x00739980 XB1.2.1 0x826345F0 PC1.2 0x008FCA00 PC1.1 0x007E08D0 PC1.0 0x007E0800 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073A640 XB1.2.1 0x82635148 PC1.2 0x008FD660 PC1.1 0x007E1480 PC1.0 0x007E13B0 XB1.0 ?.
    static void _SDMShutdown();

    // GLOBAL PC1.2.1 0x00B40134 XB1.2.1 0x82A859D8 PC1.2 0x00BA4E44 PC1.1 0x00B6712C PC1.0 0x00B4D4A4 XB1.0 ?. Name src: OR PDB
    static NiTObjectPool<ScreenElement>* ms_pkScreenElementPool;

    bool m_bPixelAccurate;               // 58. Name src: Gamebryo 1.2.2.6
    bool m_bUnorderedElements;           // 59. Name src: Gamebryo 1.2.2.6
    UInt16 m_usActiveVerts;              // 5A. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiScreenElementFlags;        // 5C. Name src: inferred
    NiTArray<ScreenElement*> m_kScreenElements; // 60. Name src: Gamebryo 1.2.2.6
};

// Type location src: OR PDB.
// CLASS NiScreenSpaceCamera. Name src: EXE
class NiScreenSpaceCamera : public NiCamera
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073A030 XB1.2.1 0x82635C78 PC1.2 0x008FD0B0 PC1.1 0x007E0F20 PC1.0 0x007E0E50 XB1.0 ?.
    NiScreenSpaceCamera();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073A4A0 XB1.2.1 0x82636130 PC1.2 0x008FD520 PC1.1 0x007E1350 PC1.0 0x007E1280 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073A0C0 XB1.2.1 ? PC1.2 0x008FD140 PC1.1 0x007E0FA0 PC1.0 0x007E0ED0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073A980 XB1.2.1 0x826367E0 PC1.2 0x008FD9A0 PC1.1 0x007E17C0 PC1.0 0x007E16F0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007388A0 XB1.2.1 0x82634048 PC1.2 0x008FB8C0 PC1.1 0x007DF5F0 PC1.0 0x007DF520 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073AA00 XB1.2.1 0x82636830 PC1.2 0x008FDA20 PC1.1 0x007E1830 PC1.0 0x007E1760 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0071A640 XB1.2.1 0x8261B3D0 PC1.2 F0x008E6010 PC1.1 0x007DF600 PC1.0 0x007DF530 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007388B0 XB1.2.1 0x82634050 PC1.2 0x008FB8D0 PC1.1 0x007DF610 PC1.0 0x007DF540 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007388C0 XB1.2.1 0x82634058 PC1.2 0x008FB8E0 PC1.1 0x007DF620 PC1.0 0x007DF550 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00739420 XB1.2.1 0x82634398 PC1.2 0x008FC4A0 PC1.1 0x007E0160 PC1.0 0x007E0090 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073AAE0 XB1.2.1 0x82636178 PC1.2 0x008FDB00 PC1.1 0x007E1910 PC1.0 0x007E1840 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073A0D0 XB1.2.1 0x82635D00 PC1.2 0x008FD150 PC1.1 0x007E0FB0 PC1.0 0x007E0EE0 XB1.0 ?.
    virtual ~NiScreenSpaceCamera();

    NiTArray<NiPointer<NiScreenPolygon> > m_kScreenPolygons; // 124. Name src: Gamebryo 2.3.0.1
    NiTArray<NiPointer<NiScreenTexture> > m_kScreenTextures; // 134. Name src: Gamebryo 2.3.0.1

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073A220 XB1.2.1 0x82635E38 PC1.2 0x008FD2A0 PC1.1 0x007E10F0 PC1.0 0x007E1020 XB1.0 ?.
    void CopyMembers(NiScreenSpaceCamera* pkDest,
        NiCloningProcess& kCloning);
};

#endif

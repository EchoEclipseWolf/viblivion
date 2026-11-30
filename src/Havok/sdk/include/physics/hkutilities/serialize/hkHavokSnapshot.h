// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/serialize/hkHavokSnapshot.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_HKHAVOKSNAPSHOT_H
#define HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_HKHAVOKSNAPSHOT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkClass;
#include <hkserialize/packfile/hkPackfileReader.h>
class hkPhysicsData;
class hkStreamReader;
class hkStreamWriter;
#include <hkserialize/util/hkStructureLayout.h>
#include <hkserialize/packfile/hkPackfileWriter.h>
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkHavokSnapshot. Name src: TDU PDB
class hkHavokSnapshot
{
public:
    // Replaces meshes and height fields by their storage versions and drops the world's fixed body.
    // Type location src: inferred.
    class ConvertListener : public hkPackfileWriter::AddObjectListener
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ConvertListener() {}
        // FUNCTION PC1.2.1 0x008BC370 XB1.2.1 0x827CCE18 PC1.2 0x00714730 PC1.1 0x0078D9C0 PC1.0 0x0078DC10 XB1.0 ?.
        virtual ~ConvertListener();
        // Name src: TH1 PDB.
        // FUNCTION PC1.2.1 0x008BC3E0 XB1.2.1 0x827CCED8 PC1.2 0x007147A0 PC1.1 0x0078DA30 PC1.0 0x0078DC80 XB1.0 ?.
        virtual void addObjectCallback(const void*& object, const void*& klass);
        hkArray<hkReferencedObject*> m_objects;  // +0x4. Name src: FNV PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC540 XB1.2.1 0x827CD0E8 PC1.2 0x00714900 PC1.1 0x0078DB90 PC1.0 0x0078DDE0 XB1.0 ?.
    static hkBool HK_CALL save(const void* data, const hkClass& dataClass, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC660 XB1.2.1 0x827CD278 PC1.2 0x00714A20 PC1.1 0x0078DCB0 PC1.0 0x0078DF00 XB1.0 ?.
    static hkBool HK_CALL save(const hkPhysicsData* data, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC6C0 XB1.2.1 0x827CD300 PC1.2 0x00714A80 PC1.1 0x0078DD10 PC1.0 0x0078DF60 XB1.0 ?.
    static hkBool HK_CALL save(const hkWorld* world, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout);
    hkPhysicsData* load(hkStreamReader*, hkPackfileReader::AllocatedData**);
};


#endif

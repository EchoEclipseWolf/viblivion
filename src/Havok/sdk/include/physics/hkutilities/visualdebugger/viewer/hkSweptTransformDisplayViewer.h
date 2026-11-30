// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSweptTransformDisplayViewer.obj).
// Draws the t0/t1 swept transforms of every entity ("SweptTransforms", string 0xA9D3C8, tag 0xBA8420). Layout (dtor
// 0x91B210): hkReferencedObject +0, hkProcess +0x08, world-listener +0x20 (via hkWorldViewerBase, m_context +0x24),
// hkEntityListener +0x28, hkWorldPostSimulationListener +0x2C, m_worldEntities +0x30. Vtables: primary 0xA9D438,
// hkProcess part 0xA9D420, listener 0xA9D418, entity listener 0xA9D404, post-simulation 0xA9D3F8. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKSWEPTTRANSFORMDISPLAYVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKSWEPTTRANSFORMDISPLAYVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkCollidable;
class hkEntity;
class hkStepInfo;

// Type location src: TDU PDB.
class hkSweptTransformDisplayViewer : public hkWorldViewerBase, public hkEntityListener, public hkWorldPostSimulationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091AC10 XB1.2.1 0x828404E8 PC1.2 0x00772EB0 PC1.1 0x0080C8E0 PC1.0 0x0080C870 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091AC40 XB1.2.1 0x82840550 PC1.2 0x00772EE0 PC1.1 0x0080C910 PC1.0 0x0080C8A0 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091AA70 XB1.2.1 0x828402A8 PC1.2 0x00772D10 PC1.1 0x0080C740 PC1.0 0x0080C6D0 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B110 XB1.2.1 0x82840BC8 PC1.2 0x007733B0 PC1.1 0x0080CDE0 PC1.0 0x0080CD70 XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "SweptTransforms"; }
    // FUNCTION PC1.2.1 0x0091AA10 XB1.2.1 0x82840208 PC1.2 0x00772CB0 PC1.1 0x0080C6E0 PC1.0 0x0080C670 XB1.0 ?.
    hkSweptTransformDisplayViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x0091B210 XB1.2.1 0x82840CD0 PC1.2 0x007734B0 PC1.1 0x0080CEE0 PC1.0 0x0080CE70 XB1.0 ?.
    virtual ~hkSweptTransformDisplayViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091ADB0 XB1.2.1 0x828407B8 PC1.2 0x00773050 PC1.1 0x0080CA80 PC1.0 0x0080CA10 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091AAB0 XB1.2.1 0x828402D0 PC1.2 0x00772D50 PC1.1 0x0080C780 PC1.0 0x0080C710 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity);
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B150 XB1.2.1 0x82840C30 PC1.2 0x007733F0 PC1.1 0x0080CE20 PC1.0 0x0080CDB0 XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B2A0 XB1.2.1 0x82840DC0 PC1.2 0x00773540 PC1.1 0x0080CF70 PC1.0 0x0080CF00 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091AC60 XB1.2.1 0x82840590 PC1.2 0x00772F00 PC1.1 0x0080C930 PC1.0 0x0080C8C0 XB1.0 ?.
    void addWorld(hkWorld* world);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int findWorld(hkWorld* world)
    {
        int numWorlds = m_worldEntities.getSize();
        for (int i = 0; i < numWorlds; ++i)
        {
            if (m_worldEntities[i]->world == world)
            {
                return i;
            }
        }
        return -1;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B160 XB1.2.1 0x82840C38 PC1.2 0x00773400 PC1.1 0x0080CE30 PC1.0 0x0080CDC0 XB1.0 ?.
    void removeWorld(int worldIndex);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0091ABA0 XB1.2.1 0x82840448 PC1.2 0x00772E40 PC1.1 0x0080C870 PC1.0 0x0080C800 XB1.0 ?.
    void removeAllGeometries(int worldIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091A910 XB1.2.1 0x828400E0 PC1.2 0x00772BB0 PC1.1 0x0080C5E0 PC1.0 0x0080C570 XB1.0 ?.
    virtual void inactiveEntityMovedCallback(hkEntity* entity);

    // Type location src: inferred.
    struct WorldToEntityData
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB, WorldToEntityData)
        hkWorld* world;
        hkArray<hkUlong> entitiesCreated;  // Name src: FNV PDB
    };
    hkArray<WorldToEntityData*> m_worldEntities;  // +0x30. Name src: inferred
    static int m_tag;
};


#endif

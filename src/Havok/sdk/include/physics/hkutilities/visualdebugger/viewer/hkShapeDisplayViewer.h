// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkShapeDisplayViewer.obj).
// Draws the shape of every entity ("Shapes", string 0xA96140, tag 0xBA8438). Layout (ctor 0x91BD70, dtor 0x91C520):
// hkReferencedObject +0, hkProcess +0x08, world-listener +0x20 (hkWorldViewerBase, m_context +0x24), hkEntityListener
// +0x28, hkWorldPostSimulationListener +0x2C, m_worldEntities +0x30, m_enableShapeTransformUpdate +0x3C; size 0x40.
// Vtables: primary 0xA9D5E0 (~dtor ??_G 0x91C5F0), hkProcess part 0xA9D5C8, world-listener 0xA9D5C0 (worldAdded
// 0x91C140 thunk to addWorld, worldRemoved 0x91C5B0), entity listener 0xA9D5AC (entityAdded 0x91C150, entityRemoved
// 0x91BE50), post-simulation 0xA9D5A0 (postSimulation 0x91BC60, inactiveEntityMoved 0x91BD40). The constructor looks
// up the process context whose type string is "ShapeDisplayViewerOptions" (0xA9D584) and copies the byte at +0x40 of
// it. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKSHAPEDISPLAYVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKSHAPEDISPLAYVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkEntity;
class hkStepInfo;

// Type location src: TDU PDB.
class hkShapeDisplayViewer : public hkWorldViewerBase, public hkEntityListener, public hkWorldPostSimulationListener
{
public:
    // Process context the constructor looks up by its type string. ). Name src: TDU PDB ~ShapeDisplayViewerOptions.
    // Type location src: inferred.
    class ShapeDisplayViewerOptions : public hkProcessContext
    {
    public:
        hkBool m_enableShapeTransformUpdate;  // +0x40. Name src: FNV PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BAC0 XB1.2.1 0x82841C70 PC1.2 0x00773EC0 PC1.1 0x0080D7D0 PC1.0 0x0080D880 XB1.0 ?.
    static void HK_CALL synchronizeTransforms(hkDebugDisplayHandler* displayHandler, hkWorld* world, float time);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BF60 XB1.2.1 0x82842258 PC1.2 0x00774360 PC1.1 0x0080DC70 PC1.0 0x0080DD20 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BF90 XB1.2.1 0x828422C0 PC1.2 0x00774390 PC1.1 0x0080DCA0 PC1.0 0x0080DD50 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BE10 XB1.2.1 0x82842070 PC1.2 0x00774210 PC1.1 0x0080DB20 PC1.0 0x0080DBD0 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C100 XB1.2.1 ? PC1.2 0x007743B0 PC1.1 0x0080D590 PC1.0 0x0080DD70 XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "Shapes"; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BA70 XB1.2.1 0x82841BC8 PC1.2 0x00773E70 PC1.1 0x0080D780 PC1.0 0x0080D830 XB1.0 ?.
    static inline hkUint32 HK_CALL getId(hkEntity* entity)
    {
        return (entity->hasProperty(0x1134)) ? hkUint32(entity->getProperty(0x1134).getInt()) : hkUint32(entity->getCollidable());
    }
    // FUNCTION PC1.2.1 0x0091BD70 XB1.2.1 0x82841F68 PC1.2 0x00774170 PC1.1 0x0080DA80 PC1.0 0x0080DB30 XB1.0 ?.
    hkShapeDisplayViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x0091C520 XB1.2.1 0x82842840 PC1.2 0x007747C0 PC1.1 0x0080E1F0 PC1.0 0x0080E180 XB1.0 ?.
    virtual ~hkShapeDisplayViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C150 XB1.2.1 0x82842300 PC1.2 0x007743F0 PC1.1 0x0080DE20 PC1.0 0x0080DDB0 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BE50 XB1.2.1 0x82842098 PC1.2 0x00774250 PC1.1 0x0080DB60 PC1.0 0x0080DC10 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BC60 XB1.2.1 0x82841DF8 PC1.2 0x00774060 PC1.1 0x0080D970 PC1.0 0x0080DA20 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C140 XB1.2.1 ? PC1.2 0x00773CB0 PC1.1 0x0080DE10 PC1.0 0x0080D670 XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C5B0 XB1.2.1 0x82842930 PC1.2 0x00774850 PC1.1 0x0080E280 PC1.0 0x0080E210 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BD40 XB1.2.1 0x82841F00 PC1.2 0x00774140 PC1.1 0x0080DA50 PC1.0 0x0080DB00 XB1.0 ?.
    virtual void inactiveEntityMovedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BFB0 XB1.2.1 0x82841368 PC1.2 0x00773940 PC1.1 0x0080DCC0 PC1.0 0x0080D300 XB1.0 ?.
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
    // FUNCTION PC1.2.1 0x0091C470 XB1.2.1 0x828427A8 PC1.2 0x00774710 PC1.1 0x0080E140 PC1.0 0x0080E0D0 XB1.0 ?.
    void removeWorld(int worldIndex);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0091BEF0 XB1.2.1 0x828421B8 PC1.2 0x007742F0 PC1.1 0x0080DC00 PC1.0 0x0080DCB0 XB1.0 ?.
    void removeAllGeometries(int worldIndex);

    // Type location src: inferred.
    struct WorldToEntityData
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB, WorldToEntityData)
        hkWorld* world;
        hkArray<hkUint32> entitiesCreated;  // Name src: FNV PDB
    };
    hkArray<WorldToEntityData*> m_worldEntities;  // +0x30. Name src: inferred
    hkBool m_enableShapeTransformUpdate;  // +0x3C (Name src: Havok 5.1)
    static int m_tag;
};


#endif

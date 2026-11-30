// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConvexRadiusViewer.obj).
/* Havok 3.1 hkConvexRadiusViewer: draws the convex radius of every entity shape ("Convex Radius", tag 0xBA842C).
   Same layout and hierarchy as hkSweptTransformDisplayViewer: hkWorldViewerBase (0x28), hkEntityListener +0x28,
   hkWorldPostSimulationListener +0x2C, m_worldEntities +0x30; size 0x3C. Name src: Havok 5.1. */
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONVEXRADIUSVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONVEXRADIUSVIEWER_H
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
class hkConvexRadiusViewer : public hkWorldViewerBase, public hkEntityListener, public hkWorldPostSimulationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B650 XB1.2.1 0x828412C0 PC1.2 0x007738F0 PC1.1 0x0080D320 PC1.0 0x0080D2B0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B680 XB1.2.1 0x82841328 PC1.2 0x00773920 PC1.1 0x0080D350 PC1.0 0x0080D2E0 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B510 XB1.2.1 0x828410E8 PC1.2 0x007737B0 PC1.1 0x0080D1E0 PC1.0 0x0080D170 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "Convex Radius"; }
    // FUNCTION PC1.2.1 0x0091B4B0 XB1.2.1 0x82841048 PC1.2 0x00773750 PC1.1 0x0080D180 PC1.0 0x0080D110 XB1.0 ?.
    hkConvexRadiusViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x0091B970 XB1.2.1 0x82841A20 PC1.2 0x00773D70 PC1.1 0x0080D680 PC1.0 0x0080D730 XB1.0 ?.
    virtual ~hkConvexRadiusViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B6A0 XB1.2.1 0x82841598 PC1.2 0x00773A90 PC1.1 0x0080D370 PC1.0 0x0080D450 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B550 XB1.2.1 0x82841110 PC1.2 0x007737F0 PC1.1 0x0080D220 PC1.0 0x0080D1B0 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B340 XB1.2.1 0x82840EA0 PC1.2 0x007735E0 PC1.1 0x0080D010 PC1.0 0x0080CFA0 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091BA00 XB1.2.1 0x82841B10 PC1.2 0x00773E00 PC1.1 0x0080D710 PC1.0 0x0080D7C0 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091BFB0 XB1.2.1 ? PC1.2 F0x00773940 PC1.1 F0x0080DCC0 PC1.0 F0x0080D300 XB1.0 ?.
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
    // FUNCTION PC1.2.1 0x0091B8C0 XB1.2.1 0x82840C38 PC1.2 0x00773CC0 PC1.1 0x0080D5D0 PC1.0 0x0080D680 XB1.0 ?.
    void removeWorld(int worldIndex);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0091B5E0 XB1.2.1 0x82841220 PC1.2 0x00773880 PC1.1 0x0080D2B0 PC1.0 0x0080D240 XB1.0 ?.
    void removeAllGeometries(int worldIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091B310 XB1.2.1 ? PC1.2 0x007735B0 PC1.1 0x0080CFE0 PC1.0 0x0080CF70 XB1.0 ?.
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

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPhantomDisplayViewer.obj).
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/error/hkError.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkbase/stream/hkOstream.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/viewer/hkPhantomDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayBuilder.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
#include <hkvisualize/type/hkColor.h>
#include <hkbase/singleton/hkSingleton.h>
#include <new>
#ifdef __clang__   // declared before first use; MSVC reads this as a definition
template<> hkUserShapePhantomTypeIdentifier* hkSingleton<hkUserShapePhantomTypeIdentifier>::s_instance;
#endif

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13C40 XB1.2.1 0x82A123B8 PC1.2 0x00A03B20 PC1.1 0x009EB3D0 PC1.0 0x009D9D80 XB1.0 ?.
static const unsigned int HK_DEFAULT_PHANTOM_COLOR = hkColor::rgbFromChars( 240, 200, 0, 200 );

// GLOBAL PC1.2.1 0x00BA8448 XB1.2.1 0x82AEC8F4 PC1.2 0x00B9CE48 PC1.1 0x00B674C8 PC1.0 0x00B4D848 XB1.0 ?. Name src: OR PDB
int hkPhantomDisplayViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CDD0 XB1.2.1 0x828436C8 PC1.2 0x00775140 PC1.1 0x0080EAB0 PC1.0 0x0080E9E0 XB1.0 ?.
int hkPhantomDisplayViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D250 XB1.2.1 0x82843CF0 PC1.2 0x007755C0 PC1.1 0x0080EF30 PC1.0 0x0080EE60 XB1.0 ?.
void hkPhantomDisplayViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// FUNCTION PC1.2.1 0x0091CD70 XB1.2.1 0x82843628 PC1.2 0x007750E0 PC1.1 0x0080EA50 PC1.0 0x0080E980 XB1.0 ?.
hkPhantomDisplayViewer::hkPhantomDisplayViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CFE0 XB1.2.1 0x82843940 PC1.2 0x00775350 PC1.1 0x0080ECC0 PC1.0 0x0080EBF0 XB1.0 ?.
hkProcess* hkPhantomDisplayViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkPhantomDisplayViewer(contexts);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CE10 XB1.2.1 0x828436F0 PC1.2 0x00775180 PC1.1 0x0080EAF0 PC1.0 0x0080EA20 XB1.0 ?.
void hkPhantomDisplayViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            addWorld(m_context->m_worlds[i]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CF10 XB1.2.1 0x82843860 PC1.2 0x00775280 PC1.1 0x0080EBF0 PC1.0 0x0080EB20 XB1.0 ?.
void hkPhantomDisplayViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CF00 XB1.2.1 0x82843858 PC1.2 0x00775270 PC1.1 0x0080EBE0 PC1.0 0x0080EB10 XB1.0 ?.
void hkPhantomDisplayViewer::worldRemovedCallback(hkWorld* world)
{
    removeWorld(world);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091CCA0 XB1.2.1 0x82843490 PC1.2 0x00775010 PC1.1 0x0080E980 PC1.0 0x0080E8B0 XB1.0 ?.
void hkPhantomDisplayViewer::addWorld(hkWorld* world)
{
    world->addPhantomListener(this);
    world->addWorldPostSimulationListener(this);
    for (int i = 0; i < world->getPhantoms().getSize(); ++i)
    {
        phantomAddedCallback(world->getPhantoms()[i]);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091CC30 XB1.2.1 0x828433F8 PC1.2 0x00774FA0 PC1.1 0x0080E910 PC1.0 0x0080E840 XB1.0 ?.
void hkPhantomDisplayViewer::removeWorld(hkWorld* world)
{
    world->removePhantomListener(this);
    world->removeWorldPostSimulationListener(this);
    for (int i = 0; i < world->getPhantoms().getSize(); ++i)
    {
        phantomRemovedCallback(world->getPhantoms()[i]);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CD10 XB1.2.1 ? PC1.2 0x00775080 PC1.1 0x0080E9F0 PC1.0 0x0080E920 XB1.0 ?.
void hkPhantomDisplayViewer::phantomRemovedCallback(hkPhantom* phantom)
{
    int index = m_phantomShapesCreated.indexOf(phantom);
    if (index >= 0)
    {
        m_phantomShapesCreated.removeAt(index);
        m_displayHandler->removeGeometry((hkUlong)phantom->getCollidable(), m_tag);
    }
}

// FUNCTION PC1.2.1 0x0091CE50 XB1.2.1 0x82843758 PC1.2 0x007751C0 PC1.1 0x0080EB30 PC1.0 0x0080EA60 XB1.0 ?.
hkPhantomDisplayViewer::~hkPhantomDisplayViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            removeWorld(m_context->m_worlds[i]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D040 XB1.2.1 0x82843A10 PC1.2 0x007753B0 PC1.1 0x0080ED20 PC1.0 0x0080EC50 XB1.0 ?.
void hkPhantomDisplayViewer::phantomAddedCallback(hkPhantom* phantom)
{
    const hkShape* shape = phantom->getCollidable()->getShape();
    const int type = phantom->getType();

    hkArray<hkDisplayGeometry*> displayGeometries;
    bool isShapePhantom = (type == 1) || (type == 2);
    if (!isShapePhantom)
    {
        isShapePhantom = hkSingleton<hkUserShapePhantomTypeIdentifier>::s_instance->m_shapePhantomTypes.indexOf((hkPhantomType)type) != -1;
    }

    if (isShapePhantom && shape)
    {
        hkShapeDisplayBuilder::hkShapeDisplayBuilderEnvironment environment;
        hkShapeDisplayBuilder builder(environment);
        builder.buildDisplayGeometries(shape, displayGeometries);

        for (int i = displayGeometries.getSize() - 1; i >= 0; --i)
        {
            if (displayGeometries[i]->getType() == 6 && displayGeometries[i]->getGeometry() == 0)
            {
                {
                    char reportBuffer[512];
                    hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
                    stream << "Unable to build display geometry from hkShape geometry data";
                    hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\visualdebugger\\viewer\\hkPhantomDisplay", 146);
                }
                displayGeometries.removeAt(i);
            }
        }

        m_phantomShapesCreated.pushBack(phantom);

        const hkCollidable* collidable = phantom->getCollidable();
        const hkUlong id = (hkUlong)collidable;
        m_displayHandler->addGeometry(displayGeometries, collidable->getTransform(), id, m_tag);
        m_displayHandler->setGeometryColor(HK_DEFAULT_PHANTOM_COLOR, id, m_tag);

        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            delete displayGeometries[i];
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D270 XB1.2.1 0x82843D30 PC1.2 0x007755E0 PC1.1 0x0080EF50 PC1.0 0x0080EE80 XB1.0 ?.
void hkPhantomDisplayViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("hkPhantomDisplayViewer", HK_NULL);

    {
        hkObjectArray<hkDisplayAABB> phantomAabbGeometries;
        const hkArray<hkPhantom*>& phantoms = world->getPhantoms();
        phantomAabbGeometries.setSize(phantoms.getSize());

        hkArray<hkDisplayGeometry*> displayGeometries;
        displayGeometries.setSize(phantoms.getSize());

        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            hkAabb aabb;
            phantoms[i]->calcAabb(aabb);
            phantomAabbGeometries[i].setExtents(aabb.m_min, aabb.m_max);
            displayGeometries[i] = &phantomAabbGeometries[i];
        }

        m_displayHandler->displayGeometry(displayGeometries, HK_DEFAULT_PHANTOM_COLOR, m_tag);
    }

    for (int j = 0; j < m_phantomShapesCreated.getSize(); ++j)
    {
        hkCollidable* collidable = m_phantomShapesCreated[j]->getCollidable();
        const hkTransform& transform = m_phantomShapesCreated[j]->getCollidable()->getTransform();
        const hkUlong id = (hkUlong)collidable;
        m_displayHandler->updateGeometry(transform, id, m_tag);
    }

    HK_TIMER_END();
}

// FUNCTION PC1.2.1 0x0091D010 XB1.2.1 0x828439A8 PC1.2 0x00775380 PC1.1 0x0080ECF0 PC1.0 0x0080EC20 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CDE0 XB1.2.1 0x828436D8 PC1.2 0x00775150 PC1.1 0x0080EAC0 PC1.0 0x0080E9F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CDF0 XB1.2.1 0x828436E0 PC1.2 0x00775160 PC1.1 0x0080EAD0 PC1.0 0x0080EA00 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CE00 XB1.2.1 0x828436E8 PC1.2 0x00775170 PC1.1 0x0080EAE0 PC1.0 0x0080EA10 XB1.0 ?.

// hkUserShapePhantomTypeIdentifier: singleton creator and registration.


// FUNCTION PC1.2.1 0x0091CF60 XB1.2.1 0x828438D8 PC1.2 0x007752D0 PC1.1 0x0080EC40 PC1.0 0x0080EB70 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0091CF20 XB1.2.1 0x82843868 PC1.2 0x00775290 PC1.1 0x0080EC00 PC1.0 0x0080EB30 XB1.0 ?.
hkReferencedObject* HK_CALL hkUserShapePhantomTypeIdentifiercreate()
{
    return new hkUserShapePhantomTypeIdentifier();
}

// GLOBAL PC1.2.1 0x00BA8450 XB1.2.1 ? PC1.2 0x00B9CE50 PC1.1 0x00B674D0 PC1.0 0x00B4D850 XB1.0 ? hkSingleton<hkUserShapePhantomTypeIdentifier>::s_instance. Name src: OR PDB
template<> hkUserShapePhantomTypeIdentifier* hkSingleton<hkUserShapePhantomTypeIdentifier>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13C60 XB1.2.1 0x82A123F0 PC1.2 0x00A03FF0 PC1.1 0x009EB3F0 PC1.0 0x009D9DA0 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkUserShapePhantomTypeIdentifier(&hkUserShapePhantomTypeIdentifiercreate, (void**)&hkSingleton<hkUserShapePhantomTypeIdentifier>::s_instance);

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/serialize/hkhavoksnapshot.h).

#include <hkbase/class/hkClass.h>
#include <hkcollide/shape/storagemesh/hkStorageMeshShape.h>
#include <hkcollide/shape/storagesampledheightfield/hkStorageSampledHeightFieldShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkserialize/packfile/binary/hkBinaryPackfileWriter.h>
#include <hkserialize/packfile/xml/hkXmlPackfileWriter.h>
#include <hkserialize/util/hkRootLevelContainer.h>
#include <hkutilities/serialize/hkHavokSnapshot.h>
#include <hkutilities/serialize/hkPhysicsData.h>

extern const hkClass hkPhysicsDataClass;
extern const hkClass hkMeshShapeClass;
extern const hkClass hkStorageMeshShapeClass;
extern const hkClass hkSampledHeightFieldShapeClass;
extern const hkClass hkStorageSampledHeightFieldShapeClass;
extern const hkClass hkRigidBodyClass;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC540 XB1.2.1 0x827CD0E8 PC1.2 0x00714900 PC1.1 0x0078DB90 PC1.0 0x0078DDE0 XB1.0 ?.
hkBool HK_CALL hkHavokSnapshot::save(const void* data, const hkClass& dataClass, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout)
{
	hkBool result = false;
	if (writer)
	{
		hkPackfileWriter* pw;
		if (binaryFormat)
		{
			pw = new hkBinaryPackfileWriter;
		}
		else
		{
			pw = new hkXmlPackfileWriter;
		}
		ConvertListener convertListener;
		pw->setContents(const_cast<void*>(data), dataClass, &convertListener);
		hkPackfileWriter::Options options;
		union { hkUint32 i; char c[4]; } tag;
		tag.c[0] = 's';
		tag.c[1] = 'n';
		tag.c[2] = 'a';
		tag.c[3] = 'p';
		options.m_userTag = tag.i;
		if (targetLayout)
		{
			options.m_layout = hkStructureLayout(*targetLayout);
		}
		result = pw->save(writer, options) == HK_SUCCESS;
		pw->removeReference();
	}
	return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC660 XB1.2.1 0x827CD278 PC1.2 0x00714A20 PC1.1 0x0078DCB0 PC1.0 0x0078DF00 XB1.0 ?.
hkBool HK_CALL hkHavokSnapshot::save(const hkPhysicsData* data, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout)
{
	hkRootLevelContainer container;
	hkRootLevelContainer::NamedVariant variant;
	variant.m_name = "SnapshotSave";
	variant.m_variant.m_object = const_cast<hkPhysicsData*>(data);
	container.m_namedVariants = &variant;
	variant.m_variant.m_class = &hkPhysicsDataClass;
	container.m_numNamedVariants = 1;
	return save(&container, hkRootLevelContainerClass, writer, binaryFormat, targetLayout);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC6C0 XB1.2.1 0x827CD300 PC1.2 0x00714A80 PC1.1 0x0078DD10 PC1.0 0x0078DF60 XB1.0 ?.
hkBool HK_CALL hkHavokSnapshot::save(const hkWorld* world, hkStreamWriter* writer, hkBool binaryFormat, const hkStructureLayout::LayoutRules* targetLayout)
{
	hkPhysicsData data;
	data.populateFromWorld(world);
	return save(&data, writer, binaryFormat, targetLayout);
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x008BC3E0 XB1.2.1 0x827CCED8 PC1.2 0x007147A0 PC1.1 0x0078DA30 PC1.0 0x0078DC80 XB1.0 ?.
void hkHavokSnapshot::ConvertListener::addObjectCallback(const void*& object, const void*& klass)
{
	if (hkMeshShapeClass.isSuperClass(*static_cast<const hkClass*>(klass)) && klass != &hkStorageMeshShapeClass)
	{
		const hkMeshShape* mesh = static_cast<const hkMeshShape*>(object);
		hkStorageMeshShape* storage = new hkStorageMeshShape(mesh);
		m_objects.pushBack(storage);
		object = storage;
		klass = &hkStorageMeshShapeClass;
		return;
	}
	if (hkSampledHeightFieldShapeClass.isSuperClass(*static_cast<const hkClass*>(klass)) && klass != &hkStorageSampledHeightFieldShapeClass)
	{
		const hkSampledHeightFieldShape* sampled = static_cast<const hkSampledHeightFieldShape*>(object);
		hkReferencedObject* storage = new hkStorageSampledHeightFieldShape(sampled);
		m_objects.pushBack(storage);
		object = storage;
		klass = &hkStorageSampledHeightFieldShapeClass;
		return;
	}
	else if (hkRigidBodyClass.isSuperClass(*static_cast<const hkClass*>(klass)))
	{
		const hkRigidBody* body = static_cast<const hkRigidBody*>(object);
		if (hkWorld* world = body->getWorld())
		{
			if (world->getFixedRigidBody() == body)
			{
				object = HK_NULL;
				klass = HK_NULL;
			}
		}
	}
}

// FUNCTION PC1.2.1 0x008BC370 XB1.2.1 0x827CCE18 PC1.2 0x00714730 PC1.1 0x0078D9C0 PC1.0 0x0078DC10 XB1.0 ?.
hkHavokSnapshot::ConvertListener::~ConvertListener()
{
	for (int i = 0; i < m_objects.getSize(); ++i)
	{
		delete m_objects[i];
	}
}

// FUNCTION PC1.2.1 0x008BC520 XB1.2.1 0x827CD098 PC1.2 0x007148E0 PC1.1 0x0078DB70 PC1.0 0x0078DDC0 XB1.0 ?.

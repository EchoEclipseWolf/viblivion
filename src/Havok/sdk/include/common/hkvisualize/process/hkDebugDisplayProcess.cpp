// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDebugDisplayProcess.obj).

#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/process/hkDebugDisplayProcess.h>
#include <hkvisualize/hkProcessFactory.h>

// GLOBAL PC1.2.1 0x00BA9508 XB1.2.1 0x82AED9B0 PC1.2 0x00B9DF08 PC1.1 0x00B68770 PC1.0 0x00B4EAF0 XB1.0 ?. Name src: OR PDB
int hkDebugDisplayProcess::m_tag;

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947670 XB1.2.1 ? PC1.2 0x0079FA20 PC1.1 0x0083A630 PC1.0 0x0083A530 XB1.0 ?.
hkResult hkDebugDisplayProcess::addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, hkUlong id, int tag)
{
	return m_displayHandler->addGeometry(geometries, transform, id, m_tag);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009476D0 XB1.2.1 ? PC1.2 0x0079FA80 PC1.1 0x0083A690 PC1.0 0x0083A590 XB1.0 ?.
hkResult hkDebugDisplayProcess::setGeometryColor(int color, hkUlong id, int tag)
{
	return m_displayHandler->setGeometryColor(color, id, m_tag);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009476F0 XB1.2.1 ? PC1.2 0x0079FAA0 PC1.1 0x0083A6B0 PC1.0 0x0083A5B0 XB1.0 ?.
hkResult hkDebugDisplayProcess::updateGeometry(const hkTransform& transform, hkUlong id, int tag)
{
	return m_displayHandler->updateGeometry(transform, id, m_tag);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947710 XB1.2.1 ? PC1.2 0x0079FAC0 PC1.1 0x0083A6D0 PC1.0 0x0083A5D0 XB1.0 ?.
hkResult hkDebugDisplayProcess::removeGeometry(hkUlong id, int tag)
{
	return m_displayHandler->removeGeometry(id, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947730 XB1.2.1 ? PC1.2 0x0079FAE0 PC1.1 0x0083A6F0 PC1.0 0x0083A5F0 XB1.0 ?.
hkResult hkDebugDisplayProcess::updateCamera(const hkVector4& from, const hkVector4& to, const hkVector4& up, hkReal nearPlane, hkReal farPlane, hkReal fov, const char* name)
{
	return m_displayHandler->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947740 XB1.2.1 ? PC1.2 0x0079FAF0 PC1.1 0x0083A700 PC1.0 0x0083A600 XB1.0 ?.
hkResult hkDebugDisplayProcess::displayPoint(const hkVector4& position, int color, int tag)
{
	return m_displayHandler->displayPoint(position, color, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947760 XB1.2.1 ? PC1.2 0x0079FB10 PC1.1 0x0083A720 PC1.0 0x0083A620 XB1.0 ?.
hkResult hkDebugDisplayProcess::displayLine(const hkVector4& start, const hkVector4& end, int color, int tag)
{
	return m_displayHandler->displayLine(start, end, color, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947780 XB1.2.1 ? PC1.2 0x0079FB30 PC1.1 0x0083A740 PC1.0 0x0083A640 XB1.0 ?.
hkResult hkDebugDisplayProcess::displayText(const char* text, int color, int tag)
{
	return m_displayHandler->displayText(text, color, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947690 XB1.2.1 ? PC1.2 0x0079FA40 PC1.1 0x0083A650 PC1.0 0x0083A550 XB1.0 ?.
hkResult hkDebugDisplayProcess::displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, int color, int tag)
{
	return m_displayHandler->displayGeometry(geometries, transform, color, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009476B0 XB1.2.1 ? PC1.2 0x0079FA60 PC1.1 0x0083A670 PC1.0 0x0083A570 XB1.0 ?.
hkResult hkDebugDisplayProcess::displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, int color, int tag)
{
	return m_displayHandler->displayGeometry(geometries, color, m_tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009477A0 XB1.2.1 ? PC1.2 0x0079FB50 PC1.1 0x0083A760 PC1.0 0x0083A660 XB1.0 ?.
hkResult hkDebugDisplayProcess::sendMemStatsDump(const char* data, int length)
{
	return m_displayHandler->sendMemStatsDump(data, length);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009477B0 XB1.2.1 ? PC1.2 0x0079FB60 PC1.1 0x0083A770 PC1.0 0x0083A670 XB1.0 ?.
hkResult hkDebugDisplayProcess::holdImmediate()
{
	return m_displayHandler->holdImmediate();
}

// FUNCTION PC1.2.1 0x009477C0 XB1.2.1 0x82873408 PC1.2 0x0079FB70 PC1.1 0x0083A780 PC1.0 0x0083A680 XB1.0 ?.
// Name src: TDU PDB. Registers the process on first use and installs itself as a
// debug display handler.
hkDebugDisplayProcess::hkDebugDisplayProcess()
	: hkProcess(true)
{
	if (m_tag == 0)
	{
		m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
	}
	hkDebugDisplay::getInstance().addDebugDisplayHandler(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00947830 XB1.2.1 0x828734B0 PC1.2 0x0079FBE0 PC1.1 0x0083A7F0 PC1.0 0x0083A6F0 XB1.0 ?.
int hkDebugDisplayProcess::getProcessTag()
{
	return m_tag;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x828734D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
hkDebugDisplayProcess::~hkDebugDisplayProcess()
{
	hkDebugDisplay::getInstance().removeDebugDisplayHandler(this);
}

// FUNCTION PC1.2.1 0x00947890 XB1.2.1 0x828735B8 PC1.2 0x0079FC40 PC1.1 0x0083A850 PC1.0 0x0083A750 XB1.0 ?.
// FUNCTION PC1.2.1 0x00947840 XB1.2.1 0x828734C0 PC1.2 0x0079FBF0 PC1.1 0x0083A800 PC1.0 0x0083A700 XB1.0 ?.
// FUNCTION PC1.2.1 0x00947850 XB1.2.1 0x828734C8 PC1.2 0x0079FC00 PC1.1 0x0083A810 PC1.0 0x0083A710 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947860 XB1.2.1 0x82873560 PC1.2 0x0079FC10 PC1.1 0x0083A820 PC1.0 0x0083A720 XB1.0 ?.
hkProcess* hkDebugDisplayProcess::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkDebugDisplayProcess();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009478F0 XB1.2.1 0x82873620 PC1.2 0x0079FCA0 PC1.1 0x0083A8B0 PC1.0 0x0083A7B0 XB1.0 ?.
void hkDebugDisplayProcess::registerProcess()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

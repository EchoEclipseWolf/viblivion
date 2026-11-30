// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/action/hkBinaryAction.h).
// x86: hkAction 0x18, m_entityA +0x18, m_entityB +0x1C, size 0x20.
#ifndef HK_DYNAMICS2_BINARY_ACTION_H
#define HK_DYNAMICS2_BINARY_ACTION_H

#include <hkdynamics/action/hkAction.h>

class hkEntity;

// Type location src: TDU PDB.
class hkBinaryAction : public hkAction
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkBinaryAction;
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7B70 XB1.2.1 0x82870C48 PC1.2 0x0073FD40 PC1.1 0x007B5160 PC1.0 0x007B5090 XB1.0 ?.
	hkBinaryAction(hkEntity* entityA, hkEntity* entityB, hkUint32 userData = 0);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkBinaryAction(hkFinishLoadedObjectFlag flag) : hkAction(flag) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7D10 XB1.2.1 0x82870E60 PC1.2 0x0073FF00 PC1.1 0x007B5300 PC1.0 0x007B5250 XB1.0 ?.
	virtual void getEntities(hkArray<hkEntity*>& entitiesOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008F5790 XB1.2.1 ? PC1.2 F0x0073FDA0 PC1.1 F0x007DC5E0 PC1.0 F0x007B50F0 XB1.0 ?.
	virtual void entityRemovedCallback(hkEntity* entity);
protected:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7C70 XB1.2.1 ? PC1.2 0x0073FE60 PC1.1 0x007B5260 PC1.0 0x007B51B0 XB1.0 ?.
	virtual ~hkBinaryAction();

public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008E7BD0 XB1.2.1 ? PC1.2 F0x0073FDC0 PC1.1 F0x007B51C0 PC1.0 F0x007B5110 XB1.0 ?.
	void setEntityA(hkEntity* entityA);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkEntity* getEntityA();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7C20 XB1.2.1 0x82870D60 PC1.2 0x0073FE10 PC1.1 0x007B5210 PC1.0 0x007B5160 XB1.0 ?.
	void setEntityB(hkEntity* entityB);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkEntity* getEntityB();

protected:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void _referenceBodies();

	hkEntity* m_entityA;  // Name src: OR PDB
	hkEntity* m_entityB;  // Name src: OR PDB
};

HK_COMPILE_TIME_ASSERT(sizeof(hkBinaryAction) == 0x20);

/* .inl part: needs the full hkEntity */
#include <hkdynamics/entity/hkEntity.h>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBinaryAction::_referenceBodies()
{
	if (m_entityA) m_entityA->addReference();
	if (m_entityB) m_entityB->addReference();
}

#include <hkdynamics/action/hkBinaryAction.inl>

#endif

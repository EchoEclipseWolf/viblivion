// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/action/hkUnaryAction.h).
#ifndef HK_DYNAMICS2_UNARY_ACTION_H
#define HK_DYNAMICS2_UNARY_ACTION_H

#include <hkdynamics/action/hkAction.h>

class hkEntity;
class hkRigidBody;

// Type location src: TDU PDB.
class hkUnaryAction : public hkAction
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkUnaryAction;
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008F5750 XB1.2.1 0x82811758 PC1.2 0x0074D970 PC1.1 0x007DC5A0 PC1.0 0x007DC550 XB1.0 ?.
	hkUnaryAction(hkEntity* entity = HK_NULL, hkUint32 userData = 0);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkUnaryAction(hkFinishLoadedObjectFlag flag) : hkAction(flag) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008F57B0 XB1.2.1 ? PC1.2 0x0074D9B0 PC1.1 0x007DC600 PC1.0 0x007DC590 XB1.0 ?.
	virtual ~hkUnaryAction();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008F5830 XB1.2.1 0x82811818 PC1.2 0x0074DA30 PC1.1 0x007DC680 PC1.0 0x007DC610 XB1.0 ?.
	virtual void getEntities(hkArray<hkEntity*>& entitiesOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008F5790 XB1.2.1 0x82870CC0 PC1.2 0x0073FDA0 PC1.1 0x007DC5E0 PC1.0 0x007B50F0 XB1.0 ?.
	virtual void entityRemovedCallback(hkEntity* entity);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7BD0 XB1.2.1 0x82870CD8 PC1.2 0x0073FDC0 PC1.1 0x007B51C0 PC1.0 0x007B5110 XB1.0 ?.
	void setEntity(hkEntity* entity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkEntity* getEntity();

protected:
	hkEntity* m_entity;  // Name src: OR PDB
};


HK_COMPILE_TIME_ASSERT(sizeof(hkUnaryAction) == 0x1C);

#include <hkdynamics/action/hkUnaryAction.inl>

#endif

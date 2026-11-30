// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRefObject.h).
#ifndef BSHAVOK_BHKREFOBJECT_H
#define BSHAVOK_BHKREFOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkbase/baseobject/hkReferencedObject.h>
#include "Types.h"

#include "BSHavok/bhkRefObject.h"
#include "Types.h"

class NiNode;
class hkVector4;
class bhkWorld;
class NiAVObject;
class NiNode;
class NiPoint3;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

class hkReferencedObject;

class hkWorldObject;
class bhkCharacterProxy;
class bhkShape;
class bhkWorldObject;
class hkNiTriStripsData;
class bhkNiTriStripsShape;
class bhkShapePhantom;
// Type location src: OR PDB.
// CLASS bhkRefObject. Name src: EXE
class bhkRefObject : public NiObject
{
	friend class Actor;
	friend class ArrowProjectile;
	friend class bhkCharacterListenerArrow;
	friend class bhkCharacterListenerSpell;
	friend class BSTreeNode;
	friend class CameraCaster;
	friend class DecalCaster;
	friend class HitCaster;
	friend class MagicBoltProjectile;
	friend class MiddleHighProcess;
	friend class NiTreeCtrl;
	friend class PlayerCharacter;
	friend class RagDollData;
	friend class SummonCreatureEffect;
	friend class TESHavokUtilities;
	friend class TESObjectREFR;
	friend class TESWaterListener;
	friend class ViewCaster;
	friend class WeaponObject;
	friend class bhkBlendCollisionObject;
	friend class bhkBlendController;
	friend class bhkCharacterController;
	friend class bhkSPCollisionObject;
	friend class bhkTelekinesisListener;
	friend class bhkWorld;
	friend class hkAvoidBox;
	friend class hkConstraintCinfo;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkReferencedObject* operator*() { return (hkReferencedObject*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetReferenceCount() const { return *(short*)&phkObject->m_referenceCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0089D3F0 XB1.2.1 0x827AA5D0 PC1.2 0x006F5840 PC1.1 0x0072AA30 PC1.0 0x0072ACE0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x0089D3D0 XB1.2.1 0x82798B10 PC1.2 0x006F5820 PC1.1 0x0072AA10 PC1.0 0x0072ACC0 XB1.0 ?.
    bhkRefObject();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D510 XB1.2.1 0x827AA718 PC1.2 0x006F5960 PC1.1 0x0072AB40 PC1.0 0x0072ADF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D400 XB1.2.1 0x827AA560 PC1.2 0x006F5850 PC1.1 0x0072AA40 PC1.0 0x0072ACF0 XB1.0 ?.
    virtual void SethkObject(hkReferencedObject* aphkObject);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D430 XB1.2.1 0x827AA5E0 PC1.2 0x006F5880 PC1.1 0x0072AA70 PC1.0 0x0072AD20 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // FUNCTION PC1.2.1 0x0089D470 XB1.2.1 0x827AA648 PC1.2 0x006F58C0 PC1.1 0x0072AAB0 PC1.0 0x0072AD60 XB1.0 ?.
    virtual ~bhkRefObject();

protected:
    // Name src: inferred
    hkReferencedObject* phkObject; // 0x08. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkReferencedObject* GethkObject() const { return phkObject; }
	friend hkWorldObject* GetProxyBody(bhkCharacterProxy* apProxy);
	friend bhkShape* GetCollidableShapeWrapper(bhkWorldObject* apObject);
	friend bhkShape* bhkWorldObjectShape(bhkWorldObject* apThis);
	friend UInt32 GetPhantomFilterInfo(bhkShapePhantom* apObject);
};

#endif

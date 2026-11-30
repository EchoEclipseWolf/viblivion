// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h).
#ifndef HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERSTATEMANAGER_H
#define HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERSTATEMANAGER_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
class hkCharacterState;

// Type location src: OR PDB.
class hkCharacterStateManager : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CHARACTER)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA090 XB1.2.1 ? PC1.2 0x00712420 PC1.1 0x0076FEA0 PC1.0 0x00770160 XB1.0 ?.
    hkCharacterStateManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA120 XB1.2.1 ? PC1.2 0x007124B0 PC1.1 0x0076FF30 PC1.0 0x007701F0 XB1.0 ?.
    void registerState(hkCharacterState*,hkCharacterStateType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA170 XB1.2.1 0x827CA0A8 PC1.2 0x00712500 PC1.1 F0x00771EF0 PC1.0 F0x00772180 XB1.0 ?.
    hkCharacterState* getState(hkCharacterStateType) const;
    // FUNCTION PC1.2.1 0x008BA180 XB1.2.1 0x827CA0B8 PC1.2 0x00712510 PC1.1 0x0076FF80 PC1.0 0x00770240 XB1.0 ?.
    virtual ~hkCharacterStateManager();
private:
    hkCharacterState* m_registeredState[11];  // 08. Name src: OR PDB
};

#endif

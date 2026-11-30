// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/hkCharacterState.h).
#ifndef HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERSTATE_H
#define HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERSTATE_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCharacterContext;
struct hkCharacterInput;
struct hkCharacterOutput;
// Type location src: inferred.
enum hkCharacterStateType { HK_CHARACTER_ON_GROUND = 0, HK_CHARACTER_JUMPING = 1, HK_CHARACTER_IN_AIR = 2, HK_CHARACTER_CLIMBING = 3, HK_CHARACTER_FLYING = 4, HK_CHARACTER_USER_STATE_0 = 5, HK_CHARACTER_USER_STATE_1 = 6, HK_CHARACTER_USER_STATE_2 = 7, HK_CHARACTER_USER_STATE_3 = 8, HK_CHARACTER_USER_STATE_4 = 9, HK_CHARACTER_USER_STATE_5 = 10, HK_CHARACTER_MAX_STATE_ID = 11 };

// Type location src: OR PDB.
class hkCharacterState : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CHARACTER)
    hkCharacterState(hkCharacterState*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCharacterState() {}
    virtual hkCharacterStateType getType() const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void enterState(hkCharacterContext&,hkCharacterStateType,const hkCharacterInput&,hkCharacterOutput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void leaveState(hkCharacterContext&,hkCharacterStateType,const hkCharacterInput&,hkCharacterOutput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void update(hkCharacterContext&,const hkCharacterInput&,hkCharacterOutput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkCharacterState() {}
};

#endif

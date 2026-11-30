// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/hkCharacterContext.h).
#ifndef HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERCONTEXT_H
#define HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_HKCHARACTERCONTEXT_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
class hkCharacterStateManager;

// Character state machine input / output. Name, members and order src: OR PDB.
// Type location src: inferred.
struct hkCharacterInput
{
    hkReal m_inputLR;               // +0x00. Name src: OR PDB
    hkReal m_inputUD;               // +0x04. Name src: OR PDB
    hkBool m_wantJump;              // +0x08. Name src: OR PDB
    hkVector4 m_up;                 // +0x10. Name src: OR PDB
    hkVector4 m_forward;            // +0x20. Name src: OR PDB
    hkBool m_atLadder;              // +0x30. Name src: OR PDB
    hkBool m_isSupported;           // +0x31. Name src: OR PDB
    hkVector4 m_surfaceNormal;      // +0x40. Name src: OR PDB
    hkVector4 m_surfaceVelocity;    // +0x50. Name src: OR PDB
    hkStepInfo m_stepInfo;          // +0x60. Name src: OR PDB
    hkVector4 m_position;           // +0x70. Name src: OR PDB
    hkVector4 m_velocity;           // +0x80. Name src: OR PDB
    hkVector4 m_characterGravity;   // +0x90. Name src: OR PDB
    void* m_userData;               // +0xA0. Name src: OR PDB
};

// Type location src: inferred.
struct hkCharacterOutput
{
    hkVector4 m_velocity;           // +0x00. Name src: OR PDB
};

// Type location src: OR PDB.
class hkCharacterContext : public hkReferencedObject
{
	friend class MiddleHighProcess;
	friend class bhkCharacterStateJumping;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CHARACTER)
    // FUNCTION PC1.2.1 0x0088D310 XB1.2.1 ? PC1.2 0x006E5750 PC1.1 0x006F7E80 PC1.0 0x006F8030 XB1.0 ?.
    hkCharacterContext(const hkCharacterStateManager*,hkCharacterStateType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    hkCharacterStateType getState() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D380 XB1.2.1 ? PC1.2 0x006E57B0 PC1.1 0x006F7EE0 PC1.0 0x006F8090 XB1.0 ?.
    virtual ~hkCharacterContext();
protected:
    const hkCharacterStateManager* m_stateManager;  // 08. Name src: OR PDB
    hkCharacterStateType m_currentState;  // 0C. Name src: OR PDB
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateJumping.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateJumping.h"
#include "BSHavok/bhkWorld.h"
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include <math.h>
#include "Types.h"

// FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CFA40 XB1.2.1 ? PC1.2 0x00727D30 PC1.1 0x007A3920 PC1.0 0x007A3A50 XB1.0 ?.
bhkCharacterStateJumping::bhkCharacterStateJumping()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
hkCharacterStateType bhkCharacterStateJumping::getType() const
{
    return HK_CHARACTER_JUMPING;
}

// Starts a jump: launches the character against the world vector.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CFA80 XB1.2.1 0x827E5990 PC1.2 0x00727D40 PC1.1 0x007A3930 PC1.0 0x007A3A60 XB1.0 ?.
void bhkCharacterStateJumping::Update(bhkCharacterController& arInput)
{
    UInt32 uiState = arInput.eWantState;
    if (uiState != 0xB && (uiState == 0 || uiState == 3))
    {
        arInput.UpdateState();
        return;
    }
    arInput.SetFlag(0x2000, true);
    arInput.GethkWorld()->markForRead();
    hkVector4 impulse = arInput.GethkWorld()->getGravity();
    arInput.GethkWorld()->unmarkForRead();
    float fHeight = fabsf(arInput.fJumpHeight);
    impulse.mul4(arInput.fGravity);
    float fLength = impulse.normalizeWithLength3();
    float fSpeed = sqrtf(2.0f * fLength * fHeight);
    impulse.mul4(-fSpeed);
    hkCharacterProxy* pProxy = (hkCharacterProxy*)arInput.GethkObject();
    hkVector4 curVelocity = pProxy ? pProxy->getLinearVelocity() : hkVector4::getZero();
    curVelocity(2) = 0.0f;
    impulse.add4(curVelocity);
    arInput.OutVelocity = impulse;
    arInput.eWantState = HK_CHARACTER_IN_AIR;
    arInput.UpdateState();
    arInput.ClearFlag(bhkCharacterController::SUPPORT);
    arInput.ClearFlag(bhkCharacterController::ON_ELEVATOR);
    const hkCharacterStateManager* pManager = arInput.m_stateManager;
    ((bhkCharacterState*)pManager->getState(arInput.m_currentState))->Update(arInput);
}

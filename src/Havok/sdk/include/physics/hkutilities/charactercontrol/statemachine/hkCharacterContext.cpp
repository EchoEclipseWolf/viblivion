// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/hkCharacterContext.h).

#include <hkutilities/charactercontrol/statemachine/hkCharacterContext.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>

// FUNCTION PC1.2.1 0x0088D310 XB1.2.1 ? PC1.2 0x006E5750 PC1.1 0x006F7E80 PC1.0 0x006F8030 XB1.0 ?.
hkCharacterContext::hkCharacterContext(const hkCharacterStateManager* manager, hkCharacterStateType initialState)
	: m_stateManager(manager), m_currentState(initialState)
{
	m_stateManager->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088D380 XB1.2.1 ? PC1.2 0x006E57B0 PC1.1 0x006F7EE0 PC1.0 0x006F8090 XB1.0 ?.
// FUNCTION PC1.2.1 0x0088D340 XB1.2.1 ? PC1.2 0x006E5780 PC1.1 0x006F7EB0 PC1.0 0x006F8060 XB1.0 ?.
hkCharacterContext::~hkCharacterContext()
{
	m_stateManager->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
hkCharacterStateType hkCharacterContext::getState() const
{
    return m_currentState;
}

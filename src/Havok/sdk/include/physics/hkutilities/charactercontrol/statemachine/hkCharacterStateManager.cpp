// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h).

#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA090 XB1.2.1 ? PC1.2 0x00712420 PC1.1 0x0076FEA0 PC1.0 0x00770160 XB1.0 ?.
hkCharacterStateManager::hkCharacterStateManager()
{
	for (int i = 0; i < HK_CHARACTER_MAX_STATE_ID; i++)
	{
		m_registeredState[i] = HK_NULL;
	}
}

// FUNCTION PC1.2.1 0x008BA180 XB1.2.1 0x827CA0B8 PC1.2 0x00712510 PC1.1 0x0076FF80 PC1.0 0x00770240 XB1.0 ?.
// FUNCTION PC1.2.1 0x008BA0D0 XB1.2.1 0x827C9F98 PC1.2 0x00712460 PC1.1 0x0076FEE0 PC1.0 0x007701A0 XB1.0 ?.
hkCharacterStateManager::~hkCharacterStateManager()
{
	for (int i = 0; i < HK_CHARACTER_MAX_STATE_ID; i++)
	{
		if (m_registeredState[i] != HK_NULL)
		{
			m_registeredState[i]->removeReference();
			m_registeredState[i] = HK_NULL;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA120 XB1.2.1 ? PC1.2 0x007124B0 PC1.1 0x0076FF30 PC1.0 0x007701F0 XB1.0 ?.
void hkCharacterStateManager::registerState(hkCharacterState* state, hkCharacterStateType stateType)
{
	state->addReference();

	if (m_registeredState[stateType] != HK_NULL)
	{
		m_registeredState[stateType]->removeReference();
	}

	m_registeredState[stateType] = state;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA170 XB1.2.1 0x827CA0A8 PC1.2 0x00712500 PC1.1 F0x00771EF0 PC1.0 F0x00772180 XB1.0 ?.
hkCharacterState* hkCharacterStateManager::getState(hkCharacterStateType stateType) const
{
	return m_registeredState[stateType];
}

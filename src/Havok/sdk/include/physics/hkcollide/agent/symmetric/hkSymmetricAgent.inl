// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/symmetric/hkSymmetricAgent.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkSymmetricAgent<T>::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	hkLinearCastCollisionInput reversedInput = input;
	reversedInput.m_path.setNeg4(input.m_path);
	hkSymmetricAgentFlipCastCollector castForwarder(input.m_path, castCollector);
	if (startCollector)
	{
		hkSymmetricAgentFlipCastCollector startForwarder(input.m_path, *startCollector);
		T::linearCast(bodyB, bodyA, reversedInput, castForwarder, &startForwarder);
	}
	else
	{
		T::linearCast(bodyB, bodyA, reversedInput, castForwarder, 0);
	}
}

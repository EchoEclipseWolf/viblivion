// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/symmetric/hkSymmetricAgentLinearCast.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkSymmetricAgentLinearCast<T>::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	hkSymmetricAgentFlipBodyCollector flipCollector(collector);
	T::getPenetrations(bodyB, bodyA, input, flipCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkSymmetricAgentLinearCast<T>::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	hkSymmetricAgentFlipCollector flipCollector(collector);
	T::getClosestPoints(bodyB, bodyA, input, flipCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkSymmetricAgentLinearCast<T>::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	hkProcessCdPoint* point = result.m_firstFreeContactPoint;
	const float oldToi = result.m_toi;
	T::processCollision(bodyB, bodyA, input, result);
	for (; point < result.m_firstFreeContactPoint; ++point)
	{
		hkContactPoint& contact = point->m_contact;
		contact.getPosition().addMul4(contact.getDistanceSimdReal(), contact.getSeparatingNormal());
		contact.getSeparatingNormal().neg3();
	}
	if (oldToi != result.m_toi)
	{
		result.m_toiContactPoint.getSeparatingNormal().neg3();
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
template <typename T>
// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void hkSymmetricAgentLinearCast<T>::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
	T::updateShapeCollectionFilter(bodyB, bodyA, input);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HK_CALL hkSymmetricAgentLinearCast<T>::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	hkSymmetricAgentFlipBodyCollector flipCollector(collector);
	T::staticGetPenetrations(bodyB, bodyA, input, flipCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HK_CALL hkSymmetricAgentLinearCast<T>::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	hkSymmetricAgentFlipCollector flipCollector(collector);
	T::staticGetClosestPoints(bodyB, bodyA, input, flipCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HK_CALL hkSymmetricAgentLinearCast<T>::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	hkLinearCastCollisionInput flippedInput = input;
	flippedInput.m_path.setNeg4(input.m_path);
	hkSymmetricAgentFlipCastCollector flip(input.m_path, collector);
	if (startCollector)
	{
		hkSymmetricAgentFlipCastCollector startFlip(input.m_path, *startCollector);
		T::staticLinearCast(bodyB, bodyA, flippedInput, flip, &startFlip);
	}
	else
	{
		T::staticLinearCast(bodyB, bodyA, flippedInput, flip, 0);
	}
}

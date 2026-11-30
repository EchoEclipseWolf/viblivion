// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFakeRigidBodyDeactivator.obj).
#include <hkdynamics/entity/hkFakeRigidBodyDeactivator.h>
#include <hkdynamics/entity/hkSpatialRigidBodyDeactivator.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E9FE0 XB1.2.1 ? PC1.2 F0x007414A0 PC1.1 F0x007D0A80 PC1.0 F0x007D0A40 XB1.0 ?.
// FUNCTION PC1.2.1 0x008E9FD0 XB1.2.1 ? PC1.2 0x00742250 PC1.1 0x007D0A70 PC1.0 0x007D0A30 XB1.0 ?.
hkBool hkFakeRigidBodyDeactivator::shouldDeactivateHighFrequency(const hkEntity* entity)
{
    hkBool result(false);
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkEntityDeactivator::hkEntityDeactivator() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBodyDeactivator::hkRigidBodyDeactivator() {}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkFakeRigidBodyDeactivator::hkFakeRigidBodyDeactivator() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkEntityDeactivator::~hkEntityDeactivator() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBodyDeactivator::~hkRigidBodyDeactivator() {}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12E80 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 F0x009ED8E0 PC1.0 F0x009DC290 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A27B90 XB1.2.1 ? PC1.2 0x00A26660 PC1.1 0x009FA9F0 PC1.0 0x009E9380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2FD60 XB1.2.1 0x82A516DC PC1.2 0x00B25B70 PC1.1 0x00AE6C90 PC1.0 0x00AD1680 XB1.0 ? hkFakeRigidBodyDeactivator::m_fakeRigidBodyDeactivator. Name src: TDU PDB
hkFakeRigidBodyDeactivator hkFakeRigidBodyDeactivator::m_fakeRigidBodyDeactivator;

// FUNCTION PC1.2.1 0x008E9FE0 XB1.2.1 ? PC1.2 0x007414A0 PC1.1 0x007D0A80 PC1.0 0x007D0A40 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E90A0 XB1.2.1 ? PC1.2 0x00741280 PC1.1 0x007B6800 PC1.0 0x007B6750 XB1.0 ?.
hkSpatialRigidBodyDeactivator::hkSpatialRigidBodyDeactivator()
{
    m_radiusSqrd = -1.0f;
    m_minHighFrequencyTranslation = fHighFreqTrans;
    m_minHighFrequencyRotation = fHighFreqRot;
    m_minLowFrequencyTranslation = fLowFreqTrans;
    m_minLowFrequencyRotation = fLowFreqRot;
    m_highFrequencySample.m_refPosition.setAll(HK_REAL_MAX);
    m_lowFrequencySample.m_refPosition.setAll(HK_REAL_MAX);
    m_highFrequencySample.m_refRotation.setIdentity();
    m_lowFrequencySample.m_refRotation.setIdentity();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008E9FD0 XB1.2.1 ? PC1.2 F0x00742250 PC1.1 F0x007D0A70 PC1.0 F0x007D0A30 XB1.0 ?.
hkBool hkFakeRigidBodyDeactivator::shouldDeactivateLowFrequency(const hkEntity* entity)
{
    hkBool result(false);
    return result;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
hkRigidBodyDeactivator::DeactivatorType hkFakeRigidBodyDeactivator::getRigidBodyDeactivatorType() const
{
    return DEACTIVATOR_NEVER;
}

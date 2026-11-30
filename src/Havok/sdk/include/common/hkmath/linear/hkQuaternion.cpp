// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkquaternion.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkVector4.h>

// GLOBAL PC1.2.1 0x00B2F080 XB1.2.1 0x82AEC480 PC1.2 0x00B24E90 PC1.1 0x00AE68E0 PC1.0 0x00AD12D0 XB1.0 ?. Name src: OR PDB
extern const hkQuaternion hkQuaternionIdentity(0.0f, 0.0f, 0.0f, 1.0f);


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1B00 XB1.2.1 0x827BEC88 PC1.2 0x00709F40 PC1.1 0x007592F0 PC1.0 0x007592F0 XB1.0 ?.
void hkQuaternion::setAxisAngle(const hkVector4& axis, hkReal angle)
{
	const hkReal halfAngle = 0.5f * angle;
	m_vec.setMul4(hkMath::sin(halfAngle), axis);
	m_vec(3) = hkMath::cos(halfAngle);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1C60 XB1.2.1 0x827BEEA8 PC1.2 0x0070A0A0 PC1.1 0x00759450 PC1.0 0x00759450 XB1.0 ?.
void hkQuaternion::setSlerp(const hkQuaternion& q0, const hkQuaternion& q1, hkReal t)
{
	hkReal cosTheta = q0.m_vec.dot4(q1.m_vec);
	hkReal signOfT1 = 1.0f;
	if (cosTheta < 0.0f)
	{
		cosTheta = -cosTheta;
		signOfT1 = -1.0f;
	}
	if (cosTheta < 1.0f - 1.0e-3f)
	{
		hkReal theta = hkMath::acos(cosTheta);
		hkReal iSinTheta = hkMath::sqrtInverse(1.0f - cosTheta * cosTheta);
		hkReal tTheta = t * theta;
		hkReal t0 = hkMath::sin(theta - tTheta) * iSinTheta;
		hkReal t1 = hkMath::sin(tTheta) * iSinTheta;
		m_vec.setMul4(t0, q0.m_vec);
		m_vec.addMul4(t1 * signOfT1, q1.m_vec);
	}
	else
	{
		hkReal t0 = 1.0f - t;
		hkReal t1 = t;
		m_vec.setMul4(t0, q0.m_vec);
		m_vec.addMul4(t1 * signOfT1, q1.m_vec);
	}
	m_vec.normalize4();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1B40 XB1.2.1 0x827BED10 PC1.2 0x00709F80 PC1.1 0x00759330 PC1.0 0x00759330 XB1.0 ?.
void hkQuaternion::set(const hkRotation& r)
{
	const hkReal trace = r(0, 0) + r(1, 1) + r(2, 2);
	if (trace > 0.0f)
	{
		const hkReal s = static_cast<hkReal>(::sqrt(trace + 1.0f));
		const hkReal t = 0.5f / s;
		m_vec(0) = (r(2, 1) - r(1, 2)) * t;
		m_vec(1) = (r(0, 2) - r(2, 0)) * t;
		m_vec(2) = (r(1, 0) - r(0, 1)) * t;
		m_vec(3) = 0.5f * s;
	}
	else
	{
		const int next[3] = { 1, 2, 0 };
		int i = 0;
		if (r(1, 1) > r(0, 0))
		{
			i = 1;
		}
		if (r(2, 2) > r(i, i))
		{
			i = 2;
		}
		const int j = next[i];
		const int k = next[j];
		const hkReal s = static_cast<hkReal>(::sqrt(r(i, i) - (r(j, j) + r(k, k)) + 1.0f));
		const hkReal t = 0.5f / s;
		m_vec(i) = 0.5f * s;
		m_vec(3) = (r(k, j) - r(j, k)) * t;
		m_vec(j) = (r(i, j) + r(j, i)) * t;
		m_vec(k) = (r(i, k) + r(k, i)) * t;
	}
}


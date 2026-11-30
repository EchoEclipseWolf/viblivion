// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkconstraintsolver/simplex/hksimplexsolver.h).
// The character-proxy simplex solver.

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/hkBase.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkmath/hkMath.h>

// Solver scratch state.
// Type location src: inferred.
struct hkSimplexSolverSupportPlane
{
	int m_index;  // Name src: inferred
	const hkSurfaceConstraintInfo* m_constraint;  // Name src: inferred
	hkSurfaceConstraintInteraction* m_interaction;  // Name src: inferred
};

// Type location src: inferred.
struct hkSimplexSolverInfo
{
	hkSimplexSolverSupportPlane m_supportPlanes[4];  // +0x00. Name src: FNV PDB
	int m_numSupportPlanes;  // +0x30. Name src: FNV PDB
	hkReal m_currentTime;  // +0x34. Name src: FNV PDB
	const hkSimplexSolverInput* m_input;  // +0x38. Name src: FNV PDB
	hkSimplexSolverOutput* m_output;  // +0x3C. Name src: FNV PDB

	// Name src: FNV PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSurfaceConstraintInteraction& getOutput(const hkSurfaceConstraintInfo* c) { return m_output->m_planeInteractions[c - m_input->m_constraints]; }
};

/* plane[0] = normal, plane[1] = a point on the plane: true when the point lies more than 1mm behind it */
// Name src: inferred.
// FUNCTION PC1.2.1 0x008EB910 XB1.2.1 ? PC1.2 0x00743B20 PC1.1 0x007D2380 PC1.0 0x007D2340 XB1.0 ?.
static hkBool hkSimplexSolver_isBehindPlane(const hkVector4* plane, const hkVector4& point)
{
	hkVector4 d; d.setSub4(point, plane[1]);
	hkReal r = d.dot3(plane[0]);
	if (r >= -0.001f) return false;
	return true;
}

/* orders the support planes by priority, then by surface speed */
// Name src: inferred.
// FUNCTION PC1.2.1 0x008EB7E0 XB1.2.1 0x82805690 PC1.2 0x007439F0 PC1.1 0x007D2250 PC1.0 0x007D2210 XB1.0 ?.
static void hkSimplexSolver_sortSupportPlanes(hkSimplexSolverInfo& info)
{
	for (int i = 0; i < info.m_numSupportPlanes - 1; i++)
	{
		for (int j = i + 1; j < info.m_numSupportPlanes; j++)
		{
			hkSimplexSolverSupportPlane* a = &info.m_supportPlanes[i];
			hkSimplexSolverSupportPlane* b = &info.m_supportPlanes[j];
			if (a->m_constraint->m_priority < b->m_constraint->m_priority) continue;
			if (a->m_constraint->m_priority == b->m_constraint->m_priority)
			{
				hkReal la = a->m_constraint->m_velocity.lengthSquared3();
				hkReal lb = b->m_constraint->m_velocity.lengthSquared3();
				if (la < lb) continue;
			}
			hkSimplexSolverSupportPlane t = *a;
			*a = *b;
			*b = t;
		}
	}
}

/* one plane: removes the velocity into the plane and applies static / dynamic friction */
// Name src: inferred.
// FUNCTION PC1.2.1 0x008EB970 XB1.2.1 ? PC1.2 0x00743B80 PC1.1 0x007D23E0 PC1.0 0x007D23A0 XB1.0 ?.
static void hkSimplexSolver_solve1d(const hkSurfaceConstraintInfo* c, hkSimplexSolverInfo& info, const hkVector4& velIn, hkVector4& velOut)
{
	const hkVector4& plane = c->m_plane;
	const hkReal staticFriction = c->m_staticFriction;
	const hkReal dynamicFriction = c->m_dynamicFriction;
	hkVector4 rel; rel.setSub4(velIn, c->m_velocity);
	const hkReal d = rel.dot3(plane);
	const hkReal len2 = rel.lengthSquared3();
	hkVector4 perp; perp.setAddMul4(rel, plane, hkSimdReal(-d));
	const hkReal d2 = d * d;
	const hkSimplexSolverInput* input = info.m_input;
	hkReal extra = (hkReal(perp.dot3(input->m_upVector)) > 0.0f) ? c->m_extraUpStaticFriction : c->m_extraDownStaticFriction;
	if (extra > 0.0f)
	{
		hkVector4 side; side.setCross(input->m_upVector, plane);
		hkReal sideLen2 = side.lengthSquared3();
		hkReal s = 0.0f;
		if (sideLen2 > 1.192092896e-07f)
		{
			side.setMul4(hkSimdReal(1.0f / hkMath::sqrt(sideLen2)), side);
			s = perp.dot3(side);
			if (d2 * (staticFriction * staticFriction) >= s * s)
			{
				perp.setAddMul4(perp, side, hkSimdReal(-s));
				s = 0.0f;
			}
		}
		hkReal limit = (extra + staticFriction) * (extra + staticFriction) * d2;
		if (limit >= (len2 - s * s) - d2)
		{
			if (s == 0.0f)
			{
				velOut = c->m_velocity;
				return;
			}
			perp.setMul4(hkSimdReal(s), side);
		}
	}
	else
	{
		if (len2 <= (staticFriction * staticFriction + 1.0f) * d2)
		{
			velOut = c->m_velocity;
			return;
		}
	}
	if (dynamicFriction < 1.0f)
	{
		hkReal p2 = perp.lengthSquared3();
		if (p2 >= 1.192092896e-07f && len2 * 0.001f < p2)
		{
			hkReal f = (1.0f - dynamicFriction) * hkMath::sqrt(len2 / p2) + dynamicFriction;
			perp.setMul4(hkSimdReal(f), perp);
			perp.setAddMul4(perp, plane, hkSimdReal(-hkReal(plane.dot3(perp))));
		}
	}
	velOut.setAdd4(perp, c->m_velocity);
}

/* two planes: slides along their intersection line */
// Name src: inferred.
// FUNCTION PC1.2.1 0x008EBCD0 XB1.2.1 0x82805A00 PC1.2 0x00743EE0 PC1.1 0x007D2740 PC1.0 0x007D2700 XB1.0 ?.
static void hkSimplexSolver_solve2d(const hkSurfaceConstraintInfo* a, const hkSurfaceConstraintInfo* b, hkSimplexSolverInfo& info, const hkVector4& velIn, hkVector4& velOut)
{
	hkVector4 axis; axis.setCross(a->m_plane, b->m_plane);
	hkReal axisLen2 = axis.lengthSquared3();
	if (axisLen2 <= 1.192092896e-07f)
	{
		goto failure;
	}
	{
	hkReal invLen = 1.0f / hkMath::sqrt(axisLen2);
	hkVector4 n; n.setMul4(hkSimdReal(invLen), axis);
	hkMatrix3 m;
	m.getColumn(0) = axis;
	m.getColumn(1).setCross(b->m_plane, n);
	m.getColumn(2).setCross(n, a->m_plane);
	const hkReal dotB = b->m_plane.dot3(b->m_velocity);
	const hkReal dotA = a->m_plane.dot3(a->m_velocity);
	hkVector4 sumVel; sumVel.setAdd4(a->m_velocity, b->m_velocity);
	hkVector4 v; v.set(hkReal(n.dot3(sumVel)) * 0.5f, dotA, dotB);
	hkVector4 sol; sol._setMul3(m, v);
	sol.mul4(hkSimdReal(invLen));
	const hkSimplexSolverInput* input = info.m_input;
	hkVector4 absSol; absSol.setAbs4(sol);
	if ((absSol.compareLessThan4(input->m_maxSurfaceVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) != HK_VECTOR3_COMPARE_MASK_XYZ)
	{
		goto failure;
	}
	hkVector4 diff; diff.setSub4(velIn, sol);
	hkReal len2 = diff.lengthSquared3();
	hkReal upDot = input->m_upVector.dot3(n);
	hkReal d = diff.dot3(n);
	hkReal dynamicFriction = (a->m_dynamicFriction + b->m_dynamicFriction) * 0.5f;
	hkReal staticFriction = (a->m_staticFriction + b->m_staticFriction + ((d * upDot > 0.0f) ? a->m_extraUpStaticFriction + b->m_extraUpStaticFriction : a->m_extraDownStaticFriction + b->m_extraDownStaticFriction) * upDot) * 0.5f;
	hkReal d2 = d * d;
	if ((len2 - d2) * (staticFriction * staticFriction) >= d2)
	{
		velOut = sol;
		return;
	}
	if (dynamicFriction < 1.0f && len2 * 0.001f < d2)
	{
		d = ((1.0f - dynamicFriction) * hkMath::sqrt(len2) * hkMath::fabs(1.0f / d) + dynamicFriction) * d;
	}
	velOut.setAddMul4(sol, n, hkSimdReal(d));
	return;
	}
failure:
	hkSimplexSolver_sortSupportPlanes(info);
	info.getOutput(a).m_status = hkSurfaceConstraintInteraction::HK_STATUS_2D_FAILURE;
	info.getOutput(b).m_status = hkSurfaceConstraintInteraction::HK_STATUS_2D_FAILURE;
	if (a->m_priority > b->m_priority)
	{
		hkSimplexSolver_solve1d(b, info, velOut, velOut);
		hkSimplexSolver_solve1d(a, info, velIn, velOut);
		return;
	}
	hkSimplexSolver_solve1d(a, info, velIn, velOut);
	hkSimplexSolver_solve1d(b, info, velOut, velOut);

}

/* three planes: the velocity of their common point, falling back to pairs */
// Name src: inferred; param order/int per Godfather hkSimplexSolverSolve3d.
// FUNCTION PC1.2.1 0x008EC0A0 XB1.2.1 0x82805DC8 PC1.2 0x007442B0 PC1.1 0x007D2B10 PC1.0 0x007D2AD0 XB1.0 ?.
static void hkSimplexSolver_solve3d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo* a, const hkSurfaceConstraintInfo* b, const hkSurfaceConstraintInfo* c, int allowSort, const hkVector4& velIn, hkVector4& velOut)
{
	hkMatrix3 m;
	m.getColumn(0).setCross(b->m_plane, c->m_plane);
	m.getColumn(1).setCross(c->m_plane, a->m_plane);
	m.getColumn(2).setCross(a->m_plane, b->m_plane);
	const hkVector4& bc = m.getColumn(0);
	const hkVector4& ca = m.getColumn(1);
	const hkVector4& ab = m.getColumn(2);
	hkReal det = bc.dot3(a->m_plane);
	hkVector4 sol;
	bool ok = false;
	if (!(hkMath::fabs(det) < 1.192092896e-07f))
	{
		hkReal inv = 1.0f / det;
		hkReal dotC = c->m_plane.dot3(c->m_velocity);
		hkReal dotB = b->m_plane.dot3(b->m_velocity);
		hkReal dotA = a->m_plane.dot3(a->m_velocity);
		hkVector4 dots; dots.set(dotA, dotB, dotC, 0.0f);
		sol._setMul3(m, dots);
		sol.setMul4(hkSimdReal(inv), sol);
		hkVector4 absSol; absSol.setAbs4(sol);
		if ((absSol.compareLessThan4(info.m_input->m_maxSurfaceVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
		{
			ok = true;
		}
	}
	if (!ok)
	{
	if (allowSort)
	{
		hkSimplexSolver_sortSupportPlanes(info);
		a = info.m_supportPlanes[0].m_constraint;
		c = info.m_supportPlanes[2].m_constraint;
		b = info.m_supportPlanes[1].m_constraint;
	}
	info.getOutput(a).m_status = hkSurfaceConstraintInteraction::HK_STATUS_3D_FAILURE;
	info.getOutput(b).m_status = hkSurfaceConstraintInteraction::HK_STATUS_3D_FAILURE;
	info.getOutput(c).m_status = hkSurfaceConstraintInteraction::HK_STATUS_3D_FAILURE;
	int n = info.m_numSupportPlanes;
	hkSimplexSolver_solve2d(a, b, info, velIn, velOut);
	if (n == info.m_numSupportPlanes) hkSimplexSolver_solve2d(a, c, info, velOut, velOut);
	if (n == info.m_numSupportPlanes) hkSimplexSolver_solve2d(b, c, info, velOut, velOut);
	}
	else velOut = sol;
}


/* reduces the active support planes until the output velocity moves away from all of them */
// Name src: inferred.
// FUNCTION PC1.2.1 0x008EC340 XB1.2.1 0x828060B0 PC1.2 0x00744550 PC1.1 0x007D2DB0 PC1.0 0x007D2D70 XB1.0 ?.
static void hkSimplexSolver_examineActivePlanes(hkSimplexSolverInfo& info)
{
	hkSimplexSolverSupportPlane* sp = info.m_supportPlanes;
	for (;;)
	{
		switch (info.m_numSupportPlanes)
		{
		case 1:
			hkSimplexSolver_solve1d(sp[0].m_constraint, info, info.m_input->m_velocity, info.m_output->m_velocity);
			return;
		case 2:
		{
			hkVector4 vel;
			hkSimplexSolver_solve1d(sp[1].m_constraint, info, info.m_input->m_velocity, vel);
			const hkBool behind = hkSimplexSolver_isBehindPlane(&sp[0].m_constraint->m_plane, vel);
			if (!behind)
			{
				info.m_output->m_velocity = vel;
				sp[0] = sp[1];
				info.m_numSupportPlanes = 1;
				return;
			}
			hkSimplexSolver_solve2d(sp[0].m_constraint, sp[1].m_constraint, info, info.m_input->m_velocity, info.m_output->m_velocity);
			return;
		}
		case 3:
		{
			hkVector4 vel;
			hkSimplexSolver_solve1d(sp[2].m_constraint, info, info.m_input->m_velocity, vel);
			const hkBool behind0 = hkSimplexSolver_isBehindPlane(&sp[0].m_constraint->m_plane, vel);
			if (!behind0)
			{
				const hkBool behind1 = hkSimplexSolver_isBehindPlane(&sp[1].m_constraint->m_plane, vel);
				if (!behind1)
				{
					info.m_output->m_velocity = vel;
					sp[0] = sp[2];
					info.m_numSupportPlanes = 1;
					return;
				}
			}
			for (int i = 0; i < 2; i++)
			{
				if (info.m_numSupportPlanes < 3) break;
				hkVector4 vel2;
				hkSimplexSolver_solve2d(sp[i].m_constraint, sp[2].m_constraint, info, info.m_input->m_velocity, vel2);
				const hkBool behind = hkSimplexSolver_isBehindPlane(&sp[1 - i].m_constraint->m_plane, vel2);
				if (!behind)
				{
					sp[1 - i] = sp[1];
					sp[1] = sp[2];
					info.m_numSupportPlanes = 2;
					break;
				}
			}
			if (info.m_numSupportPlanes < 3) continue;
			hkSimplexSolver_solve3d(info, sp[0].m_constraint, sp[1].m_constraint, sp[2].m_constraint, true, info.m_input->m_velocity, info.m_output->m_velocity);
			return;
		}
		case 4:
		{
			hkSimplexSolver_sortSupportPlanes(info);
			int i;
			for (i = 0; i < 3; i++)
			{
				hkVector4 vel;
				hkSimplexSolver_solve3d(info, sp[(i + 1) % 3].m_constraint, sp[(i + 2) % 3].m_constraint, sp[3].m_constraint, false, info.m_input->m_velocity, vel);
				const hkBool behind = hkSimplexSolver_isBehindPlane(&sp[i].m_constraint->m_plane, vel);
				if (!behind)
				{
					sp[i] = sp[2];
					sp[2] = sp[3];
					info.m_numSupportPlanes = 3;
					i = 10;
				}
			}
			if (i >= 10) continue;

			hkVector4 vel = info.m_input->m_velocity;
			const hkSurfaceConstraintInfo* a = sp[0].m_constraint;
			const hkSurfaceConstraintInfo* b = sp[1].m_constraint;
			const hkSurfaceConstraintInfo* c = sp[2].m_constraint;
			const hkSurfaceConstraintInfo* d = sp[3].m_constraint;
			int n = info.m_numSupportPlanes;
			hkSimplexSolver_solve3d(info, a, b, c, false, vel, vel);
			if (n == info.m_numSupportPlanes) hkSimplexSolver_solve3d(info, a, b, d, false, vel, vel);
			if (n == info.m_numSupportPlanes) hkSimplexSolver_solve3d(info, a, c, d, false, vel, vel);
			if (n == info.m_numSupportPlanes) hkSimplexSolver_solve3d(info, b, c, d, false, vel, vel);
			info.m_output->m_velocity = vel;

			int maxStatus = 0;
			if (sp[0].m_interaction->m_status >= maxStatus) maxStatus = sp[0].m_interaction->m_status;
			if (maxStatus <= sp[1].m_interaction->m_status) maxStatus = sp[1].m_interaction->m_status;
			if (maxStatus <= sp[2].m_interaction->m_status) maxStatus = sp[2].m_interaction->m_status;
			if (maxStatus <= sp[3].m_interaction->m_status) maxStatus = sp[3].m_interaction->m_status;
			for (int k = 0; k < 4; k++)
			{
				if (maxStatus == sp[k].m_interaction->m_status)
				{
					sp[k] = sp[3];
					break;
				}
			}
			info.m_numSupportPlanes--;
			for (int j = 0; j < 3; j++)
			{
				sp[j].m_interaction->m_status = hkSurfaceConstraintInteraction::HK_STATUS_OK;
			}
			return;
		}
		default:
			return;
		}
	}
}

/* Name src: Havok 3. Moves the position through the
   constraint planes over the time step, adding each newly hit plane to the support set and re-solving the velocity. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EC790 XB1.2.1 0x82806690 PC1.2 0x007449A0 PC1.1 0x007D3200 PC1.0 0x007D31C0 XB1.0 ?.
extern "C" void HK_CALL hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output)
{
	hkSimplexSolverInfo info;
	info.m_numSupportPlanes = 0;
	info.m_currentTime = 0.0f;
	info.m_input = &input;
	info.m_output = &output;
	hkReal remaining = input.m_deltaTime;
	output.m_velocity = input.m_velocity;
	output.m_position = input.m_position;
	for (int i = 0; i < input.m_numConstraints; i++)
	{
		hkSurfaceConstraintInteraction& si = output.m_planeInteractions[i];
		si.m_stopped = false;
		si.m_touched = false;
		si.m_surfaceTime = 0.0f;
		si.m_penaltyDistance = 0.0f;
		si.m_status = hkSurfaceConstraintInteraction::HK_STATUS_OK;
	}
	while (remaining >= 0.0f)
	{
		int hit = -1;
		hkReal minTime = remaining;
		for (int i = 0; i < input.m_numConstraints; i++)
		{
			if (info.m_numSupportPlanes >= 1 && info.m_supportPlanes[0].m_index == i) continue;
			if (info.m_numSupportPlanes >= 2 && info.m_supportPlanes[1].m_index == i) continue;
			if (info.m_numSupportPlanes >= 3 && info.m_supportPlanes[2].m_index == i) continue;
			if (output.m_planeInteractions[i].m_status != hkSurfaceConstraintInteraction::HK_STATUS_OK) continue;
			const hkSurfaceConstraintInfo& c = input.m_constraints[i];
			hkVector4 relVel; relVel.setSub4(output.m_velocity, c.m_velocity);
			hkReal approach = -hkReal(relVel.dot3(c.m_plane));
			if (approach <= 0.0f) continue;
			hkVector4 planePos; planePos.setAddMul4(output.m_position, c.m_velocity, hkSimdReal(-info.m_currentTime));
			hkReal dist = c.m_plane.dot4xyz1(planePos);
			if (dist <= 1.192092896e-07f) dist = 0.0f;
			dist += info.m_output->m_planeInteractions[i].m_penaltyDistance;
			if (dist < approach * minTime)
			{
				minTime = dist / approach;
				hit = i;
			}
		}

		if (minTime > 1e-4f)
		{
			info.m_currentTime += minTime;
			remaining -= minTime;
			output.m_position.setAddMul4(output.m_position, output.m_velocity, hkSimdReal(minTime));
			for (int k = 0; k < info.m_numSupportPlanes; k++)
			{
				info.m_supportPlanes[k].m_interaction->m_surfaceTime += minTime;
				info.m_supportPlanes[k].m_interaction->m_touched = true;
			}
			output.m_deltaTime = info.m_currentTime;
			if (info.m_currentTime > info.m_input->m_minDeltaTime) return;
		}
		if (hit < 0)
		{
			output.m_deltaTime = input.m_deltaTime;
			return;
		}

		hkSimplexSolverSupportPlane& sp = info.m_supportPlanes[info.m_numSupportPlanes++];
		sp.m_constraint = &input.m_constraints[hit];
		sp.m_interaction = &output.m_planeInteractions[hit];
		sp.m_index = hit;
		hkReal pd = sp.m_interaction->m_penaltyDistance + 1.192092896e-07f;
		sp.m_interaction->m_penaltyDistance = pd + pd;
		hkSimplexSolver_examineActivePlanes(info);
	}
}

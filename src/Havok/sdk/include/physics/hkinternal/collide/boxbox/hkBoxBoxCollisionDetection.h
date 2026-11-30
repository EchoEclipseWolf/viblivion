// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkBoxBoxCollisionDetection.obj).
// The box-box separating-axis detector.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXCOLLISIONDETECTION_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXCOLLISIONDETECTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkmath/linear/hkTransform.h>
class hkCdBody;
class hkContactMgr;
struct hkProcessCollisionInput;
struct hkCollisionInput;
struct hkProcessCollisionOutput;

class hkBoxBoxManifold;
class hkFeatureContactPoint;
struct hkProcessCdPoint;
class hkContactPoint;

HK_CLASSALIGN16(class) hkBoxBoxCollisionDetection
{
public:
    // The per-feature work record.
    // Type location src: inferred.
    class hkFeaturePointCache
    {
    public:
        hkVector4 m_vertexA;  // +0x00 (in A). Name src: inferred
        hkVector4 m_vertexB;  // +0x10 (in B). Name src: inferred
        hkVector4 m_normalA;  // +0x20 (edge/edge normal in A). Name src: inferred
        hkReal m_normalSign;  // +0x30. Name src: inferred
        hkReal m_distance;  // +0x34. Name src: inferred
        int m_featureA;  // +0x38 (feature id of box A, written by the edge helpers). Name src: inferred
        int m_featureB;  // +0x3C. Name src: inferred
    };
    HK_FORCE_INLINE hkBoxBoxCollisionDetection(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput* env, hkContactMgr* mgr, hkProcessCollisionOutput* result, const hkTransform& aTb, const hkTransform& wTa, const hkVector4& radiusA, const hkTransform& wTb, const hkVector4& radiusB, hkReal tolerance);
    HK_FORCE_INLINE hkBoxBoxCollisionDetection(const struct hkAgent3ProcessInput& input, hkProcessCollisionOutput* result);
    void initWorkVariables() const;
    void calcManifold(hkBoxBoxManifold& manifold);
    hkBool calculateClosestPoint(hkContactPoint& cp) const;
    hkBool getPenetrations();
    int checkIntersection(const hkVector4& limit) const;
protected:
    void faceAVertexBValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const;
    void faceBVertexAValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const;
    HK_FORCE_INLINE hkResult addPoint(hkBoxBoxManifold& manifold, const hkFeaturePointCache& cache, hkFeatureContactPoint& fcp) const;
    void tryToAddPointFaceA(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, hkUint16 mask, hkReal distance) const;
    void tryToAddPointFaceB(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, hkUint16 mask, hkReal distance) const;
    void faceAVertexBValidationDataFromFeatureIndex(hkFeaturePointCache& cache, int face) const;
    void faceBVertexAValidationDataFromFeatureIndex(hkFeaturePointCache& cache, int face) const;
    void edgeEdgeValidationDataFromFeatureIndex(hkFeaturePointCache& cache) const;
    int findClosestPoint(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp, hkFeaturePointCache& cache) const;
    hkBool isValidEdgeEdge(hkFeaturePointCache& cache) const;  // Name src: Godfather map.
    void checkCompleteness(hkBoxBoxManifold& manifold, int planeMaskA, int planeMaskB) const;
    void addAdditionalEdgeHelper(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp, hkReal distance) const;
    void faceAVertexBContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const;
    void faceBVertexAContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const;
    void edgeEdgeContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const;
    HK_FORCE_INLINE void edgeEdgeValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const;
    HK_FORCE_INLINE void contactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const;
    void tryToAddPointOnEdge(hkBoxBoxManifold& manifold, int edgeA, int edgeB, int nextVertA, int nextVertB, const hkVector4& normalA, const hkVector4& normalB, hkReal distance) const;
    HK_FORCE_INLINE void findAdditionalManifoldPoints(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp) const;  // Name src: Godfather map.
    HK_FORCE_INLINE void checkManifoldNormalConsistency(hkBoxBoxManifold& manifold) const;  // Name src: Godfather map.
    HK_FORCE_INLINE void refreshManifold(hkBoxBoxManifold& manifold) const;  // Name src: Godfather map.
    HK_FORCE_INLINE hkBool queryManifoldNormalConsistency(hkBoxBoxManifold& manifold) const;  // Name src: Godfather map.
    HK_FORCE_INLINE void calcManifoldNormal(hkVector4& normal, const hkFeatureContactPoint& fcp, hkFeaturePointCache& cache, hkBool isNew) const;  // Name src: Godfather map.
public:
    const hkCdBody* m_bodyA;
    const hkCdBody* m_bodyB;
    const hkProcessCollisionInput* m_env;
    hkContactMgr* m_contactMgr;
    hkProcessCollisionOutput* m_result;
    const hkTransform* m_wTa;
    const hkTransform* m_wTb;
    hkTransform m_aTb;
    hkVector4 m_radiusA;
    hkVector4 m_radiusB;
    hkVector4 m_tolerance4;
    hkVector4 m_keepRadiusA;
    hkVector4 m_keepRadiusB;
    float m_tolerance;
    float m_boundaryTolerance;
    // written by the const detector methods
    mutable hkVector4 m_dinA;
    mutable hkVector4 m_dinB;
    mutable hkVector4 m_dist[5];  // +0xE0. : separating distances written by the intersection test
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008FDAF0 XB1.2.1 ? PC1.2 0x00755CC0 PC1.1 0x007EF9C0 PC1.0 0x007EF8D0 XB1.0 ?.
inline void hkBoxBoxCollisionDetection::initWorkVariables() const
{
    m_dinA.getQuad() = m_aTb.getTranslation().getQuad();
    m_dinB._setRotatedInverseDir(m_aTb.getRotation(), m_dinA);
}
// Type location src: inferred.
class hkBoxBoxUtils
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009366F0 XB1.2.1 ? PC1.2 0x0078EA10 PC1.1 0x00829620 PC1.0 0x008295A0 XB1.0 ?.
    static void HK_CALL rsqrtAll3(hkVector4& v);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009366B0 XB1.2.1 ? PC1.2 0x0078E9D0 PC1.1 0x008295E0 PC1.0 0x00829560 XB1.0 ?.
    static void HK_CALL cmpAllGT3(const hkVector4& v, const float& f, int& out);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00936740 XB1.2.1 ? PC1.2 0x0078EA60 PC1.1 0x00829670 PC1.0 0x008295F0 XB1.0 ?.
    static void HK_CALL selectIfGT3(hkVector4& v, const hkSimdReal& a, const hkVector4& b, const hkSimdReal& c);
};

#endif

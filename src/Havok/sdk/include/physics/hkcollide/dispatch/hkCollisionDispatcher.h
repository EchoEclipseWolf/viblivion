// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/dispatch/hkCollisionDispatcher.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_HKCOLLISIONDISPATCHER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_HKCOLLISIONDISPATCHER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/shape/hkShapeType.h>
struct hkAgent3Input;
struct hkAgent3ProcessInput;
struct hkAgentEntry;
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
#include <hkcollide/agent/hkCollidableQualityType.h>
class hkCollisionAgent;
struct hkCollisionInput;
class hkContactMgr;
class hkContactMgrFactory;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionOutput;
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkCollisionDispatcher : public hkReferencedObject
{
public:
    // Type location src: inferred.
    enum AgentType 
    {
        HK_AGENT_TYPE_NULL = 0, HK_AGENT_TYPE_BRIDGE = 1
    };
    // Type location src: inferred.
    enum TableType 
    {
        TABLE_TYPE_AGENT2 = 0, TABLE_TYPE_AGENT2_PRED = 1, TABLE_TYPE_AGENT3 = 2, TABLE_TYPE_AGENT3_PRED = 3
    };
    // Type location src: inferred.
    enum IsAgentPredictive 
    {
        IS_NOT_PREDICITVE = 0, IS_PREDICTIVE = 1
    };
    // Type location src: inferred.
    enum CollisionQualityLevel 
    {
        COLLISION_QUALITY_INVALID = 0, COLLISION_QUALITY_PSI = 1, COLLISION_QUALITY_TOI = 2, COLLISION_QUALITY_TOI_HIGHER = 3, COLLISION_QUALITY_TOI_FORCED = 4, COLLISION_QUALITY_TMP_EXPAND_MANIFOLD = 5
    };
    // Function types. Name src: OR PDB.
    typedef hkCollisionAgent* (HK_CALL *CreateFunc)(const hkCdBody& A, const hkCdBody& B, const hkCollisionInput& input, hkContactMgr* mgr);
    typedef void (HK_CALL *GetPenetrationsFunc)(const hkCdBody& A, const hkCdBody& B, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    typedef void (HK_CALL *GetClosestPointsFunc)(const hkCdBody& A, const hkCdBody& B, const hkCollisionInput& input, hkCdPointCollector& output);
    typedef void (HK_CALL *LinearCastFunc)(const hkCdBody& A, const hkCdBody& B, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    typedef CreateFunc CollisionAgentCreationFunction;
    typedef signed char CollisionQualityIndex;
    // Type location src: inferred.
    struct DebugEntry
    {
    public:
        char m_typeA;  // +0x0. Name src: OR PDB
        char m_typeB;  // +0x1. Name src: OR PDB
        char m_priority;  // +0x2. Name src: OR PDB
    };
    typedef DebugEntry DebugTable[32][32];
    // Type location src: inferred.
    struct AgentFuncs
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        AgentFuncs();
        CreateFunc m_createFunc;                    // +0x0. Name src: OR PDB
        GetPenetrationsFunc m_getPenetrationsFunc;  // +0x4. Name src: OR PDB
        GetClosestPointsFunc m_getClosestPointFunc; // +0x8. Name src: OR PDB
        LinearCastFunc m_linearCastFunc;            // +0xC. Name src: OR PDB
        hkBool m_isFlipped;  // +0x10. Name src: OR PDB
        hkBool m_isPredictive;  // +0x11. Name src: OR PDB
    };
    // Type location src: inferred.
    struct Agent3Funcs
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Agent3Funcs();
        hkAgent3::CreateFunc m_createFunc;  // +0x0. Name src: OR PDB
        hkAgent3::DestroyFunc m_destroyFunc;  // +0x4. Name src: OR PDB
        hkAgent3::CleanupFunc m_cleanupFunc;  // +0x8. Name src: OR PDB
        hkAgent3::RemovePointFunc m_removePointFunc;  // +0xC. Name src: OR PDB
        hkAgent3::CommitPotentialFunc m_commitPotentialFunc;  // +0x10. Name src: OR PDB
        hkAgent3::CreateZombieFunc m_createZombieFunc;  // +0x14. Name src: OR PDB
        hkAgent3::UpdateFilterFunc m_updateFilterFunc;  // +0x18. Name src: OR PDB
        hkAgent3::InvalidateTimFunc m_invalidateTimFunc;  // +0x1C. Name src: OR PDB
        hkAgent3::WarpTimeFunc m_warpTimeFunc;  // +0x20. Name src: OR PDB
        hkAgent3::SepNormalFunc m_sepNormalFunc;  // +0x24. Name src: OR PDB
        hkAgent3::ProcessFunc m_processFunc;  // +0x28. Name src: OR PDB
        hkBool m_isPredictive;  // +0x2C. Name src: OR PDB
        hkBool m_ignoreSymmetricVersion;  // +0x2D. Name src: OR PDB
    };
    // Type location src: inferred.
    struct InitCollisionQualityInfo
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        inline InitCollisionQualityInfo() {}
        float m_gravityLength;  // +0x0. Name src: OR PDB
        float m_collisionTolerance;  // +0x4. Name src: OR PDB
        float m_minDeltaTime;  // +0x8. Name src: OR PDB
        float m_maxLinearVelocity;  // +0xC. Name src: OR PDB
        unsigned short m_defaultConstraintPriority;  // +0x10. Name src: OR PDB
        unsigned short m_toiConstraintPriority;  // +0x12. Name src: OR PDB
        unsigned short m_toiHigherConstraintPriority;  // +0x14. Name src: OR PDB
        unsigned short m_toiForcedConstraintPriority;  // +0x16. Name src: OR PDB
        hkBool m_wantContinuousCollisionDetection;  // +0x18. Name src: OR PDB
        hkBool m_enableNegativeManifoldTims;  // +0x19. Name src: OR PDB
        hkBool m_enableNegativeToleranceToCreateNon4dContacts;  // +0x1A. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ShapeInheritance
    {
    public:
        hkShapeType m_primaryType;  // +0x0. Name src: OR PDB
        hkShapeType m_alternateType;  // +0x4. Name src: OR PDB
    };
    // Type location src: inferred.
    struct AgentEntry
    {
    public:
        AgentEntry();
        hkShapeType m_typeA;  // +0x0. Name src: OR PDB
        hkShapeType m_typeB;  // +0x4. Name src: OR PDB
        hkBool m_checkEnabled;  // +0x8. Name src: OR PDB
        hkCollisionDispatcher::AgentFuncs m_createFunc;  // +0xC. Name src: OR PDB
    };
    // Type location src: inferred.
    struct Agent3Entry
    {
    public:
        Agent3Entry();
        hkShapeType m_typeA;  // +0x0. Name src: OR PDB
        hkShapeType m_typeB;  // +0x4. Name src: OR PDB
        hkBool m_checkEnabled;  // +0x8. Name src: OR PDB
        hkCollisionDispatcher::Agent3Funcs m_funcs;  // +0xC. Name src: OR PDB
    };
    // Type location src: inferred.
    struct Agent3FuncsIntern : public hkCollisionDispatcher::Agent3Funcs
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Agent3FuncsIntern() {}
        hkAgent3::Symmetric m_symmetric;  // +0x30. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    HK_FORCE_INLINE hkCollisionDispatcher() {}  // The implicit default constructor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DAC20 XB1.2.1 0x827F2130 PC1.2 0x00732E70 PC1.1 0x007C3F20 PC1.0 0x007C3EA0 XB1.0 ?.
    hkCollisionDispatcher(CreateFunc defaultCreateFunc, hkContactMgrFactory* defaultContactMgrFactory);
    // FUNCTION PC1.2.1 0x008DAD30 XB1.2.1 0x827F2280 PC1.2 0x00732F80 PC1.1 0x007C4030 PC1.0 0x007C3FB0 XB1.0 ?.
    virtual ~hkCollisionDispatcher();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB020 XB1.2.1 0x827F2668 PC1.2 0x00733270 PC1.1 0x007C4320 PC1.0 0x007C42A0 XB1.0 ?.
    void registerAlternateShapeType(hkShapeType, hkShapeType);
    hkBool hasAlternateType(hkShapeType, hkShapeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DADD0 XB1.2.1 0x827F2360 PC1.2 0x00733020 PC1.1 0x007C40D0 PC1.0 0x007C4050 XB1.0 ?.
    void registerCollisionAgent(hkCollisionDispatcher::AgentFuncs&, hkShapeType, hkShapeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA3E0 XB1.2.1 0x827F1768 PC1.2 0x00732630 PC1.1 0x007C36E0 PC1.0 0x007C3660 XB1.0 ?.
    void setEnableChecks(hkBool);
    void debugPrintTable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA510 XB1.2.1 0x827F1960 PC1.2 0x00732760 PC1.1 0x007C3810 PC1.0 0x007C3790 XB1.0 ?.
    void disableDebugging();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionAgent* getNewCollisionAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE CreateFunc getCollisionAgentCreationFunction(hkShapeType typeA, hkShapeType typeB, IsAgentPredictive predictive) const
    {
        // body: 5.1 hkpCollisionDispatcher.inl verbatim
        int idx = (predictive ? m_agent2TypesPred : m_agent2Types)[typeA][typeB];
        return m_agent2Func[idx].m_createFunc;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE GetPenetrationsFunc getGetPenetrationsFunc(hkShapeType typeA, hkShapeType typeB) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE LinearCastFunc getLinearCastFunc(hkShapeType typeA, hkShapeType typeB) const
    {
        int idx = m_agent2Types[typeA][typeB];
        return m_agent2Func[idx].m_linearCastFunc;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE GetClosestPointsFunc getGetClosestPointsFunc(hkShapeType typeA, hkShapeType typeB) const;
    hkBool getIsFlipped(hkShapeType, hkShapeType) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DAEB0 XB1.2.1 0x827F2480 PC1.2 0x00733100 PC1.1 0x007C41B0 PC1.0 0x007C4130 XB1.0 ?.
    int registerAgent3(hkCollisionDispatcher::Agent3Funcs&, hkShapeType, hkShapeType);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getAgent3Type(hkShapeType typeA, hkShapeType typeB, hkBool predictive) const
    {
        if (predictive)
        {
            return m_agent3TypesPred[typeA][typeB];
        }
        return m_agent3Types[typeA][typeB];
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::CreateFunc getAgent3CreateFunc(int agentType) { return m_agent3Func[agentType].m_createFunc; }
    HK_FORCE_INLINE hkAgentData* (HK_CALL *getAgent3CleanupFunc(int agentType))(hkAgentEntry*, hkAgentData*, hkContactMgr*) { return m_agent3Func[agentType].m_cleanupFunc; }  // Name and type src: OR PDB.
    HK_FORCE_INLINE hkAgentData* (HK_CALL *getAgent3ProcessFunc(int agentType))(const hkAgent3ProcessInput&, hkAgentEntry*, hkAgentData*, hkVector4*, hkProcessCollisionOutput&) { return m_agent3Func[agentType].m_processFunc; }  // Name and type src: OR PDB.
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::DestroyFunc getAgent3DestroyFunc(int agentType) { return m_agent3Func[agentType].m_destroyFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::RemovePointFunc getAgent3RemovePointFunc(int agentType) { return m_agent3Func[agentType].m_removePointFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::CommitPotentialFunc getAgent3CommitPotentialFunc(int agentType) { return m_agent3Func[agentType].m_commitPotentialFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::CreateZombieFunc getAgent3CreateZombieFunc(int agentType) { return m_agent3Func[agentType].m_createZombieFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::UpdateFilterFunc getAgent3UpdateFilterFunc(int agentType) { return m_agent3Func[agentType].m_updateFilterFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::InvalidateTimFunc getAgent3InvalidateTimFunc(int agentType) { return m_agent3Func[agentType].m_invalidateTimFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::WarpTimeFunc getAgent3WarpTimeFunc(int agentType) { return m_agent3Func[agentType].m_warpTimeFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::SepNormalFunc getAgent3SepNormalFunc(int agentType) { return m_agent3Func[agentType].m_sepNormalFunc; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3::Symmetric getAgent3Symmetric(int type) { return m_agent3Func[type].m_symmetric; }
    void registerContactMgrFactory(hkContactMgrFactory*, int, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkContactMgrFactory* getContactMgrFactory(int, int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA3F0 XB1.2.1 0x827F1770 PC1.2 0x00732640 PC1.1 0x007C36F0 PC1.0 0x007C3670 XB1.0 ?.
    void registerContactMgrFactoryWithAll(hkContactMgrFactory*, int);
    // Name src: TDU PDB; body: 5.1 hkpCollisionDispatcher.inl (no out-of-line exe copy).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline CollisionQualityIndex getCollisionQualityIndex(hkCollidableQualityType a, hkCollidableQualityType b) { return m_collisionQualityTable[a][b]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkCollisionQualityInfo* getCollisionQualityInfo(CollisionQualityIndex index) { return &m_collisionQualityInfo[index]; }
    void initCollisionQualityInfo(hkCollisionDispatcher::InitCollisionQualityInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA470 XB1.2.1 0x827F1860 PC1.2 0x007326C0 PC1.1 0x007C3770 PC1.0 0x007C36F0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    void internalRegisterCollisionAgent(unsigned char agentTypesTable[32][32], int agentType, hkShapeType typeA, hkShapeType typeB, hkShapeType origA, hkShapeType origB, DebugTable* debugTable, int depth);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA800 XB1.2.1 0x827F1C40 PC1.2 0x00732A50 PC1.1 0x007C3B00 PC1.0 0x007C3A80 XB1.0 ?.
    void updateHasAlternateType(hkShapeType, hkShapeType, int);
    void resetCreationFunctions();
public:
    CreateFunc m_defaultCollisionAgent;  // +0x8. Name src: OR PDB
    hkContactMgrFactory* m_contactMgrFactory[8][8];  // +0xC. Name src: OR PDB
    unsigned int m_hasAlternateType[32];  // +0x10C. Name src: OR PDB
    int m_numAgent2Types;  // +0x18C. Name src: OR PDB
    unsigned char m_agent2Types[32][32];  // +0x190. Name src: OR PDB
    unsigned char m_agent2TypesPred[32][32];  // +0x590. Name src: OR PDB
    hkCollisionDispatcher::AgentFuncs m_agent2Func[64];  // +0x990. Name src: OR PDB
    int m_numAgent3Types;  // +0xE90. Name src: OR PDB
    unsigned char m_agent3Types[32][32];  // +0xE94. Name src: OR PDB
    unsigned char m_agent3TypesPred[32][32];  // +0x1294. Name src: OR PDB
    hkCollisionDispatcher::Agent3FuncsIntern m_agent3Func[16];  // +0x1694. Name src: OR PDB
    hkChar m_collisionQualityTable[8][8];  // +0x19D4 [qualityTypeA][qualityTypeB] -> collision quality info index. Name src: OR PDB
    hkCollisionQualityInfo m_collisionQualityInfo[8];  // +0x1A14. Name src: OR PDB
    hkBool m_collisionAgentRegistered;  // +0x1BF4. Name src: OR PDB
    hkBool m_agent3Registered;  // +0x1BF5. Name src: OR PDB
    int m_agent3SectorSize;  // +0x1BF8. Name src: OR PDB
    int m_agent3AgentSize;  // +0x1BFC. Name src: OR PDB
    hkBool m_checkEnabled;  // +0x1C00. Name src: OR PDB
    hkArray<hkCollisionDispatcher::ShapeInheritance> m_shapeInheritance;  // +0x1C04. Name src: OR PDB
    DebugTable* m_debugAgent2Table;  // +0x1C10. Name src: OR PDB
    DebugTable* m_debugAgent2TablePred;  // +0x1C14. Name src: OR PDB
    DebugTable* m_debugAgent3Table;  // +0x1C18. Name src: OR PDB
    DebugTable* m_debugAgent3TablePred;  // +0x1C1C. Name src: OR PDB
    float m_expectedMaxLinearVelocity;  // +0x1C20. Name src: OR PDB
    float m_expectedMinPsiDeltaTime;  // +0x1C24. Name src: OR PDB
};


#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/shape/hkShape.h>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCollisionAgent* hkCollisionDispatcher::getNewCollisionAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr) const
{
    hkShapeType typeA = bodyA.getShape()->getType();
    hkShapeType typeB = bodyB.getShape()->getType();
    CreateFunc f = getCollisionAgentCreationFunction(typeA, typeB, IsAgentPredictive(bool(input.m_createPredictiveAgents)));
    return f(bodyA, bodyB, input, mgr);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCollisionDispatcher::AgentFuncs::AgentFuncs() : m_isFlipped(false), m_isPredictive(false) {}

/* store order = the registerAgent3 locals (source order there); the dispatcher ctor array loop uses Agent3Funcs(int), which stores in declaration order */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCollisionDispatcher::Agent3Funcs::Agent3Funcs()
{
    m_updateFilterFunc = HK_NULL;
    m_invalidateTimFunc = HK_NULL;
    m_warpTimeFunc = HK_NULL;
    m_sepNormalFunc = HK_NULL;
    m_isPredictive = false;
    m_ignoreSymmetricVersion = false;
}

#include <hkcollide/dispatch/hkCollisionDispatcher.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h).
#ifndef GAMEBRYO_NIRTTI_H
#define GAMEBRYO_NIRTTI_H

class NiObject;

// Gamebryo's own run-time type info, separate from C++ RTTI: one static descriptor
// per class naming it and pointing at its base class's descriptor. The descriptors
// are built by static constructors at startup (zero in the file).
// Type location src: FNV PDB.
// CLASS NiRTTI. Name src: Gamebryo 1.2.2.6
class NiRTTI
{
public:
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0070E220 XB1.2.1 ? PC1.2 F0x008D9930 PC1.1 F0x00708960 PC1.0 F0x00708B40 XB1.0 ?.
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const { return m_pcName; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    // Donor NiDeclareRTTI-compatible query surface.  These helpers keep the
    // GameBryo naming/semantics while routing hierarchy walks through the
    // target-verified descriptor chain.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00435CC0 XB1.2.1 ? PC1.2 0x008BE070 PC1.1 0x00933CD0 PC1.0 0x009337D0 XB1.0 ?.
    static bool IsExactKindOf(const NiRTTI* type, const NiObject* object);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsExactKindOf(const NiObject* object) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x00405650 XB1.2.1 ? PC1.2 F0x00405610 PC1.1 F0x00404FA0 PC1.0 F0x00405030 XB1.0 ?.
    static bool IsKindOf(const NiRTTI* type, const NiObject* object);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsKindOf(const NiObject* object) const;

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00405650 XB1.2.1 0x8242FD00 PC1.2 0x00405610 PC1.1 0x00404FA0 PC1.0 0x00405030 XB1.0 ?.
    static bool IsObjectOfRTTIType(const NiRTTI* type, const NiObject* object);

protected:
    const char* m_pcName;           // 00. Name src: Gamebryo 1.2.2.6
    const NiRTTI* m_pkBaseRTTI;     // 04. Name src: Gamebryo 1.2.2.6
};

// Gamebryo 2.3.0.1 NiRTTI.h: insert NiDeclareRTTI in the class declaration and
// NiImplementRTTI in the class source file.
// Gamebryo 2.0 root-class RTTI.
#define NiDeclareRootRTTI(classname) \
    public: \
        static const NiRTTI ms_RTTI; \
        virtual const NiRTTI* GetRTTI() const {return &ms_RTTI;} \
        static bool IsExactKindOf(const NiRTTI* pkRTTI, \
            const classname* pkObject) \
        { \
            if (!pkObject) \
            { \
                return false; \
            } \
            return pkObject->GetRTTI() == pkRTTI; \
        } \
        bool IsExactKindOf(const NiRTTI* pkRTTI) const \
        { \
            return IsExactKindOf(pkRTTI, this); \
        } \
        static bool IsKindOf(const NiRTTI* pkRTTI, \
            const classname* pkObject) \
        { \
            if (!pkObject) \
            { \
                return false; \
            } \
            return pkObject->IsKindOf(pkRTTI); \
        } \
        bool IsKindOf(const NiRTTI* pkRTTI) const \
        { \
            const NiRTTI* pkTmp = GetRTTI(); \
            while (pkTmp) \
            { \
                if (pkTmp == pkRTTI) \
                { \
                    return true; \
                } \
                pkTmp = pkTmp->GetBaseRTTI(); \
            } \
            return false; \
        } \
        static classname* DynamicCast(const NiRTTI* pkRTTI, \
            const classname* pkObject); \
        classname* DynamicCast(const NiRTTI* pkRTTI) const \
        { \
            return (IsKindOf(pkRTTI) ? (classname*) this : 0 ); \
        }

#define NiDeclareRTTI \
    public: \
        static const NiRTTI ms_RTTI; \
        virtual const NiRTTI* GetRTTI() const {return &ms_RTTI;}

#define NiImplementRootRTTI(rootclassname) \
    const NiRTTI rootclassname::ms_RTTI(#rootclassname, 0); \
    rootclassname* rootclassname::DynamicCast(const NiRTTI* pkRTTI, \
        const rootclassname* pkObject) \
    { \
        if (!pkObject) \
        { \
            return false; \
        } \
        return pkObject->DynamicCast(pkRTTI); \
    }

#define NiImplementRTTI(classname, baseclassname) \
    const NiRTTI classname::ms_RTTI(#classname, &baseclassname::ms_RTTI)

// Run-time type testing macros.
#define NiIsExactKindOf(classname, pkObject) \
    classname::IsExactKindOf(&classname::ms_RTTI, pkObject)
#define NiIsKindOf(classname, pkObject) \
    classname::IsKindOf(&classname::ms_RTTI, pkObject)

// Gamebryo 2.3.0.1 NiRTTI.h cast macros; classname must expose a
// root static DynamicCast (NiObject, NiShader, NiDX92DBufferData, ...).
#define NiStaticCast(classname, pkObject) \
    ((classname*) pkObject)
#define NiDynamicCast(classname, pkObject) \
    ((classname*) classname::DynamicCast(&classname::ms_RTTI, pkObject))

class NiNode;
class NiGeometry;
class NiTriBasedGeom;
class NiParticles;

// The four virtuals that follow GetRTTI in every root-RTTI class (NiObject,
// NiShader, NiD3DShaderConstantMap, the 2D buffer renderer data, ...).
#define NI_ROOT_RTTI_CASTS \
    virtual NiNode* IsNode() { return 0; } \
    virtual NiGeometry* IsGeometry() { return 0; } \
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; } \
    virtual NiParticles* IsParticlesGeom() { return 0; }

#endif

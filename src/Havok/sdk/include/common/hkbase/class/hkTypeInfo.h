// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/class/hktypeinfo.h).
#ifndef HK_SDK_COMMON_HKBASE_CLASS_HKTYPEINFO_H
#define HK_SDK_COMMON_HKBASE_CLASS_HKTYPEINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkTypeInfo. Name src: TDU PDB
class hkTypeInfo
{
public:
    typedef void (HK_CALL *FinishLoadedObjectFunction)(void*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTypeInfo(const char* name, FinishLoadedObjectFunction finish, const void* vtable)
        : m_typeName(name), m_finishLoadedObjectFunction(finish), m_vtable(vtable) {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getTypeName() const { return m_typeName; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const void* getVtable() const { return m_vtable; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE FinishLoadedObjectFunction getFinishFunction() const { return m_finishLoadedObjectFunction; }
    const char* m_typeName;  // +0x0. Name src: TDU PDB
    FinishLoadedObjectFunction m_finishLoadedObjectFunction;  // +0x4. Name src: TDU PDB
    const void* m_vtable;  // +0x8. Name src: TDU PDB
};


// Reflection helpers emitted next to each reflected class. Shapes proven exact on hkMouseSpringAction.
#include <new>
// 3.1 has no cleanupLoadedObject function and the helpers have external linkage.
#define HK_REFLECTION_DEFINE_COMMON(TEXT_CLASS, FINISH, VTABLE) \
	extern const hkTypeInfo TEXT_CLASS##TypeInfo; \
	const hkTypeInfo TEXT_CLASS##TypeInfo(#TEXT_CLASS, FINISH, VTABLE)

#define HK_REFLECTION_DEFINE_INTERNAL_FINISH(TEXT_CLASS, SCOPED_CPP_CLASS, CPP_CLASS) \
	void HK_CALL finishLoadedObject##TEXT_CLASS(void* p) \
	{ \
		hkFinishLoadedObjectFlag f; \
		f.m_finishing = 1; \
		new (p) SCOPED_CPP_CLASS(f); \
	}

#define HK_REFLECTION_DEFINE_INTERNAL_VTABLE(TEXT_CLASS, SCOPED_CPP_CLASS, CPP_CLASS) \
	const void* HK_CALL getVtable##TEXT_CLASS() \
	{ \
		HK_ALIGN16( char buf[sizeof(SCOPED_CPP_CLASS)] ); \
		hkFinishLoadedObjectFlag f; \
		::new (buf) SCOPED_CPP_CLASS(f); \
		union { void* ptr; char c[4]; } u; \
		u.c[0] = buf[0]; u.c[1] = buf[1]; u.c[2] = buf[2]; u.c[3] = buf[3]; \
		return u.ptr; \
	}
#endif

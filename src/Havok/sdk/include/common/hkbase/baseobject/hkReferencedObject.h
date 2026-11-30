// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/baseobject/hkReferencedObject.h).
// x86: vptr +0, m_memSizeAndFlags +4, m_referenceCount +6, size 8.
#ifndef HK_REFERENCED_OBJECT_H
#define HK_REFERENCED_OBJECT_H

#include <hkbase/baseobject/hkBaseObject.h>
#include <hkbase/memory/hkMemory.h>

// Class allocator: chunk allocation from hkMemory::s_instance; the object remembers its size in m_memSizeAndFlags so
// delete can hand it back.
#define HK_DECLARE_CLASS_ALLOCATOR(MEMCLASS) \
	static HK_FORCE_INLINE void* operator new(hk_size_t nbytes) \
	{ \
		hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemory::getInstance().allocateChunk(nbytes, MEMCLASS)); \
		b->m_memSizeAndFlags = static_cast<hkUint16>(nbytes); \
		return b; \
	} \
	static HK_FORCE_INLINE void operator delete(void* p) \
	{ \
		hkReferencedObject* b = static_cast<hkReferencedObject*>(p); \
		hkMemory::getInstance().deallocateChunk(p, b->m_memSizeAndFlags, MEMCLASS); \
	} \
	static HK_FORCE_INLINE void* operator new[](hk_size_t nbytes) \
	{ \
		hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemory::getInstance().allocateChunk(nbytes, MEMCLASS)); \
		b->m_memSizeAndFlags = static_cast<hkUint16>(nbytes); \
		return b; \
	} \
	static HK_FORCE_INLINE void operator delete[](void* p) \
	{ \
		hkReferencedObject* b = static_cast<hkReferencedObject*>(p); \
		hkMemory::getInstance().deallocateChunk(p, b->m_memSizeAndFlags, MEMCLASS); \
	} \
	static HK_FORCE_INLINE void* operator new(hk_size_t, void* p) { return p; } \
	static HK_FORCE_INLINE void* operator new[](hk_size_t, void* p) { return p; } \
	static HK_FORCE_INLINE void operator delete(void*, void*) {} \
	static HK_FORCE_INLINE void operator delete[](void*, void*) {}

/* Non-referenced classes: size passed back explicitly. */
#define HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MEMCLASS, THIS_CLASS) \
	static HK_FORCE_INLINE void* operator new(hk_size_t nbytes) { return hkMemory::getInstance().allocateChunk(nbytes, MEMCLASS); } \
	static HK_FORCE_INLINE void operator delete(void* p) { hkMemory::getInstance().deallocateChunk(p, sizeof(THIS_CLASS), MEMCLASS); } \
	static HK_FORCE_INLINE void* operator new[](hk_size_t nbytes) { return hkMemory::getInstance().allocate(nbytes, MEMCLASS); } \
	static HK_FORCE_INLINE void operator delete[](void* p) { hkMemory::getInstance().deallocate(p); } \
	static HK_FORCE_INLINE void* operator new(hk_size_t, void* p) { return p; } \
	static HK_FORCE_INLINE void* operator new[](hk_size_t, void* p) { return p; } \
	static HK_FORCE_INLINE void operator delete(void*, void*) {} \
	static HK_FORCE_INLINE void operator delete[](void*, void*) {}

// Type location src: FNV PDB.
class hkReferencedObject : public hkBaseObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS)

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReferencedObject();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReferencedObject(hkFinishLoadedObjectFlag flag);
	// No user destructor in 3.1: implicit, so ??_G of trivially-destructed subclasses stores only hkBaseObject's vtable.

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void addReference() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void removeReference() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int getReferenceCount() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void calcStatistics(hkStatisticsCollector* collector) const { }

	enum { MASK_MEMSIZE = 0x7fff };

	hkUint16 m_memSizeAndFlags;  // Name src: OR PDB
	mutable hkInt16 m_referenceCount;  // Name src: OR PDB
};

HK_COMPILE_TIME_ASSERT(sizeof(hkReferencedObject) == 8);

// FUNCTION PC1.2.1 0x004BFC50 XB1.2.1 0x822108C0 PC1.2 0x004BFB30 PC1.1 0x004B5F80 PC1.0 0x004B60A0 XB1.0 ?.

#include <hkbase/baseobject/hkReferencedObject.inl>

#endif

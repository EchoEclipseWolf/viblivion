// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/singleton/hkSingleton.h).
#ifndef HK_BASE_SINGLETON_H
#define HK_BASE_SINGLETON_H

#include <hkbase/baseobject/hkReferencedObject.h>

struct hkSingletonInitNode;
extern hkSingletonInitNode* hkSingletonInitList;

// Type location src: FNV PDB.
struct hkSingletonInitNode
{
    typedef hkReferencedObject* (HK_CALL *SingletonCreationFunction)();

    // Name src: Havok
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSingletonInitNode(SingletonCreationFunction func, void** ptr) : m_func(func), m_value(ptr)
    {
        m_next = hkSingletonInitList;
        hkSingletonInitList = this;
    }

    SingletonCreationFunction m_func;  // +0x0. Name src: OR PDB
    hkSingletonInitNode* m_next;  // +0x4. Name src: OR PDB
    void** m_value;  // +0x8. Name src: OR PDB
};


// Type location src: OR PDB.
template <class T>
class hkSingleton : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON);

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE T& getInstance() { return *s_instance; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static inline void replaceInstance(T* t)
	{
		if (s_instance) s_instance->removeReference();
		s_instance = t;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE hkBool isInitialised() { return s_instance != HK_NULL; }

	static T* s_instance;

protected:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSingleton() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkSingleton() {}
};

#endif

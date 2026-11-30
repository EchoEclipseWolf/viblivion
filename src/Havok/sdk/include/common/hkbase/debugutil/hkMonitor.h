// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/debugutil/hkmonitor.h).
#ifndef HK_SDK_COMMON_HKBASE_MONITOR_HKMONITOR_H
#define HK_SDK_COMMON_HKBASE_MONITOR_HKMONITOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkOstream;

// Type location src: TDU PDB.
// CLASS hkMonitor. Name src: TDU PDB
class hkMonitor : public hkReferencedObject
{
public:
    // Type location src: inferred.
    enum Type 
    {
        TYPE_DIRECTORY = 0, TYPE_SINGLE = 1, TYPE_INT = 2, TYPE_RANGE = 3, TYPE_PERSISTENT_RANGE = 4, TYPE_SMOOTH = 5, TYPE_TIMER = 6, TYPE_LASTTYPE = 7
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MONITOR)  /* memory class from directory: verify */
    virtual void addValue(float, void*);
    virtual void addValue(int, void*);
    virtual void addValue(float, const hkArray<void const*>&);
    virtual float getValue();
    virtual void resetValue();
    virtual void beginNewFrame();
    char* getName();
    virtual const hkMonitor::Type getType();
    virtual void print(hkOstream&);
    hkMonitor(char*);
    virtual ~hkMonitor();
    hkInplaceArray<char,16> m_name;  // +0x8. Name src: TDU PDB
};


#endif

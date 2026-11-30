// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/debugutil/hkmonitorbank.h).
#ifndef HK_SDK_COMMON_HKBASE_MONITOR_HKMONITORBANK_H
#define HK_SDK_COMMON_HKBASE_MONITOR_HKMONITORBANK_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/debugutil/hkMonitor.h>
#include <hkbase/singleton/hkSingleton.h>
class hkMonitorFactory;
class hkOstream;

// Type location src: TDU PDB.
// CLASS hkMonitorBank. Name src: TDU PDB
class hkMonitorBank : public hkSingleton<hkMonitorBank>
{
public:
    // Type location src: inferred.
    struct DmbNode
    {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MONITOR)  /* memory class from directory: verify */
        DmbNode(const hkMonitorBank::DmbNode&);
        DmbNode();
        ~DmbNode();
        hkMonitorBank::DmbNode& operator=(const hkMonitorBank::DmbNode&);
        hkMonitor* m_monitor;  // +0x0. Name src: TDU PDB
        hkInplaceArray<hkMonitor**,1> m_monitorVar;  // +0x4. Name src: TDU PDB
        hkMonitorBank::DmbNode* m_firstChild;  // +0x14. Name src: TDU PDB
        hkMonitorBank::DmbNode* m_next;  // +0x18. Name src: TDU PDB
        hkMonitorBank::DmbNode* m_parent;  // +0x1C. Name src: TDU PDB
        int m_userFlags;  // +0x20. Name src: TDU PDB
        hkMonitor::Type m_type;  // +0x24. Name src: TDU PDB
    };
    hkMonitorBank();
    hkMonitor* createMonitor(char*, hkMonitor**, hkMonitor::Type);
    void pushDir(char*);
    void popDir();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setNewFrameDisabled(hkBool v) { m_newFrameDisabled = v; }
    void rebuildAllMonitors(hkMonitorBank::DmbNode*);
    void deleteAllMonitors(hkMonitorBank::DmbNode*);
    void resetAllMonitors(hkMonitorBank::DmbNode*);
    void beginNewFrameAllMonitors(hkMonitorBank::DmbNode*);
    void printAllMonitors(hkOstream&, hkMonitorBank::DmbNode*, int, int);
    void examineMonitorCapture(int, float);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMonitorFactory(hkMonitorFactory* v) { m_monitorFactory = v; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMonitorFactory* getMonitorFactory() { return m_monitorFactory; }
    hkMonitorBank::DmbNode* getRootNode();
    hkMonitorBank::DmbNode* findNode(char*);
    virtual ~hkMonitorBank();
    hkMonitorBank::DmbNode* getCurrentDirectory();
    hkMonitorBank::DmbNode* createNode(hkMonitorBank::DmbNode*, char*, hkMonitor**, hkMonitor::Type);
    hkMonitorBank::DmbNode m_rootNode;  // +0x8. Name src: TDU PDB
    hkArray<hkMonitorBank::DmbNode*> m_directoryStack;  // +0x30. Name src: TDU PDB
    hkBool m_newFrameDisabled;  // +0x3C. Name src: TDU PDB
    hkMonitorFactory* m_monitorFactory;  // +0x40. Name src: TDU PDB
};


#endif

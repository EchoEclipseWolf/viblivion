// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/error/hkDefaultError.h).
#ifndef HK_SDK_COMMON_HKBASE_ERROR_HKDEFAULTERROR_H
#define HK_SDK_COMMON_HKBASE_ERROR_HKDEFAULTERROR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/error/hkError.h>
#include <hkbase/htl/hkPointerMap.h>

// Type location src: FNV PDB.
// CLASS hkDefaultError. Name src: TDU PDB
class hkDefaultError : public hkError
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    hkDefaultError(void (HK_CALL *errorReportFunction)(const char* s, void* errorReportObject), void* errorReportObject);  // Name src: OR PDB.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BB5A0 XB1.2.1 ? PC1.2 0x00713940 PC1.1 0x0078CBD0 PC1.0 0x0078CE30 XB1.0 ?.
    virtual void setEnabled(int, hkBool);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BB5D0 XB1.2.1 0x827CBC30 PC1.2 0x00713970 PC1.1 0x0078CC00 PC1.0 0x0078CE60 XB1.0 ?.
    virtual hkBool isEnabled(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB5F0 XB1.2.1 0x827CBC80 PC1.2 0x00713990 PC1.1 0x0078CC20 PC1.0 0x0078CE80 XB1.0 ?.
    virtual void enableAll();
protected:
    void showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace);
public:
    virtual void message(hkError::Message, int, const char*, const char*, int);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BB830 XB1.2.1 0x827CBF00 PC1.2 0x00713BD0 PC1.1 0x0078CE60 PC1.0 0x0078D0C0 XB1.0 ?.
    virtual void sectionBegin(int, const char*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB820 XB1.2.1 ? PC1.2 0x00713BC0 PC1.1 0x0078CE50 PC1.0 0x0078D0B0 XB1.0 ?.
    virtual void sectionEnd();
    hkPointerMap<int, int> m_disabledAssertIds;  // +0x8. Name src: OR PDB
    hkArray<int> m_sectionIds;  // +0x14. Name src: OR PDB
    void (HK_CALL *m_errorFunction)(const char* s, void* errorReportObject);  // +0x20
    void* m_errorObject;  // +0x24. Name src: OR PDB
};


#endif

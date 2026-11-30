// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/error/hkError.h).
#ifndef HK_SDK_COMMON_HKBASE_ERROR_HKERROR_H
#define HK_SDK_COMMON_HKBASE_ERROR_HKERROR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/singleton/hkSingleton.h>

// Type location src: FNV PDB.
// CLASS hkError. Name src: TDU PDB
class hkError : public hkSingleton<hkError>
{
public:
    // Type location src: inferred.
    enum Message 
    {
        MESSAGE_REPORT = 0, MESSAGE_WARNING = 1, MESSAGE_ASSERT = 2, MESSAGE_ERROR = 3
    };
    virtual void message(hkError::Message, int, const char*, const char*, int) = 0;
    virtual void setEnabled(int, hkBool) = 0;
    virtual hkBool isEnabled(int) = 0;
    virtual void enableAll() = 0;
    virtual void sectionBegin(int, const char*) = 0;
    virtual void sectionEnd() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkError() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkError() {}
};


#endif

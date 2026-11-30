// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/error/hkerror.h).
// File-local error-report helper.

#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>

// GLOBAL PC1.2.1 0x00BA7FB0 XB1.2.1 ? PC1.2 0x00B9C9B0 PC1.1 0x00B634A0 PC1.0 0x00B49820 XB1.0 ? hkSingleton<hkError>::s_instance. Name src: OR PDB
template<> hkError* hkSingleton<hkError>::s_instance = HK_NULL;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B16A0 XB1.2.1 0x827BEA68 PC1.2 0x00709AE0 PC1.1 0x00758E90 PC1.0 0x00758EE0 XB1.0 ?.
extern "C" void HK_CALL hkErrorMessage(const char* text)
{
    char assertBuffer[512];
    hkOstream stream(assertBuffer, sizeof(assertBuffer), true);
    stream << text;
    hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x2636fe25, assertBuffer, ".\\error\\hkError.cpp", 27);
}


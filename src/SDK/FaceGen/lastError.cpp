// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/lastError.cpp).
#include <string>
#include <string.h>
#include "Types.h"

void __cdecl fr2Assert(const char* file, int line);

// GLOBAL PC1.2.1 0x00B3F068 XB1.2.1 ? PC1.2 0x00BA6D18 PC1.1 0x00B6DDB0 PC1.0 0x00B54120 XB1.0 ?. Name src: inferred
int g_iFaceGenLastError;
// GLOBAL PC1.2.1 0x00B3F06C XB1.2.1 ? PC1.2 0x00BA6D1C PC1.1 0x00B6DDB4 PC1.0 0x00B54124 XB1.0 ?. Name src: inferred
char g_acFaceGenLastErrorFile[256];

// Name src: inferred.
// FUNCTION PC1.2.1 0x006F6BF0 XB1.2.1 0x825A0C30 PC1.2 0x00954640 PC1.1 0x0095DE80 PC1.0 0x0095DCF0 XB1.0 ?.
void __cdecl ReportFileError(int error, std::string fileName)
{
    if (!g_iFaceGenLastError)
    {
        UInt32 uiLength = fileName.size();
        g_iFaceGenLastError = error;
        if (uiLength >= 256)
        {
            fr2Assert(".\\lastError.cpp", 0x41);
            uiLength = 255;
        }
        memcpy(g_acFaceGenLastErrorFile, fileName.c_str(), uiLength);
        g_acFaceGenLastErrorFile[uiLength] = 0;
    }
}

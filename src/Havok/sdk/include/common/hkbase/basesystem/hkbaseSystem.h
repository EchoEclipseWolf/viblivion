// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/basesystem/hkbaseSystem.h).
#ifndef HK_SDK_COMMON_HKBASE_HKBASESYSTEM_H
#define HK_SDK_COMMON_HKBASE_HKBASESYSTEM_H
#include <hkbase/hkBase.h>

namespace hkBaseSystem
{
	hkResult HK_CALL init(hkMemory* memoryManager, hkThreadMemory* threadMemory, void (HK_CALL *errorReportFunction)(const char* s, void* errorReportObject), void* errorReportObject = HK_NULL);  // Name src: OR PDB.
	hkResult HK_CALL initThread(hkThreadMemory* threadMemory);
	hkResult HK_CALL clearThreadResources();
	void HK_CALL initSingletons();
	void HK_CALL quitSingletons();
	hkResult HK_CALL quit();
}

extern hkBool hkBaseSystemIsInitialized;

#endif

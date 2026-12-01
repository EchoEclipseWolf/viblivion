#include "OBSE/obse_prefix.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/Loops.h"

void __stdcall HandleThreadExit()
{
	// when thread exits, free singleton objects in thread local storage

	ThreadLocalData* data = ThreadLocalData::TryGet();
	if (data) {
		if (data->expressionEvaluator) {
			_WARNING("Game thread exiting with non-empty ExpressionEvaluator stack");
		}

		if (data->userFunctionManager) {
			delete data->userFunctionManager;
		}

		if (data->loopManager) {
			delete data->loopManager;
		}

		// free memory allocated for this thread's data
		delete data;
	}
}

void ThreadLocalData::Init()
{
	s_tlsIndex = TlsAlloc();
	ASSERT_STR(s_tlsIndex != 0xFFFFFFFF, "TlsAlloc() failed in ThreadLocalData::Init()");

}

void ThreadLocalData::DeInit()
{
	if (s_tlsIndex != 0xFFFFFFFF) {
		TlsFree(s_tlsIndex);
		s_tlsIndex = 0xFFFFFFFF;
	}
}

DWORD ThreadLocalData::s_tlsIndex = 0xFFFFFFFF;
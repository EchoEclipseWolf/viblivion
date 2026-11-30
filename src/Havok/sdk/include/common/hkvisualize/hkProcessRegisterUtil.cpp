// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkProcessRegisterUtil.obj).
// Registers the processes every visual debugger server offers. The three process registrations live with their
// classes.

#include <hkvisualize/process/hkDebugDisplayProcess.h>
#include <hkvisualize/process/hkInspectProcess.h>
#include <hkvisualize/hkProcessRegisterUtil.h>
#include <hkvisualize/process/hkStatisticsProcess.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009184F0 XB1.2.1 0x8283D0D8 PC1.2 0x007707F0 PC1.1 0x0080A220 PC1.0 0x0080A120 XB1.0 ?.
void HK_CALL hkProcessRegisterUtil::registerAllCommonProcesses()
{
	hkDebugDisplayProcess::registerProcess();
	hkStatisticsProcess::registerProcess();
	hkInspectProcess::registerProcess();
}

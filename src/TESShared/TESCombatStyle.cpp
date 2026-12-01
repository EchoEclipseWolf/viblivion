// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCombatStyle.cpp).
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESFile.h"
#include "BSShared/BSArchive.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/CombatController.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Interface.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E0730 XB1.2.1 ? PC1.2 0x009E0450 PC1.1 0x009A8F50 PC1.0 0x0099F4D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA50 XB1.2.1 ? PC1.2 0x00A1A770 PC1.1 0x009F1130 PC1.0 0x009DFAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35590 XB1.2.1 0x82A70B44 PC1.2 0x00B35590 PC1.1 0x00AF1E00 PC1.0 0x00ADA1C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultDodgeChance("iAIDefaultDodgeChance", 75);
// INIT PC1.2.1 0x009E0750 XB1.2.1 ? PC1.2 0x009E0470 PC1.1 0x009A8F70 PC1.0 0x0099F4F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA60 XB1.2.1 ? PC1.2 0x00A1A780 PC1.1 0x009F1140 PC1.0 0x009DFAC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35598 XB1.2.1 0x82A70B4C PC1.2 0x00B35598 PC1.1 0x00AF1DA0 PC1.0 0x00ADA168 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultAcrobaticDodgeChance("iAIDefaultAcrobaticDodgeChance", 0);
// INIT PC1.2.1 0x009E0770 XB1.2.1 ? PC1.2 0x009E0490 PC1.1 0x009A8F90 PC1.0 0x0099F510 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA70 XB1.2.1 ? PC1.2 0x00A1A790 PC1.1 0x009F1150 PC1.0 0x009DFAD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355A0 XB1.2.1 0x82A70B54 PC1.2 0x00B355A0 PC1.1 0x00AF1D98 PC1.0 0x00ADA160 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultDodgeLeftRightChance("iAIDefaultDodgeLeftRightChance", 50);
// INIT PC1.2.1 0x009E0790 XB1.2.1 ? PC1.2 0x009E04B0 PC1.1 0x009A8FB0 PC1.0 0x0099F530 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA80 XB1.2.1 ? PC1.2 0x00A1A7A0 PC1.1 0x009F1160 PC1.0 0x009DFAE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355A8 XB1.2.1 0x82A70B5C PC1.2 0x00B355A8 PC1.1 0x00AF1CD8 PC1.0 0x00ADA0A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeLeftRightMinTime("fAIDefaultDodgeLeftRightMinTime", 0.5f);
// INIT PC1.2.1 0x009E07C0 XB1.2.1 ? PC1.2 0x009E04E0 PC1.1 0x009A8FD0 PC1.0 0x0099F550 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA90 XB1.2.1 ? PC1.2 0x00A1A7B0 PC1.1 0x009F1170 PC1.0 0x009DFAF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355B0 XB1.2.1 0x82A70B64 PC1.2 0x00B355B0 PC1.1 0x00AF1D48 PC1.0 0x00ADA110 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeLeftRightMaxTime("fAIDefaultDodgeLeftRightMaxTime", 1.5f);
// INIT PC1.2.1 0x009E07F0 XB1.2.1 ? PC1.2 0x009E0510 PC1.1 0x009A8FF0 PC1.0 0x0099F570 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAA0 XB1.2.1 ? PC1.2 0x00A1A7C0 PC1.1 0x009F1180 PC1.0 0x009DFB00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355B8 XB1.2.1 0x82A70B6C PC1.2 0x00B355B8 PC1.1 0x00AF1DA8 PC1.0 0x00ADA170 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeForwardMinTime("fAIDefaultDodgeForwardMinTime", 0.5f);
// INIT PC1.2.1 0x009E0820 XB1.2.1 ? PC1.2 0x009E0540 PC1.1 0x009A9010 PC1.0 0x0099F590 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAB0 XB1.2.1 ? PC1.2 0x00A1A7D0 PC1.1 0x009F1190 PC1.0 0x009DFB10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355C0 XB1.2.1 0x82A70B74 PC1.2 0x00B355C0 PC1.1 0x00AF1DB8 PC1.0 0x00ADA180 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeForwardMaxTime("fAIDefaultDodgeForwardMaxTime", 1.0f);
// INIT PC1.2.1 0x009E0850 XB1.2.1 0x829E1A70 PC1.2 0x009E0570 PC1.1 0x009A9030 PC1.0 0x0099F5B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAC0 XB1.2.1 0x82A18788 PC1.2 0x00A1A7E0 PC1.1 0x009F11A0 PC1.0 0x009DFB20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355C8 XB1.2.1 0x82A70B7C PC1.2 0x00B355C8 PC1.1 0x00AF1DD8 PC1.0 0x00ADA1A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeBackwardMinTime("fAIDefaultDodgeBackwardMinTime", 0.25f);
// INIT PC1.2.1 0x009E0880 XB1.2.1 0x829E1AB0 PC1.2 0x009E05A0 PC1.1 0x009A9050 PC1.0 0x0099F5D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAD0 XB1.2.1 0x82A18798 PC1.2 0x00A1A7F0 PC1.1 0x009F11B0 PC1.0 0x009DFB30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355D0 XB1.2.1 0x82A70B84 PC1.2 0x00B355D0 PC1.1 0x00AF1D14 PC1.0 0x00ADA0DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeBackwardMaxTime("fAIDefaultDodgeBackwardMaxTime", 0.75f);
// INIT PC1.2.1 0x009E08B0 XB1.2.1 0x829E1AF0 PC1.2 0x009E05D0 PC1.1 0x009A9070 PC1.0 0x0099F5F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAE0 XB1.2.1 0x82A187A8 PC1.2 0x00A1A800 PC1.1 0x009F11C0 PC1.0 0x009DFB40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355D8 XB1.2.1 0x82A70B8C PC1.2 0x00B355D8 PC1.1 0x00AF1D7C PC1.0 0x00ADA144 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultIdleMinTime("fAIDefaultIdleMinTime", 0.5f);
// INIT PC1.2.1 0x009E08E0 XB1.2.1 0x829E1B30 PC1.2 0x009E0600 PC1.1 0x009A9090 PC1.0 0x0099F610 XB1.0 ?.
// DEST PC1.2.1 0x00A1AAF0 XB1.2.1 0x82A187B8 PC1.2 0x00A1A810 PC1.1 0x009F11D0 PC1.0 0x009DFB50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355E0 XB1.2.1 0x82A70B94 PC1.2 0x00B355E0 PC1.1 0x00AF1D58 PC1.0 0x00ADA120 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultIdleMaxTime("fAIDefaultIdleMaxTime", 1.5f);
// INIT PC1.2.1 0x009E0910 XB1.2.1 0x829E1B70 PC1.2 0x009E0630 PC1.1 0x009A90B0 PC1.0 0x0099F630 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB00 XB1.2.1 0x82A187C8 PC1.2 0x00A1A820 PC1.1 0x009F11E0 PC1.0 0x009DFB60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355E8 XB1.2.1 0x82A70B9C PC1.2 0x00B355E8 PC1.1 0x00AF1E50 PC1.0 0x00ADA218 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultBlockChance("iAIDefaultBlockChance", 30);
// INIT PC1.2.1 0x009E0930 XB1.2.1 0x829E1BB0 PC1.2 0x009E0650 PC1.1 0x009A90D0 PC1.0 0x0099F650 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB10 XB1.2.1 0x82A187D8 PC1.2 0x00A1A830 PC1.1 0x009F11F0 PC1.0 0x009DFB70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355F0 XB1.2.1 0x82A70BA4 PC1.2 0x00B355F0 PC1.1 0x00AF1E40 PC1.0 0x00ADA208 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultAttackChance("iAIDefaultAttackChance", 40);
// INIT PC1.2.1 0x009E0950 XB1.2.1 0x829E1BF0 PC1.2 0x009E0670 PC1.1 0x009A90F0 PC1.0 0x0099F670 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB20 XB1.2.1 0x82A187E8 PC1.2 0x00A1A840 PC1.1 0x009F1200 PC1.0 0x009DFB80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B355F8 XB1.2.1 0x82A70BAC PC1.2 0x00B355F8 PC1.1 0x00AF1E30 PC1.0 0x00ADA1F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackDuringRecoilStaggerBonus("fAIDefaultAttackDuringRecoilStaggerBonus", 5.0f);
// INIT PC1.2.1 0x009E0980 XB1.2.1 0x829E1C30 PC1.2 0x009E06A0 PC1.1 0x009A9110 PC1.0 0x0099F690 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB30 XB1.2.1 0x82A187F8 PC1.2 0x00A1A850 PC1.1 0x009F1210 PC1.0 0x009DFB90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35600 XB1.2.1 0x82A70BB4 PC1.2 0x00B35600 PC1.1 0x00AF1CF8 PC1.0 0x00ADA0C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackDuringUnconsciousBonus("fAIDefaultAttackDuringUnconsciousBonus", 5.0f);
// INIT PC1.2.1 0x009E09B0 XB1.2.1 0x829E1C70 PC1.2 0x009E06D0 PC1.1 0x009A9130 PC1.0 0x0099F6B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB40 XB1.2.1 0x82A18808 PC1.2 0x00A1A860 PC1.1 0x009F1220 PC1.0 0x009DFBA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35608 XB1.2.1 0x82A70BBC PC1.2 0x00B35608 PC1.1 0x00AF1E80 PC1.0 0x00ADA248 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackHandBonus("fAIDefaultAttackHandBonus", 5.0f);
// INIT PC1.2.1 0x009E09E0 XB1.2.1 0x829E1CB0 PC1.2 0x009E0700 PC1.1 0x009A9150 PC1.0 0x0099F6D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB50 XB1.2.1 0x82A18818 PC1.2 0x00A1A870 PC1.1 0x009F1230 PC1.0 0x009DFBB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35610 XB1.2.1 0x82A70BC4 PC1.2 0x00B35610 PC1.1 0x00AF1D3C PC1.0 0x00ADA104 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackChance("iAIDefaultPowerAttackChance", 25);
// INIT PC1.2.1 0x009E0A00 XB1.2.1 0x829E1CF0 PC1.2 0x009E0720 PC1.1 0x009A9170 PC1.0 0x0099F6F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB60 XB1.2.1 0x82A18828 PC1.2 0x00A1A880 PC1.1 0x009F1240 PC1.0 0x009DFBC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35618 XB1.2.1 0x82A70BCC PC1.2 0x00B35618 PC1.1 0x00AF1E10 PC1.0 0x00ADA1D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultPowerAttackRecoilStaggerBonus("fAIDefaultPowerAttackRecoilStaggerBonus", 5.0f);
// INIT PC1.2.1 0x009E0A30 XB1.2.1 0x829E1D30 PC1.2 0x009E0750 PC1.1 0x009A9190 PC1.0 0x0099F710 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB70 XB1.2.1 0x82A18838 PC1.2 0x00A1A890 PC1.1 0x009F1250 PC1.0 0x009DFBD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35620 XB1.2.1 0x82A70BD4 PC1.2 0x00B35620 PC1.1 0x00AF1EB0 PC1.0 0x00ADA278 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultPowerAttackUnconsciousBonus("fAIDefaultPowerAttackUnconsciousBonus", 5.0f);
// INIT PC1.2.1 0x009E0A60 XB1.2.1 0x829E1D70 PC1.2 0x009E0780 PC1.1 0x009A91B0 PC1.0 0x0099F730 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB80 XB1.2.1 0x82A18848 PC1.2 0x00A1A8A0 PC1.1 0x009F1260 PC1.0 0x009DFBE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35628 XB1.2.1 0x82A70BDC PC1.2 0x00B35628 PC1.1 0x00AF1E20 PC1.0 0x00ADA1E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackNormalChance("iAIDefaultPowerAttackNormalChance", 20);
// INIT PC1.2.1 0x009E0A80 XB1.2.1 0x829E1DB0 PC1.2 0x009E07A0 PC1.1 0x009A91D0 PC1.0 0x0099F750 XB1.0 ?.
// DEST PC1.2.1 0x00A1AB90 XB1.2.1 0x82A18858 PC1.2 0x00A1A8B0 PC1.1 0x009F1270 PC1.0 0x009DFBF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35630 XB1.2.1 0x82A70BE4 PC1.2 0x00B35630 PC1.1 0x00AF1D04 PC1.0 0x00ADA0CC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackForwardChance("iAIDefaultPowerAttackForwardChance", 20);
// INIT PC1.2.1 0x009E0AA0 XB1.2.1 0x829E1DF0 PC1.2 0x009E07C0 PC1.1 0x009A91F0 PC1.0 0x0099F770 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABA0 XB1.2.1 0x82A18868 PC1.2 0x00A1A8C0 PC1.1 0x009F1280 PC1.0 0x009DFC00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35638 XB1.2.1 0x82A70BEC PC1.2 0x00B35638 PC1.1 0x00AF1DC0 PC1.0 0x00ADA188 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackBackwardChance("iAIDefaultPowerAttackBackwardChance", 20);
// INIT PC1.2.1 0x009E0AC0 XB1.2.1 0x829E1E30 PC1.2 0x009E07E0 PC1.1 0x009A9210 PC1.0 0x0099F790 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABB0 XB1.2.1 0x82A18878 PC1.2 0x00A1A8D0 PC1.1 0x009F1290 PC1.0 0x009DFC10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35640 XB1.2.1 0x82A70BF4 PC1.2 0x00B35640 PC1.1 0x00AF1CEC PC1.0 0x00ADA0B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackLeftChance("iAIDefaultPowerAttackLeftChance", 20);
// INIT PC1.2.1 0x009E0AE0 XB1.2.1 0x829E1E70 PC1.2 0x009E0800 PC1.1 0x009A9230 PC1.0 0x0099F7B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABC0 XB1.2.1 0x82A18888 PC1.2 0x00A1A8E0 PC1.1 0x009F12A0 PC1.0 0x009DFC20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35648 XB1.2.1 0x82A70BFC PC1.2 0x00B35648 PC1.1 0x00AF1D34 PC1.0 0x00ADA0FC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPowerAttackRightChance("iAIDefaultPowerAttackRightChance", 20);
// INIT PC1.2.1 0x009E0B00 XB1.2.1 0x829E1EB0 PC1.2 0x009E0820 PC1.1 0x009A9250 PC1.0 0x0099F7D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABD0 XB1.2.1 0x82A18898 PC1.2 0x00A1A8F0 PC1.1 0x009F12B0 PC1.0 0x009DFC30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35650 XB1.2.1 0x82A70C04 PC1.2 0x00B35650 PC1.1 0x00AF1D6C PC1.0 0x00ADA134 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultHoldMinTime("fAIDefaultHoldMinTime", 0.5f);
// INIT PC1.2.1 0x009E0B30 XB1.2.1 0x829E1EF0 PC1.2 0x009E0850 PC1.1 0x009A9270 PC1.0 0x0099F7F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABE0 XB1.2.1 0x82A188A8 PC1.2 0x00A1A900 PC1.1 0x009F12C0 PC1.0 0x009DFC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35658 XB1.2.1 0x82A70C0C PC1.2 0x00B35658 PC1.1 0x00AF1D60 PC1.0 0x00ADA128 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultHoldMaxTime("fAIDefaultHoldMaxTime", 1.5f);
// INIT PC1.2.1 0x009E0B60 XB1.2.1 0x829E1F30 PC1.2 0x009E0880 PC1.1 0x009A9290 PC1.0 0x0099F810 XB1.0 ?.
// DEST PC1.2.1 0x00A1ABF0 XB1.2.1 0x82A188B8 PC1.2 0x00A1A910 PC1.1 0x009F12D0 PC1.0 0x009DFC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35660 XB1.2.1 0x82A70C14 PC1.2 0x00B35660 PC1.1 0x00AF1E18 PC1.0 0x00ADA1E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultOptimalRangeMult("fAIDefaultOptimalRangeMult", 1.0f);
// INIT PC1.2.1 0x009E0B90 XB1.2.1 0x829E1F70 PC1.2 0x009E08B0 PC1.1 0x009A92B0 PC1.0 0x0099F830 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC00 XB1.2.1 0x82A188C8 PC1.2 0x00A1A920 PC1.1 0x009F12E0 PC1.0 0x009DFC60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35668 XB1.2.1 0x82A70C1C PC1.2 0x00B35668 PC1.1 0x00AF1DE8 PC1.0 0x00ADA1B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultMaximumRangeMult("fAIDefaultMaximumRangeMult", 1.0f);
// INIT PC1.2.1 0x009E0BC0 XB1.2.1 0x829E1FB0 PC1.2 0x009E08E0 PC1.1 0x009A92D0 PC1.0 0x0099F850 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC10 XB1.2.1 0x82A188D8 PC1.2 0x00A1A930 PC1.1 0x009F12F0 PC1.0 0x009DFC70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35670 XB1.2.1 0x82A70C24 PC1.2 0x00B35670 PC1.1 0x00AF1EC4 PC1.0 0x00ADA28C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultSwitchToMeleeDistance("fAIDefaultSwitchToMeleeDistance", 2.5e+02f);
// INIT PC1.2.1 0x009E0BF0 XB1.2.1 0x829E1FF0 PC1.2 0x009E0910 PC1.1 0x009A92F0 PC1.0 0x0099F870 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC20 XB1.2.1 0x82A188E8 PC1.2 0x00A1A940 PC1.1 0x009F1300 PC1.0 0x009DFC80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35678 XB1.2.1 0x82A70C2C PC1.2 0x00B35678 PC1.1 0x00AF1E48 PC1.0 0x00ADA210 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultSwitchToRangedDistance("fAIDefaultSwitchToRangedDistance", 1e+03f);
// INIT PC1.2.1 0x009E0C20 XB1.2.1 0x829E2030 PC1.2 0x009E0940 PC1.1 0x009A9310 PC1.0 0x0099F890 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC30 XB1.2.1 0x82A188F8 PC1.2 0x00A1A950 PC1.1 0x009F1310 PC1.0 0x009DFC90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35680 XB1.2.1 0x82A70C34 PC1.2 0x00B35680 PC1.1 0x00AF1D1C PC1.0 0x00ADA0E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultBuffStandoffDistance("fAIDefaultBuffStandoffDistance", 325.0f);
// INIT PC1.2.1 0x009E0C50 XB1.2.1 0x829E2070 PC1.2 0x009E0970 PC1.1 0x009A9330 PC1.0 0x0099F8B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC40 XB1.2.1 0x82A18908 PC1.2 0x00A1A960 PC1.1 0x009F1320 PC1.0 0x009DFCA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35688 XB1.2.1 0x82A70C3C PC1.2 0x00B35688 PC1.1 0x00AF1D50 PC1.0 0x00ADA118 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultRangedStandoffDistance("fAIDefaultRangedStandoffDistance", 5e+02f);
// INIT PC1.2.1 0x009E0C80 XB1.2.1 0x829E20B0 PC1.2 0x009E09A0 PC1.1 0x009A9350 PC1.0 0x0099F8D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC50 XB1.2.1 0x82A18918 PC1.2 0x00A1A970 PC1.1 0x009F1330 PC1.0 0x009DFCB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35690 XB1.2.1 0x82A70C44 PC1.2 0x00B35690 PC1.1 0x00AF1EE4 PC1.0 0x00ADA2AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultGroupStandoffDistance("fAIDefaultGroupStandoffDistance", 325.0f);
// INIT PC1.2.1 0x009E0CB0 XB1.2.1 0x829E20F0 PC1.2 0x009E09D0 PC1.1 0x009A9370 PC1.0 0x0099F8F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC60 XB1.2.1 0x82A18928 PC1.2 0x00A1A980 PC1.1 0x009F1340 PC1.0 0x009DFCC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35698 XB1.2.1 0x82A70C4C PC1.2 0x00B35698 PC1.1 0x00AF1E58 PC1.0 0x00ADA220 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeFatigueBase("fAIDefaultDodgeFatigueBase", 0.0f);
// INIT PC1.2.1 0x009E0CE0 XB1.2.1 0x829E2130 PC1.2 0x009E0A00 PC1.1 0x009A9390 PC1.0 0x0099F910 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC70 XB1.2.1 0x82A18938 PC1.2 0x00A1A990 PC1.1 0x009F1350 PC1.0 0x009DFCD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356A0 XB1.2.1 0x82A70C54 PC1.2 0x00B356A0 PC1.1 0x00AF1C30 PC1.0 0x00AD9FF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeFatigueMult("fAIDefaultDodgeFatigueMult", -2e+01f);
// INIT PC1.2.1 0x009E0D10 XB1.2.1 0x829E2170 PC1.2 0x009E0A30 PC1.1 0x009A93B0 PC1.0 0x0099F930 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC80 XB1.2.1 0x82A18948 PC1.2 0x00A1A9A0 PC1.1 0x009F1360 PC1.0 0x009DFCE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356A8 XB1.2.1 0x82A70C5C PC1.2 0x00B356A8 PC1.1 0x00AF1D8C PC1.0 0x00ADA154 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeSpeedBase("fAIDefaultDodgeSpeedBase", -1.1e+02f);
// INIT PC1.2.1 0x009E0D40 XB1.2.1 0x829E21B0 PC1.2 0x009E0A60 PC1.1 0x009A93D0 PC1.0 0x0099F950 XB1.0 ?.
// DEST PC1.2.1 0x00A1AC90 XB1.2.1 0x82A18958 PC1.2 0x00A1A9B0 PC1.1 0x009F1370 PC1.0 0x009DFCF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356B0 XB1.2.1 0x82A70C64 PC1.2 0x00B356B0 PC1.1 0x00AF1E38 PC1.0 0x00ADA200 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeSpeedMult("fAIDefaultDodgeSpeedMult", 1.0f);
// INIT PC1.2.1 0x009E0D70 XB1.2.1 0x829E21F0 PC1.2 0x009E0A90 PC1.1 0x009A93F0 PC1.0 0x0099F970 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACA0 XB1.2.1 0x82A18968 PC1.2 0x00A1A9C0 PC1.1 0x009F1380 PC1.0 0x009DFD00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356B8 XB1.2.1 0x82A70C6C PC1.2 0x00B356B8 PC1.1 0x00AF1D0C PC1.0 0x00ADA0D4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeDuringAttackMult("fAIDefaultDodgeDuringAttackMult", 1.0f);
// INIT PC1.2.1 0x009E0DA0 XB1.2.1 0x829E2230 PC1.2 0x009E0AC0 PC1.1 0x009A9410 PC1.0 0x0099F990 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACB0 XB1.2.1 0x82A18978 PC1.2 0x00A1A9D0 PC1.1 0x009F1390 PC1.0 0x009DFD10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356C0 XB1.2.1 0x82A70C74 PC1.2 0x00B356C0 PC1.1 0x00AF1ECC PC1.0 0x00ADA294 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeNoAttackMult("fAIDefaultDodgeNoAttackMult", 0.75f);
// INIT PC1.2.1 0x009E0DD0 XB1.2.1 0x829E2270 PC1.2 0x009E0AF0 PC1.1 0x009A9430 PC1.0 0x0099F9B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACC0 XB1.2.1 0x82A18988 PC1.2 0x00A1A9E0 PC1.1 0x009F13A0 PC1.0 0x009DFD20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356C8 XB1.2.1 0x82A70C7C PC1.2 0x00B356C8 PC1.1 0x00AF1E9C PC1.0 0x00ADA264 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeBackDuringAttackMult("fAIDefaultDodgeBackDuringAttackMult", 1.0f);
// INIT PC1.2.1 0x009E0E00 XB1.2.1 0x829E22B0 PC1.2 0x009E0B20 PC1.1 0x009A9450 PC1.0 0x0099F9D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACD0 XB1.2.1 0x82A18998 PC1.2 0x00A1A9F0 PC1.1 0x009F13B0 PC1.0 0x009DFD30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356D0 XB1.2.1 0x82A70C84 PC1.2 0x00B356D0 PC1.1 0x00AF1E70 PC1.0 0x00ADA238 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeBackNoAttackMult("fAIDefaultDodgeBackNoAttackMult", 0.7f);
// INIT PC1.2.1 0x009E0E30 XB1.2.1 0x829E22F0 PC1.2 0x009E0B50 PC1.1 0x009A9470 PC1.0 0x0099F9F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACE0 XB1.2.1 0x82A189A8 PC1.2 0x00A1AA00 PC1.1 0x009F13C0 PC1.0 0x009DFD40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356D8 XB1.2.1 0x82A70C8C PC1.2 0x00B356D8 PC1.1 0x00AF1DB0 PC1.0 0x00ADA178 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeForwardWhileAttackingMult("fAIDefaultDodgeForwardWhileAttackingMult", 1.0f);
// INIT PC1.2.1 0x009E0E60 XB1.2.1 0x829E2330 PC1.2 0x009E0B80 PC1.1 0x009A9490 PC1.0 0x0099FA10 XB1.0 ?.
// DEST PC1.2.1 0x00A1ACF0 XB1.2.1 0x82A189B8 PC1.2 0x00A1AA10 PC1.1 0x009F13D0 PC1.0 0x009DFD50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356E0 XB1.2.1 0x82A70C94 PC1.2 0x00B356E0 PC1.1 0x00AF1EF4 PC1.0 0x00ADA2BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultDodgeForwardNotAttackingMult("fAIDefaultDodgeForwardNotAttackingMult", 0.5f);
// INIT PC1.2.1 0x009E0E90 XB1.2.1 0x829E2370 PC1.2 0x009E0BB0 PC1.1 0x009A94B0 PC1.0 0x0099FA30 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD00 XB1.2.1 0x82A189C8 PC1.2 0x00A1AA20 PC1.1 0x009F13E0 PC1.0 0x009DFD60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356E8 XB1.2.1 0x82A70C9C PC1.2 0x00B356E8 PC1.1 0x00AF1F00 PC1.0 0x00ADA2C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultBlockSkillBase("fAIDefaultBlockSkillBase", 0.0f);
// INIT PC1.2.1 0x009E0EC0 XB1.2.1 0x829E23B0 PC1.2 0x009E0BE0 PC1.1 0x009A94D0 PC1.0 0x0099FA50 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD10 XB1.2.1 0x82A189D8 PC1.2 0x00A1AA30 PC1.1 0x009F13F0 PC1.0 0x009DFD70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356F0 XB1.2.1 0x82A70CA4 PC1.2 0x00B356F0 PC1.1 0x00AF1EA4 PC1.0 0x00ADA26C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultBlockSkillMult("fAIDefaultBlockSkillMult", 2e+01f);
// INIT PC1.2.1 0x009E0EF0 XB1.2.1 0x829E23F0 PC1.2 0x009E0C10 PC1.1 0x009A94F0 PC1.0 0x0099FA70 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD20 XB1.2.1 0x82A189E8 PC1.2 0x00A1AA40 PC1.1 0x009F1400 PC1.0 0x009DFD80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B356F8 XB1.2.1 0x82A70CAC PC1.2 0x00B356F8 PC1.1 0x00AF1E60 PC1.0 0x00ADA228 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultBlockDuringAttackMult("fAIDefaultBlockDuringAttackMult", 2.0f);
// INIT PC1.2.1 0x009E0F20 XB1.2.1 0x829E2430 PC1.2 0x009E0C40 PC1.1 0x009A9510 PC1.0 0x0099FA90 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD30 XB1.2.1 0x82A189F8 PC1.2 0x00A1AA50 PC1.1 0x009F1410 PC1.0 0x009DFD90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35700 XB1.2.1 0x82A70CB4 PC1.2 0x00B35700 PC1.1 0x00AF1D74 PC1.0 0x00ADA13C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultBlockNoAttackMult("fAIDefaultBlockNoAttackMult", 1.0f);
// INIT PC1.2.1 0x009E0F50 XB1.2.1 0x829E2470 PC1.2 0x009E0C70 PC1.1 0x009A9530 PC1.0 0x0099FAB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD40 XB1.2.1 0x82A18A08 PC1.2 0x00A1AA60 PC1.1 0x009F1420 PC1.0 0x009DFDA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35708 XB1.2.1 ? PC1.2 0x00B35708 PC1.1 0x00AF1EEC PC1.0 0x00ADA2B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackSkillBase("fAIDefaultAttackSkillBase", 0.0f);
// INIT PC1.2.1 0x009E0F80 XB1.2.1 0x829E24B0 PC1.2 0x009E0CA0 PC1.1 0x009A9550 PC1.0 0x0099FAD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD50 XB1.2.1 0x82A18A18 PC1.2 0x00A1AA70 PC1.1 0x009F1430 PC1.0 0x009DFDB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35710 XB1.2.1 ? PC1.2 0x00B35710 PC1.1 0x00AF1E78 PC1.0 0x00ADA240 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackSkillMult("fAIDefaultAttackSkillMult", 2e+01f);
// INIT PC1.2.1 0x009E0FB0 XB1.2.1 0x829E24F0 PC1.2 0x009E0CD0 PC1.1 0x009A9570 PC1.0 0x0099FAF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD60 XB1.2.1 0x82A18A28 PC1.2 0x00A1AA80 PC1.1 0x009F1440 PC1.0 0x009DFDC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35718 XB1.2.1 0x82A70CCC PC1.2 0x00B35718 PC1.1 0x00AF1F10 PC1.0 0x00ADA2D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackDuringAttackMult("fAIDefaultAttackDuringAttackMult", 0.75f);
// INIT PC1.2.1 0x009E0FE0 XB1.2.1 0x829E2530 PC1.2 0x009E0D00 PC1.1 0x009A9590 PC1.0 0x0099FB10 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD70 XB1.2.1 0x82A18A38 PC1.2 0x00A1AA90 PC1.1 0x009F1450 PC1.0 0x009DFDD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35720 XB1.2.1 0x82A70CD4 PC1.2 0x00B35720 PC1.1 0x00AF1E28 PC1.0 0x00ADA1F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackDuringBlockMult("fAIDefaultAttackDuringBlockMult", 0.5f);
// INIT PC1.2.1 0x009E1010 XB1.2.1 0x829E2570 PC1.2 0x009E0D30 PC1.1 0x009A95B0 PC1.0 0x0099FB30 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD80 XB1.2.1 0x82A18A48 PC1.2 0x00A1AAA0 PC1.1 0x009F1460 PC1.0 0x009DFDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35728 XB1.2.1 0x82A70CDC PC1.2 0x00B35728 PC1.1 0x00AF1DCC PC1.0 0x00ADA194 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultAttackNoAttackMult("fAIDefaultAttackNoAttackMult", 1.0f);
// INIT PC1.2.1 0x009E1040 XB1.2.1 0x829E25B0 PC1.2 0x009E0D60 PC1.1 0x009A95D0 PC1.0 0x0099FB50 XB1.0 ?.
// DEST PC1.2.1 0x00A1AD90 XB1.2.1 0x82A18A58 PC1.2 0x00A1AAB0 PC1.1 0x009F1470 PC1.0 0x009DFDF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35730 XB1.2.1 0x82A70CE4 PC1.2 0x00B35730 PC1.1 0x00AF1DF8 PC1.0 0x00ADA1C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultPowerAttackFatigueBase("fAIDefaultPowerAttackFatigueBase", 5.0f);
// INIT PC1.2.1 0x009E1070 XB1.2.1 0x829E25F0 PC1.2 0x009E0D90 PC1.1 0x009A95F0 PC1.0 0x0099FB70 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADA0 XB1.2.1 0x82A18A68 PC1.2 0x00A1AAC0 PC1.1 0x009F1480 PC1.0 0x009DFE00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35738 XB1.2.1 0x82A70CEC PC1.2 0x00B35738 PC1.1 0x00AF1ED4 PC1.0 0x00ADA29C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultPowerAttackFatigueMult("fAIDefaultPowerAttackFatigueMult", -1e+01f);
// INIT PC1.2.1 0x009E10A0 XB1.2.1 0x829E2630 PC1.2 0x009E0DC0 PC1.1 0x009A9610 PC1.0 0x0099FB90 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADB0 XB1.2.1 0x82A18A78 PC1.2 0x00A1AAD0 PC1.1 0x009F1490 PC1.0 0x009DFE10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35740 XB1.2.1 ? PC1.2 0x00B35740 PC1.1 0x00AF1DF0 PC1.0 0x00ADA1B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultFleeDisabled("iAIDefaultFleeDisabled", 0);
// INIT PC1.2.1 0x009E10C0 XB1.2.1 0x829E2670 PC1.2 0x009E0DE0 PC1.1 0x009A9630 PC1.0 0x0099FBB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADC0 XB1.2.1 0x82A18A88 PC1.2 0x00A1AAE0 PC1.1 0x009F14A0 PC1.0 0x009DFE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35748 XB1.2.1 ? PC1.2 0x00B35748 PC1.1 0x00AF1E90 PC1.0 0x00ADA258 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultYieldEnabled("iAIDefaultYieldEnabled", 0);
// INIT PC1.2.1 0x009E10E0 XB1.2.1 0x829E26B0 PC1.2 0x009E0E00 PC1.1 0x009A9650 PC1.0 0x0099FBD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADD0 XB1.2.1 0x82A18A98 PC1.2 0x00A1AAF0 PC1.1 0x009F14B0 PC1.0 0x009DFE30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35750 XB1.2.1 ? PC1.2 0x00B35750 PC1.1 0x00AF1CE0 PC1.0 0x00ADA0A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultRejectYield("iAIDefaultRejectYield", 0);
// INIT PC1.2.1 0x009E1100 XB1.2.1 0x829E26F0 PC1.2 0x009E0E20 PC1.1 0x009A9670 PC1.0 0x0099FBF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADE0 XB1.2.1 0x82A18AA8 PC1.2 0x00A1AB00 PC1.1 0x009F14C0 PC1.0 0x009DFE40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35758 XB1.2.1 ? PC1.2 0x00B35758 PC1.1 0x00AF1C38 PC1.0 0x00ADA000 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultPrefersRangedAttacks("iAIDefaultPrefersRangedAttacks", 0);
// INIT PC1.2.1 0x009E1120 XB1.2.1 0x829E2730 PC1.2 0x009E0E40 PC1.1 0x009A9690 PC1.0 0x0099FC10 XB1.0 ?.
// DEST PC1.2.1 0x00A1ADF0 XB1.2.1 0x82A18AB8 PC1.2 0x00A1AB10 PC1.1 0x009F14D0 PC1.0 0x009DFE50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35760 XB1.2.1 ? PC1.2 0x00B35760 PC1.1 0x00AF1E68 PC1.0 0x00ADA230 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultMeleeAlertAllowed("iAIDefaultMeleeAlertAllowed", 0);
// INIT PC1.2.1 0x009E1140 XB1.2.1 0x829E2770 PC1.2 0x009E0E60 PC1.1 0x009A96B0 PC1.0 0x0099FC30 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE00 XB1.2.1 0x82A18AC8 PC1.2 0x00A1AB20 PC1.1 0x009F14E0 PC1.0 0x009DFE60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35768 XB1.2.1 ? PC1.2 0x00B35768 PC1.1 0x00AF1EB8 PC1.0 0x00ADA280 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultIgnoreAlliesInArea("iAIDefaultIgnoreAlliesInArea", 0);
// INIT PC1.2.1 0x009E1160 XB1.2.1 0x829E27B0 PC1.2 0x009E0E80 PC1.1 0x009A96D0 PC1.0 0x0099FC50 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE10 XB1.2.1 0x82A18AD8 PC1.2 0x00A1AB30 PC1.1 0x009F14F0 PC1.0 0x009DFE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35770 XB1.2.1 0x82A70D24 PC1.2 0x00B35770 PC1.1 0x00AF1D84 PC1.0 0x00ADA14C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultDoNotAcquire("iAIDefaultDoNotAcquire", 0);
// INIT PC1.2.1 0x009E1180 XB1.2.1 0x829E27F0 PC1.2 0x009E0EA0 PC1.1 0x009A96F0 PC1.0 0x0099FC70 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE20 XB1.2.1 0x82A18AE8 PC1.2 0x00A1AB40 PC1.1 0x009F1500 PC1.0 0x009DFE80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35778 XB1.2.1 0x82A70D2C PC1.2 0x00B35778 PC1.1 0x00AF1E08 PC1.0 0x00ADA1D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDefaultRushingAttackPercentChance("iAIDefaultRushingAttackPercentChance", 25);
// INIT PC1.2.1 0x009E11A0 XB1.2.1 0x829E2830 PC1.2 0x009E0EC0 PC1.1 0x009A9710 PC1.0 0x0099FC90 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE30 XB1.2.1 0x82A18AF8 PC1.2 0x00A1AB50 PC1.1 0x009F1510 PC1.0 0x009DFE90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35780 XB1.2.1 0x82A70D34 PC1.2 0x00B35780 PC1.1 0x00AF1EDC PC1.0 0x00ADA2A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultRushingAttackDistanceMult("fAIDefaultRushingAttackDistanceMult", 1.0f);


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A98C0 XB1.2.1 ? PC1.2 0x004A95F0 PC1.1 0x004A2560 PC1.0 0x004A26B0 XB1.0 ?.
TESCombatStyle* TESCombatStyle::GetDefaultCombatStyle()
{
    return &gDefaultCombatStyle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A98D0 XB1.2.1 ? PC1.2 0x004A9600 PC1.1 0x004A2570 PC1.0 0x004A26C0 XB1.0 ?.
void TESCombatStyle::BuildValueString(char* apBuffer, float afValue, float afDefault)
{
    if (this != GetDefaultCombatStyle() && afValue != afDefault)
    {
        sprintf(apBuffer, "%.2f(%.2f)", (double)afValue, (double)afDefault);
        return;
    }
    sprintf(apBuffer, "%.2f", (double)afValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9930 XB1.2.1 ? PC1.2 0x004A9660 PC1.1 0x004A25D0 PC1.0 0x004A2720 XB1.0 ?.
void TESCombatStyle::BuildValueString(char* apBuffer, SInt32 aiValue, SInt32 aiDefault)
{
    if (this != GetDefaultCombatStyle() && aiValue != aiDefault)
    {
        sprintf(apBuffer, "%d(%d)", aiValue, aiDefault);
        return;
    }
    sprintf(apBuffer, "%d", aiValue);
}

// FUNCTION PC1.2.1 0x004A9980 XB1.2.1 0x821DA0A8 PC1.2 0x004A96B0 PC1.1 0x004A3DD0 PC1.0 0x004A3F20 XB1.0 ?.
TESCombatStyle::~TESCombatStyle()
{
    if (pAdvancedData)
    {
        delete pAdvancedData;
        pAdvancedData = 0;
    }
    TESForm::ClearData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004ABBA0 XB1.2.1 0x821DA048 PC1.2 0x004AB8B0 PC1.1 0x004A4B20 PC1.0 0x004A4C70 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A96F0 XB1.2.1 0x821DB4C8 PC1.2 0x004A9460 PC1.1 0x004A1F60 PC1.0 0x004A2090 XB1.0 ?.
char TESCombatStyle::GetDodgeChance()
{
    return Data.cDodgeChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9700 XB1.2.1 0x821DB4D0 PC1.2 0x004A9470 PC1.1 0x004A1F70 PC1.0 0x004A20A0 XB1.0 ?.
char TESCombatStyle::GetAcrobaticDodgeChance()
{
    return Data.cAcrobaticDodgeChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9710 XB1.2.1 0x821DB4D8 PC1.2 0x004A9480 PC1.1 0x004A1F80 PC1.0 0x004A20B0 XB1.0 ?.
char TESCombatStyle::GetDodgeLeftRightChance()
{
    return Data.cDodgeLeftRightChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00680CC0 XB1.2.1 0x821DB4E0 PC1.2 F0x00680650 PC1.1 0x004A1F90 PC1.0 0x004A20C0 XB1.0 ?.
float TESCombatStyle::GetDodgeLeftRightMinTime()
{
    return Data.fDodgeLeftRightMinTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9720 XB1.2.1 0x821DB4E8 PC1.2 0x0065A6E0 PC1.1 0x00646110 PC1.0 0x004A20D0 XB1.0 ?.
float TESCombatStyle::GetDodgeLeftRightMaxTime()
{
    return Data.fDodgeLeftRightMaxTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00680CF0 XB1.2.1 0x821DB4F0 PC1.2 F0x00680680 PC1.1 0x004A1FA0 PC1.0 0x004A20E0 XB1.0 ?.
float TESCombatStyle::GetDodgeForwardMinTime()
{
    return Data.fDodgeForwardMinTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0065ABB0 XB1.2.1 0x821DB4F8 PC1.2 0x00629080 PC1.1 0x00646100 PC1.0 0x0061BB90 XB1.0 ?.
float TESCombatStyle::GetDodgeForwardMaxTime()
{
    return Data.fDodgeForwardMaxTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9730 XB1.2.1 0x821DB500 PC1.2 F0x004BBE50 PC1.1 0x004A1FB0 PC1.0 0x004A20F0 XB1.0 ?.
float TESCombatStyle::GetDodgeBackwardMinTime()
{
    return Data.fDodgeBackwardMinTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9740 XB1.2.1 0x821DB508 PC1.2 0x004A9490 PC1.1 0x004A1FC0 PC1.0 0x004A2100 XB1.0 ?.
float TESCombatStyle::GetDodgeBackwardMaxTime()
{
    return Data.fDodgeBackwardMaxTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9750 XB1.2.1 0x821DB510 PC1.2 0x004A94A0 PC1.1 0x004A1FD0 PC1.0 0x004A2110 XB1.0 ?.
float TESCombatStyle::GetIdleMinTime()
{
    return Data.fIdleMinTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9A00 XB1.2.1 0x821DA110 PC1.2 0x004A9730 PC1.1 0x004A3E40 PC1.0 0x004A3F90 XB1.0 ?.
void TESCombatStyle::InitializeData()
{
    Data.cDodgeChance = iAIDefaultDodgeChance.uValue.b;
    this->Data.cAcrobaticDodgeChance = iAIDefaultAcrobaticDodgeChance.uValue.b;
    Data.cDodgeLeftRightChance = iAIDefaultDodgeLeftRightChance.uValue.b;
    Data.fDodgeLeftRightMinTime = fAIDefaultDodgeLeftRightMinTime.uValue.f;
    Data.fDodgeLeftRightMaxTime = fAIDefaultDodgeLeftRightMaxTime.uValue.f;
    Data.fDodgeForwardMinTime = fAIDefaultDodgeForwardMinTime.uValue.f;
    Data.fDodgeForwardMaxTime = fAIDefaultDodgeForwardMaxTime.uValue.f;
    Data.fDodgeBackwardMinTime = fAIDefaultDodgeBackwardMinTime.uValue.f;
    Data.fDodgeBackwardMaxTime = fAIDefaultDodgeBackwardMaxTime.uValue.f;
    Data.fIdleMinTime = fAIDefaultIdleMinTime.uValue.f;
    Data.fIdleMaxTime = fAIDefaultIdleMaxTime.uValue.f;
    Data.cBlockChance = iAIDefaultBlockChance.uValue.b;
    Data.cAttackChance = iAIDefaultAttackChance.uValue.b;
    Data.fAttackDuringRecoilStaggerBonus = fAIDefaultAttackDuringRecoilStaggerBonus.uValue.f;
    Data.fAttackDuringUnconsciousBonus = fAIDefaultAttackDuringUnconsciousBonus.uValue.f;
    Data.fAttackHandBonus = fAIDefaultAttackHandBonus.uValue.f;
    Data.cPowerAttackChance = iAIDefaultPowerAttackChance.uValue.b;
    Data.fPowerAttackRecoilStaggerBonus = fAIDefaultPowerAttackRecoilStaggerBonus.uValue.f;
    Data.fPowerAttackUnconsciousBonus = fAIDefaultPowerAttackUnconsciousBonus.uValue.f;
    Data.cPowerAttackNormalChance = iAIDefaultPowerAttackNormalChance.uValue.b;
    Data.cPowerAttackForwardChance = iAIDefaultPowerAttackForwardChance.uValue.b;
    Data.cPowerAttackBackwardChance = iAIDefaultPowerAttackBackwardChance.uValue.b;
    Data.cPowerAttackLeftChance = iAIDefaultPowerAttackLeftChance.uValue.b;
    Data.cPowerAttackRightChance = iAIDefaultPowerAttackRightChance.uValue.b;
    Data.fHoldMinTime = fAIDefaultHoldMinTime.uValue.f;
    Data.fHoldMaxTime = fAIDefaultHoldMaxTime.uValue.f;
    Data.fOptimalRangeMult = fAIDefaultOptimalRangeMult.uValue.f;
    Data.fMaximumRangeMult = fAIDefaultMaximumRangeMult.uValue.f;
    Data.fSwitchToMeleeDistance = fAIDefaultSwitchToMeleeDistance.uValue.f;
    Data.fSwitchToRangedDistance = fAIDefaultSwitchToRangedDistance.uValue.f;
    Data.fBuffStandoffDistance = fAIDefaultBuffStandoffDistance.uValue.f;
    Data.fRangedStandoffDistance = fAIDefaultRangedStandoffDistance.uValue.f;
    Data.fGroupStandoffDistance = fAIDefaultGroupStandoffDistance.uValue.f;
    Data.cRushingAttackPercentChance = iAIDefaultRushingAttackPercentChance.uValue.b;
    Data.fRushingAttackDistanceMult = fAIDefaultRushingAttackDistanceMult.uValue.f;
    Data.cFlags = 0;
    Data.uNewFlags = 0;
    pAdvancedData = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A96C0 XB1.2.1 0x821DA2C8 PC1.2 0x004A9430 PC1.1 0x004A1E50 PC1.0 0x004A1FA0 XB1.0 ?.
void TESCombatStyle::ClearData()
{
    if (pAdvancedData)
    {
        delete pAdvancedData;
        pAdvancedData = 0;
    }
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9B70 XB1.2.1 0x821DA318 PC1.2 F0x004AEFE0 PC1.1 0x004A1E80 PC1.0 0x004A7160 XB1.0 ?.
void TESCombatStyle::InitItem()
{
    if (!GetInitialized())
        SetInitialized(1);
}

#ifdef XENON
// Byte-swaps the little-endian file data; the char fields need no swap.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821DB398 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void CombatStyleData::Endian()
{
    NiEndian::Swap32((char*)&fDodgeLeftRightMinTime, 1);
    NiEndian::Swap32((char*)&fDodgeLeftRightMaxTime, 1);
    NiEndian::Swap32((char*)&fDodgeForwardMinTime, 1);
    NiEndian::Swap32((char*)&fDodgeForwardMaxTime, 1);
    NiEndian::Swap32((char*)&fDodgeBackwardMinTime, 1);
    NiEndian::Swap32((char*)&fDodgeBackwardMaxTime, 1);
    NiEndian::Swap32((char*)&fIdleMinTime, 1);
    NiEndian::Swap32((char*)&fIdleMaxTime, 1);
    NiEndian::Swap32((char*)&fAttackDuringRecoilStaggerBonus, 1);
    NiEndian::Swap32((char*)&fAttackDuringUnconsciousBonus, 1);
    NiEndian::Swap32((char*)&fAttackHandBonus, 1);
    NiEndian::Swap32((char*)&fPowerAttackRecoilStaggerBonus, 1);
    NiEndian::Swap32((char*)&fPowerAttackUnconsciousBonus, 1);
    NiEndian::Swap32((char*)&fHoldMinTime, 1);
    NiEndian::Swap32((char*)&fHoldMaxTime, 1);
    NiEndian::Swap32((char*)&fOptimalRangeMult, 1);
    NiEndian::Swap32((char*)&fMaximumRangeMult, 1);
    NiEndian::Swap32((char*)&fSwitchToMeleeDistance, 1);
    NiEndian::Swap32((char*)&fSwitchToRangedDistance, 1);
    NiEndian::Swap32((char*)&fBuffStandoffDistance, 1);
    NiEndian::Swap32((char*)&fRangedStandoffDistance, 1);
    NiEndian::Swap32((char*)&fGroupStandoffDistance, 1);
    NiEndian::Swap32((char*)&fRushingAttackDistanceMult, 1);
    NiEndian::Swap32((char*)&uNewFlags, 1);
}
#endif

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ABBC0 XB1.2.1 0x821DA338 PC1.2 0x004AB8D0 PC1.1 0x004A3F90 PC1.0 0x004A40E0 XB1.0 ?.
bool TESCombatStyle::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CSTY_ID)
        return false;
    ClearData();
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
    {
        switch (echunkid)
        {
        case 'DTSC':
            memset(&Data, 0, sizeof(Data));
            this->Data.fOptimalRangeMult = 1.0f;
            Data.fMaximumRangeMult = 1.0f;
            Data.fSwitchToMeleeDistance = fAIDefaultSwitchToMeleeDistance.uValue.f;
            Data.fSwitchToRangedDistance = fAIDefaultSwitchToRangedDistance.uValue.f;
            Data.fBuffStandoffDistance = fAIDefaultBuffStandoffDistance.uValue.f;
            Data.fRangedStandoffDistance = fAIDefaultRangedStandoffDistance.uValue.f;
            Data.fGroupStandoffDistance = fAIDefaultGroupStandoffDistance.uValue.f;
            Data.cRushingAttackPercentChance = iAIDefaultRushingAttackPercentChance.uValue.b;
            Data.fRushingAttackDistanceMult = fAIDefaultRushingAttackDistanceMult.uValue.f;
            apFile->GetChunkData(&Data, sizeof(Data));
#ifdef XENON
            Data.Endian();
#endif
            if (Data.fSwitchToMeleeDistance <= 0)
                Data.fSwitchToMeleeDistance = fAIDefaultSwitchToMeleeDistance.uValue.f;
            if (Data.fSwitchToRangedDistance <= 0)
                Data.fSwitchToRangedDistance = fAIDefaultSwitchToRangedDistance.uValue.f;
            if ((SInt8)Data.cRushingAttackPercentChance <= 0)
                Data.cRushingAttackPercentChance = iAIDefaultRushingAttackPercentChance.uValue.b;
            if (Data.fRushingAttackDistanceMult <= 0)
                Data.fRushingAttackDistanceMult = fAIDefaultRushingAttackDistanceMult.uValue.f;
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'DASC':
            if (pAdvancedData)
            {
                delete pAdvancedData;
                pAdvancedData = 0;
            }
            pAdvancedData = new AdvancedCombatStyleData;
            apFile->GetChunkData(pAdvancedData, sizeof(AdvancedCombatStyleData));
#ifdef XENON
            pAdvancedData->Endian();
#endif
            SetFlag(USE_ADVANCED_SETTINGS, true);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9B90 XB1.2.1 0x821DA6C0 PC1.2 0x004A98A0 PC1.1 0x004A4180 PC1.0 0x004A42D0 XB1.0 ?.
void TESCombatStyle::Save()
{
    StartForm();
    AddChunk(CSTD_ID, &Data, sizeof(Data));
    if (IsFlagSet(USE_ADVANCED_SETTINGS))
    {
        if (pAdvancedData)
            AddChunk(CSAD_ID, pAdvancedData, 0x54);
        else
            SetFlag(USE_ADVANCED_SETTINGS, false);
    }
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ABDA0 XB1.2.1 0x821DA758 PC1.2 0x004ABAB0 PC1.1 0x004A41E0 PC1.0 0x004A4330 XB1.0 ?.
void TESCombatStyle::Copy(TESForm* apCopy)
{
    TESCombatStyle* pcopy = dynamic_cast<TESCombatStyle*>(apCopy);
    if (!pcopy)
        return;
    CopyAllComponents(pcopy);
    memcpy(&Data, pcopy->GetData(), sizeof(Data));
    if (pcopy->pAdvancedData)
    {
        if (!pAdvancedData)
            pAdvancedData = new AdvancedCombatStyleData();
        memcpy(pAdvancedData, pcopy->pAdvancedData, sizeof(*pAdvancedData));
    }
    else
    {
        if (pAdvancedData)
            delete pAdvancedData;
        pAdvancedData = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051F0A0 XB1.2.1 0x821DB518 PC1.2 0x004A94B0 PC1.1 0x004A1FE0 PC1.0 0x004A2120 XB1.0 ?.
float TESCombatStyle::GetIdleMaxTime()
{
    return Data.fIdleMaxTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00799EA0 XB1.2.1 0x821DB520 PC1.2 0x0093BAF0 PC1.1 0x004A1FF0 PC1.0 0x00948F90 XB1.0 ?.
char TESCombatStyle::GetBlockChance()
{
    return Data.cBlockChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF100 XB1.2.1 0x821DB528 PC1.2 0x004AEE10 PC1.1 0x004A2000 PC1.0 0x004A2130 XB1.0 ?.
char TESCombatStyle::GetAttackChance()
{
    return Data.cAttackChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9760 XB1.2.1 0x821DB530 PC1.2 0x004A94C0 PC1.1 0x004A2010 PC1.0 0x004A2140 XB1.0 ?.
float TESCombatStyle::GetAttackDuringRecoilStaggerBonus()
{
    return Data.fAttackDuringRecoilStaggerBonus;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9770 XB1.2.1 0x821DB538 PC1.2 0x004A94D0 PC1.1 0x004A2020 PC1.0 0x004A2150 XB1.0 ?.
float TESCombatStyle::GetAttackDuringUnconsciousBonus()
{
    return Data.fAttackDuringUnconsciousBonus;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9780 XB1.2.1 0x821DB540 PC1.2 0x004AEEA0 PC1.1 0x004A2030 PC1.0 0x004A2160 XB1.0 ?.
float TESCombatStyle::GetAttackHandBonus()
{
    return Data.fAttackHandBonus;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9790 XB1.2.1 0x821DB548 PC1.2 0x004A94E0 PC1.1 0x004A2040 PC1.0 0x004A2170 XB1.0 ?.
char TESCombatStyle::GetPowerAttackChance()
{
    return Data.cPowerAttackChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97A0 XB1.2.1 0x821DB550 PC1.2 0x004AEEC0 PC1.1 0x004A2050 PC1.0 0x004A2180 XB1.0 ?.
float TESCombatStyle::GetPowerAttackRecoilStaggerBonus()
{
    return Data.fPowerAttackRecoilStaggerBonus;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97B0 XB1.2.1 0x821DB558 PC1.2 0x004A94F0 PC1.1 0x004A2060 PC1.0 0x004A2190 XB1.0 ?.
float TESCombatStyle::GetPowerAttackUnconsciousBonus()
{
    return Data.fPowerAttackUnconsciousBonus;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97C0 XB1.2.1 0x821DB560 PC1.2 0x004A9500 PC1.1 0x004A2070 PC1.0 0x004A21A0 XB1.0 ?.
char TESCombatStyle::GetPowerAttackNormalChance()
{
    return Data.cPowerAttackNormalChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97D0 XB1.2.1 0x821DB568 PC1.2 0x004A9510 PC1.1 0x004A2080 PC1.0 0x004A21B0 XB1.0 ?.
char TESCombatStyle::GetPowerAttackForwardChance()
{
    return Data.cPowerAttackForwardChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97E0 XB1.2.1 0x821DB570 PC1.2 0x004A9520 PC1.1 0x004A2090 PC1.0 0x004A21C0 XB1.0 ?.
char TESCombatStyle::GetPowerAttackBackwardChance()
{
    return Data.cPowerAttackBackwardChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A97F0 XB1.2.1 0x821DB578 PC1.2 0x004A9530 PC1.1 0x004A20A0 PC1.0 0x004A21D0 XB1.0 ?.
char TESCombatStyle::GetPowerAttackLeftChance()
{
    return Data.cPowerAttackLeftChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9800 XB1.2.1 0x821DB580 PC1.2 0x004A9540 PC1.1 0x004A20B0 PC1.0 0x004A21E0 XB1.0 ?.
char TESCombatStyle::GetPowerAttackRightChance()
{
    return Data.cPowerAttackRightChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9EE0 XB1.2.1 0x821DB588 PC1.2 0x004B9C50 PC1.1 0x004B1230 PC1.0 0x004A21F0 XB1.0 ?.
float TESCombatStyle::GetHoldMinTime()
{
    return Data.fHoldMinTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9810 XB1.2.1 0x821DB590 PC1.2 0x004A9550 PC1.1 0x004A20C0 PC1.0 0x004A2200 XB1.0 ?.
float TESCombatStyle::GetHoldMaxTime()
{
    return Data.fHoldMaxTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9820 XB1.2.1 0x821DB598 PC1.2 0x004A9560 PC1.1 0x004A20D0 PC1.0 0x004A2210 XB1.0 ?.
float TESCombatStyle::GetOptimalRangeMult()
{
    return Data.fOptimalRangeMult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F60 XB1.2.1 0x821DB5A0 PC1.2 F0x00607240 PC1.1 0x004A20E0 PC1.0 0x004A2220 XB1.0 ?.
float TESCombatStyle::GetMaximumRangeMult()
{
    return Data.fMaximumRangeMult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9830 XB1.2.1 0x821DB5A8 PC1.2 0x004A9570 PC1.1 0x004A20F0 PC1.0 0x004A2230 XB1.0 ?.
float TESCombatStyle::GetSwitchToMeleeDistance()
{
    return Data.fSwitchToMeleeDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9840 XB1.2.1 0x821DB5B0 PC1.2 0x004A9580 PC1.1 0x004A2100 PC1.0 0x004A2240 XB1.0 ?.
float TESCombatStyle::GetSwitchToRangedDistance()
{
    return Data.fSwitchToRangedDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9850 XB1.2.1 0x821DB5B8 PC1.2 0x004A9590 PC1.1 0x004A2110 PC1.0 0x004A2250 XB1.0 ?.
float TESCombatStyle::GetBuffStandoffDistance()
{
    return Data.fBuffStandoffDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9860 XB1.2.1 0x821DB5C0 PC1.2 0x004A95A0 PC1.1 0x004A2120 PC1.0 0x004A2260 XB1.0 ?.
float TESCombatStyle::GetRangedStandoffDistance()
{
    return Data.fRangedStandoffDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9870 XB1.2.1 0x821DB5C8 PC1.2 0x004A95B0 PC1.1 0x004A2130 PC1.0 0x004A2270 XB1.0 ?.
float TESCombatStyle::GetGroupStandoffDistance()
{
    return Data.fGroupStandoffDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9880 XB1.2.1 0x821DB5D0 PC1.2 0x004A95C0 PC1.1 0x004A2140 PC1.0 0x004A2280 XB1.0 ?.
char TESCombatStyle::GetRushingAttackPercentChance()
{
    return Data.cRushingAttackPercentChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9890 XB1.2.1 0x821DB5D8 PC1.2 0x00629100 PC1.1 0x0061B990 PC1.0 0x004A2290 XB1.0 ?.
float TESCombatStyle::GetRushingAttackDistanceMult()
{
    return Data.fRushingAttackDistanceMult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A98A0 XB1.2.1 0x821DBEC8 PC1.2 0x004A95D0 PC1.1 0x004A2540 PC1.0 0x004A2690 XB1.0 ?.
bool TESCombatStyle::IsFlagSet(CombatStyleFlags aeFlag)
{
    return (Data.cFlags & aeFlag) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A98B0 XB1.2.1 0x821DBEE0 PC1.2 0x004A95E0 PC1.1 0x004A2550 PC1.0 0x004A26A0 XB1.0 ?.
bool TESCombatStyle::IsFlagSet(NewCombatStyleFlags aeFlag)
{
    return (Data.uNewFlags & aeFlag) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9CB0 XB1.2.1 0x821DB5E0 PC1.2 0x004A99C0 PC1.1 0x004A2150 PC1.0 0x004A22A0 XB1.0 ?.
float TESCombatStyle::GetDodgeFatigueMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeFatigueMult;
    else
        value = fAIDefaultDodgeFatigueMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9CF0 XB1.2.1 0x821DB658 PC1.2 0x004A9A00 PC1.1 0x004A2180 PC1.0 0x004A22D0 XB1.0 ?.
float TESCombatStyle::GetDodgeFatigueBase()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeFatigueBase;
    else
        value = fAIDefaultDodgeFatigueBase.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9D30 XB1.2.1 0x821DB6D0 PC1.2 0x004A9A40 PC1.1 0x004A21B0 PC1.0 0x004A2300 XB1.0 ?.
float TESCombatStyle::GetDodgeSpeedBase()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeSpeedBase;
    else
        value = fAIDefaultDodgeSpeedBase.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9D70 XB1.2.1 0x821DB748 PC1.2 0x004A9A80 PC1.1 0x004A21E0 PC1.0 0x004A2330 XB1.0 ?.
float TESCombatStyle::GetDodgeSpeedMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeSpeedMult;
    else
        value = fAIDefaultDodgeSpeedMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9DB0 XB1.2.1 0x821DB7C0 PC1.2 0x004A9AC0 PC1.1 0x004A2210 PC1.0 0x004A2360 XB1.0 ?.
float TESCombatStyle::GetDodgeDuringAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeDuringAttackMult;
    else
        value = fAIDefaultDodgeDuringAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9DF0 XB1.2.1 0x821DB838 PC1.2 0x004A9B00 PC1.1 0x004A2240 PC1.0 0x004A2390 XB1.0 ?.
float TESCombatStyle::GetDodgeNoAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeNoAttackMult;
    else
        value = fAIDefaultDodgeNoAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9E30 XB1.2.1 0x821DB8B0 PC1.2 0x004A9B40 PC1.1 0x004A2270 PC1.0 0x004A23C0 XB1.0 ?.
float TESCombatStyle::GetDodgeBackDuringAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeBackDuringAttackMult;
    else
        value = fAIDefaultDodgeBackDuringAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9E70 XB1.2.1 0x821DB928 PC1.2 0x004A9B80 PC1.1 0x004A22A0 PC1.0 0x004A23F0 XB1.0 ?.
float TESCombatStyle::GetDodgeBackNoAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeBackNoAttackMult;
    else
        value = fAIDefaultDodgeBackNoAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9EB0 XB1.2.1 0x821DB9A0 PC1.2 0x004A9BC0 PC1.1 0x004A22D0 PC1.0 0x004A2420 XB1.0 ?.
float TESCombatStyle::GetDodgeForwardWhileAttackingMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeForwardWhileAttackingMult;
    else
        value = fAIDefaultDodgeForwardWhileAttackingMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9EF0 XB1.2.1 0x821DBA18 PC1.2 0x004A9C00 PC1.1 0x004A2300 PC1.0 0x004A2450 XB1.0 ?.
float TESCombatStyle::GetDodgeForwardNotAttackingMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fDodgeForwardNotAttackingMult;
    else
        value = fAIDefaultDodgeForwardNotAttackingMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9F30 XB1.2.1 0x821DBA90 PC1.2 0x004A9C40 PC1.1 0x004A2330 PC1.0 0x004A2480 XB1.0 ?.
float TESCombatStyle::GetBlockSkillMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fBlockSkillMult;
    else
        value = fAIDefaultBlockSkillMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9F70 XB1.2.1 0x821DBB08 PC1.2 0x004A9C80 PC1.1 0x004A2360 PC1.0 0x004A24B0 XB1.0 ?.
float TESCombatStyle::GetBlockSkillBase()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fBlockSkillBase;
    else
        value = fAIDefaultBlockSkillBase.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9FB0 XB1.2.1 0x821DBB80 PC1.2 0x004A9CC0 PC1.1 0x004A2390 PC1.0 0x004A24E0 XB1.0 ?.
float TESCombatStyle::GetBlockDuringAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fBlockDuringAttackMult;
    else
        value = fAIDefaultBlockDuringAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9FF0 XB1.2.1 0x821DBBF8 PC1.2 0x004A9D00 PC1.1 0x004A23C0 PC1.0 0x004A2510 XB1.0 ?.
float TESCombatStyle::GetBlockNoAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fBlockNoAttackMult;
    else
        value = fAIDefaultBlockNoAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA030 XB1.2.1 ? PC1.2 0x004A9D40 PC1.1 0x004A23F0 PC1.0 0x004A2540 XB1.0 ?.
float TESCombatStyle::GetAttackSkillMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fAttackSkillMult;
    else
        value = fAIDefaultAttackSkillMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA070 XB1.2.1 ? PC1.2 0x004A9D80 PC1.1 0x004A2420 PC1.0 0x004A2570 XB1.0 ?.
float TESCombatStyle::GetAttackSkillBase()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fAttackSkillBase;
    else
        value = fAIDefaultAttackSkillBase.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA0B0 XB1.2.1 0x821DBC70 PC1.2 0x004A9DC0 PC1.1 0x004A2450 PC1.0 0x004A25A0 XB1.0 ?.
float TESCombatStyle::GetAttackDuringAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fAttackDuringAttackMult;
    else
        value = fAIDefaultAttackDuringAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA0F0 XB1.2.1 0x821DBCE8 PC1.2 0x004A9E00 PC1.1 0x004A2480 PC1.0 0x004A25D0 XB1.0 ?.
float TESCombatStyle::GetAttackDuringBlockMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fAttackDuringBlockMult;
    else
        value = fAIDefaultAttackDuringBlockMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA130 XB1.2.1 0x821DBD60 PC1.2 0x004A9E40 PC1.1 0x004A24B0 PC1.0 0x004A2600 XB1.0 ?.
float TESCombatStyle::GetAttackNoAttackMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fAttackNoAttackMult;
    else
        value = fAIDefaultAttackNoAttackMult.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA170 XB1.2.1 0x821DBDD8 PC1.2 0x004A9E80 PC1.1 0x004A24E0 PC1.0 0x004A2630 XB1.0 ?.
float TESCombatStyle::GetPowerAttackFatigueBase()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fPowerAttackFatigueBase;
    else
        value = fAIDefaultPowerAttackFatigueBase.uValue.f;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA1B0 XB1.2.1 0x821DBE50 PC1.2 0x004A9EC0 PC1.1 0x004A2510 PC1.0 0x004A2660 XB1.0 ?.
float TESCombatStyle::GetPowerAttackFatigueMult()
{
    float value;
    if (IsFlagSet(USE_ADVANCED_SETTINGS) && pAdvancedData)
        value = pAdvancedData->fPowerAttackFatigueMult;
    else
        value = fAIDefaultPowerAttackFatigueMult.uValue.f;
    return value;
}

extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
// Draws the combat style debug page of the reference: the melee and power attack decisions in the left column,
// the maneuver decisions and flags in the right column and the advanced settings below them; each value shows the
// default style's value when it differs.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AA1F0 XB1.2.1 ? PC1.2 0x004A9F00 PC1.1 0x004A2620 PC1.0 0x004A2770 XB1.0 ?.
void TESCombatStyle::DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apYLeft, SInt32* apYRight)
{
    char acValue[2][0x34];
    char acLine[0xC8];
    SInt32 iY = *apYLeft;
    SInt32 iYRight = *apYRight;
    float fLeft = (float)iDebugTextLeftRightOffset.uValue.i;
    float fRight = (float)(0x500 - iDebugTextLeftRightOffset.uValue.i);
    float fMiddle = (fRight - fLeft) * 0.5f + fLeft;
    TESCombatStyle* pDefault = TESCombatStyle::GetDefaultCombatStyle();
    Actor* pActor = dynamic_cast<Actor*>(apRef);
    if (!pActor)
    {
        Interface::Print("COMBAT STYLE: Current ref is not an actor.", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else if (pActor->IsPc())
    {
        Interface::Print("COMBAT STYLE: Current ref is the Player.", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else
    {
        TESCombatStyle* pStyle = pActor->GetCombatStyle();
        sprintf(acLine, "COMBAT STYLE: %s", pStyle == pDefault ? " (default)" : pStyle->GetFormEditorID());
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        Interface::Print("MELEE DECISION", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetDodgeChance(), (SInt8)pDefault->GetDodgeChance());
        sprintf(acLine, "Block %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetAttackChance(), (SInt8)pDefault->GetAttackChance());
        sprintf(acLine, "Attack %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetAttackDuringRecoilStaggerBonus(),
        pDefault->GetAttackDuringRecoilStaggerBonus());
        sprintf(acLine, "Recoil/Stagger Bonus to Attack: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetAttackDuringUnconsciousBonus(),
        pDefault->GetAttackDuringUnconsciousBonus());
        sprintf(acLine, "Unconscious Bonus to Attack: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetAttackHandBonus(), pDefault->GetAttackHandBonus());
        sprintf(acLine, "Hand-to-Hand Bonus to Attack: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        Interface::Print("POWER ATTACKS", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetPowerAttackChance(),
        (SInt8)pDefault->GetPowerAttackChance());
        sprintf(acLine, "Power Attack %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetPowerAttackRecoilStaggerBonus(),
        pDefault->GetPowerAttackRecoilStaggerBonus());
        sprintf(acLine, "Recoil/Stagger Bonus to Power Attack: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetPowerAttackUnconsciousBonus(),
        pDefault->GetPowerAttackUnconsciousBonus());
        sprintf(acLine, "Unconscious Bonus to Power Attack: %s", acValue[0]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        if (pStyle->IsFlagSet(TESCombatStyle::USE_PA_PERCENT_CHANCE))
        {
            Interface::Print("Choose Power Attacks using %%Chance.", fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetPowerAttackNormalChance(),
            (SInt8)pDefault->GetPowerAttackNormalChance());
            sprintf(acLine, "Normal: %s", acValue[0]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetPowerAttackForwardChance(),
            (SInt8)pDefault->GetPowerAttackForwardChance());
            pStyle->BuildValueString(acValue[1], (SInt8)pStyle->GetPowerAttackBackwardChance(),
            (SInt8)pDefault->GetPowerAttackBackwardChance());
            sprintf(acLine, "Forward: %s Back: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetPowerAttackLeftChance(),
            (SInt8)pDefault->GetPowerAttackLeftChance());
            pStyle->BuildValueString(acValue[1], (SInt8)pStyle->GetPowerAttackRightChance(),
            (SInt8)pDefault->GetPowerAttackRightChance());
            sprintf(acLine, "Left: %s Right: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        }
        else
            Interface::Print("Choose Power Attacks using Movement.", fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetHoldMinTime(), pDefault->GetHoldMinTime());
        pStyle->BuildValueString(acValue[1], pStyle->GetHoldMaxTime(), pDefault->GetHoldMaxTime());
        sprintf(acLine, "Hold Timer Min: %s Max: %s", acValue[0], acValue[1]);
        Interface::Print(acLine, fLeft, (float)iY, 1, -1);
        iY += aiLineHeight;
        Interface::Print("MANEUVER DECISION", fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetDodgeChance(), (SInt8)pDefault->GetDodgeChance());
        sprintf(acLine, "Dodge %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetDodgeLeftRightChance(),
        (SInt8)pDefault->GetDodgeLeftRightChance());
        sprintf(acLine, "Dodge Left/Right %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], (SInt8)pStyle->GetAcrobaticDodgeChance(),
        (SInt8)pDefault->GetAcrobaticDodgeChance());
        sprintf(acLine, "Acrobatic Dodge %%Chance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetIdleMinTime(), pDefault->GetIdleMinTime());
        pStyle->BuildValueString(acValue[1], pStyle->GetIdleMaxTime(), pDefault->GetIdleMaxTime());
        sprintf(acLine, "Idle Timer Min: %s Max: %s", acValue[0], acValue[1]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetDodgeLeftRightMinTime(), pDefault->GetDodgeLeftRightMinTime());
        pStyle->BuildValueString(acValue[1], pStyle->GetDodgeLeftRightMaxTime(), pDefault->GetDodgeLeftRightMaxTime());
        sprintf(acLine, "Dodge L/R Timer Min: %s Max: %s", acValue[0], acValue[1]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetDodgeForwardMinTime(), pDefault->GetDodgeForwardMinTime());
        pStyle->BuildValueString(acValue[1], pStyle->GetDodgeForwardMaxTime(), pDefault->GetDodgeForwardMaxTime());
        sprintf(acLine, "Dodge Forward Timer Min: %s Max: %s", acValue[0], acValue[1]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetDodgeBackwardMinTime(), pDefault->GetDodgeBackwardMinTime());
        pStyle->BuildValueString(acValue[1], pStyle->GetDodgeBackwardMaxTime(), pDefault->GetDodgeBackwardMaxTime());
        sprintf(acLine, "Dodge Back Timer Min: %s Max: %s", acValue[0], acValue[1]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetOptimalRangeMult(), pDefault->GetOptimalRangeMult());
        sprintf(acLine, "Optimal Range Mult: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetMaximumRangeMult(), pDefault->GetMaximumRangeMult());
        sprintf(acLine, "Maximum Range Mult: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetSwitchToMeleeDistance(), pDefault->GetSwitchToMeleeDistance());
        sprintf(acLine, "Switch to Melee Distance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetSwitchToRangedDistance(), pDefault->GetSwitchToRangedDistance());
        sprintf(acLine, "Switch to Ranged Distance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetBuffStandoffDistance(), pDefault->GetBuffStandoffDistance());
        sprintf(acLine, "Buff Standoff Distance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetRangedStandoffDistance(), pDefault->GetRangedStandoffDistance());
        sprintf(acLine, "Ranged Standoff Distance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        pStyle->BuildValueString(acValue[0], pStyle->GetGroupStandoffDistance(), pDefault->GetGroupStandoffDistance());
        sprintf(acLine, "GroupStandoff Distance: %s", acValue[0]);
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        strcpy(acLine, pStyle->IsFlagSet(TESCombatStyle::PREFER_RANGED) ? "Prefers Ranged Attacks"
            : "No Ranged Preference");
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        strcpy(acLine, pStyle->IsFlagSet(TESCombatStyle::YIELD_ENABLED) ? "Yield Enabled" : "Yield Disabled");
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        strcpy(acLine, pStyle->IsFlagSet(TESCombatStyle::FLEE_DISABLED) ? "Flee Disabled" : "Flee Enabled");
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        strcpy(acLine, pStyle->IsFlagSet(TESCombatStyle::REJECT_YIELD) ? "Rejects Yields"
            : "Accepts Yields");
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        strcpy(acLine, pStyle->IsFlagSet(TESCombatStyle::IGNORE_ALLIES_IN_AREA)
            ? "Ignores allies in range of area effects" : "Won't cast area effects if allies are in range");
        Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
        iYRight += aiLineHeight;
        if (pStyle->IsFlagSet(TESCombatStyle::USE_ADVANCED_SETTINGS))
        {
            iY += aiLineHeight;
            Interface::Print("ADVANCED SETTINGS", fMiddle, (float)iY, 2, -1);
            iY += aiLineHeight;
            iYRight = iY;
            pStyle->BuildValueString(acValue[0], pStyle->GetBlockSkillBase(), pDefault->GetBlockSkillBase());
            pStyle->BuildValueString(acValue[1], pStyle->GetBlockSkillMult(), pDefault->GetBlockSkillMult());
            sprintf(acLine, "Block Skill Modifier Base: %s Mult: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetAttackSkillBase(), pDefault->GetAttackSkillBase());
            pStyle->BuildValueString(acValue[1], pStyle->GetAttackSkillMult(), pDefault->GetAttackSkillMult());
            sprintf(acLine, "Attack Skill Modifier Base: %s Mult: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetPowerAttackFatigueBase(), pDefault->GetPowerAttackFatigueBase());
            pStyle->BuildValueString(acValue[1], pStyle->GetPowerAttackFatigueMult(), pDefault->GetPowerAttackFatigueMult());
            sprintf(acLine, "Power Att. Fatigue Modifier Base: %s Mult: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetAttackDuringAttackMult(), pDefault->GetAttackDuringAttackMult());
            sprintf(acLine, "Attack While Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetAttackNoAttackMult(), pDefault->GetAttackNoAttackMult());
            sprintf(acLine, "Attack Not Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetBlockDuringAttackMult(), pDefault->GetBlockDuringAttackMult());
            sprintf(acLine, "Block While Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetBlockNoAttackMult(), pDefault->GetBlockNoAttackMult());
            sprintf(acLine, "Block Not Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fLeft, (float)iY, 1, -1);
            iY += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeFatigueBase(), pDefault->GetDodgeFatigueBase());
            pStyle->BuildValueString(acValue[1], pStyle->GetDodgeFatigueMult(), pDefault->GetDodgeFatigueMult());
            sprintf(acLine, "Dodge Fatigue Modifier Base: %s Mult: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeSpeedBase(), pDefault->GetDodgeSpeedBase());
            pStyle->BuildValueString(acValue[1], pStyle->GetDodgeSpeedMult(), pDefault->GetDodgeSpeedMult());
            sprintf(acLine, "Encumbered Speed Modifier Base: %s Mult: %s", acValue[0], acValue[1]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeDuringAttackMult(), pDefault->GetDodgeDuringAttackMult());
            sprintf(acLine, "Dodge While Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeNoAttackMult(), pDefault->GetDodgeNoAttackMult());
            sprintf(acLine, "Dodge Not Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeBackDuringAttackMult(),
                pDefault->GetDodgeBackDuringAttackMult());
            sprintf(acLine, "Dodge Back While Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeBackNoAttackMult(), pDefault->GetDodgeBackNoAttackMult());
            sprintf(acLine, "Dodge Back Not Under Attack Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeForwardWhileAttackingMult(),
                pDefault->GetDodgeForwardWhileAttackingMult());
            sprintf(acLine, "Dodge Forward While Attacking Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            pStyle->BuildValueString(acValue[0], pStyle->GetDodgeForwardNotAttackingMult(),
                pDefault->GetDodgeForwardNotAttackingMult());
            sprintf(acLine, "Dodge Forward Not Attacking Mult: %s", acValue[0]);
            Interface::Print(acLine, fRight, (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
        }
    }
    *apYLeft = iY;
    *apYRight = iY > iYRight ? iY : iYRight;
}

// FUNCTION PC1.2.1 0x004ABB40 XB1.2.1 0x829E2870 PC1.2 0x004AB850 PC1.1 0x004A4AD0 PC1.0 0x004A4C20 XB1.0 ?.
TESCombatStyle::TESCombatStyle()
{
    SetFormType(CSTY_ID);
    InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ABE50 XB1.2.1 0x821DA848 PC1.2 0x004ABB60 PC1.1 0x004A42A0 PC1.0 0x004A43F0 XB1.0 ?.
bool TESCombatStyle::Compare(TESForm* apCompare)
{
    TESCombatStyle* pcomp = dynamic_cast<TESCombatStyle*>(apCompare);
    if (!pcomp)
        return true;
    if (CompareAllComponents(pcomp))
        return true;
    {
        if (GetDodgeChance() != pcomp->GetDodgeChance())
            return true;
        if (GetAcrobaticDodgeChance() != pcomp->GetAcrobaticDodgeChance())
            return true;
        if (GetDodgeLeftRightChance() != pcomp->GetDodgeLeftRightChance())
            return true;
        if (GetDodgeLeftRightMinTime() != pcomp->GetDodgeLeftRightMinTime())
            return true;
        if (GetDodgeLeftRightMaxTime() != pcomp->GetDodgeLeftRightMaxTime())
            return true;
        if (GetDodgeForwardMinTime() != pcomp->GetDodgeForwardMinTime())
            return true;
        if (GetDodgeForwardMaxTime() != pcomp->GetDodgeForwardMaxTime())
            return true;
        if (GetDodgeBackwardMinTime() != pcomp->GetDodgeBackwardMinTime())
            return true;
        if (GetDodgeBackwardMaxTime() != pcomp->GetDodgeBackwardMaxTime())
            return true;
        if (GetIdleMinTime() != pcomp->GetIdleMinTime())
            return true;
        if (GetIdleMaxTime() != pcomp->GetIdleMaxTime())
            return true;
        if (GetBlockChance() != pcomp->GetBlockChance())
            return true;
        if (GetAttackChance() != pcomp->GetAttackChance())
            return true;
        if (GetAttackDuringRecoilStaggerBonus() != pcomp->GetAttackDuringRecoilStaggerBonus())
            return true;
        if (GetAttackDuringUnconsciousBonus() != pcomp->GetAttackDuringUnconsciousBonus())
            return true;
        if (GetAttackHandBonus() != pcomp->GetAttackHandBonus())
            return true;
        if (GetPowerAttackChance() != pcomp->GetPowerAttackChance())
            return true;
        if (GetPowerAttackRecoilStaggerBonus() != pcomp->GetPowerAttackRecoilStaggerBonus())
            return true;
        if (GetPowerAttackUnconsciousBonus() != pcomp->GetPowerAttackUnconsciousBonus())
            return true;
        if (GetPowerAttackNormalChance() != pcomp->GetPowerAttackNormalChance())
            return true;
        if (GetPowerAttackForwardChance() != pcomp->GetPowerAttackForwardChance())
            return true;
        if (GetPowerAttackBackwardChance() != pcomp->GetPowerAttackBackwardChance())
            return true;
        if (GetPowerAttackLeftChance() != pcomp->GetPowerAttackLeftChance())
            return true;
        if (GetPowerAttackRightChance() != pcomp->GetPowerAttackRightChance())
            return true;
        if (GetHoldMinTime() != pcomp->GetHoldMinTime())
            return true;
        if (GetHoldMaxTime() != pcomp->GetHoldMaxTime())
            return true;
        if (GetOptimalRangeMult() != pcomp->GetOptimalRangeMult())
            return true;
        if (GetMaximumRangeMult() != pcomp->GetMaximumRangeMult())
            return true;
        if (GetSwitchToMeleeDistance() != pcomp->GetSwitchToMeleeDistance())
            return true;
        if (GetSwitchToRangedDistance() != pcomp->GetSwitchToRangedDistance())
            return true;
        if (GetBuffStandoffDistance() != pcomp->GetBuffStandoffDistance())
            return true;
        if (GetRangedStandoffDistance() != pcomp->GetRangedStandoffDistance())
            return true;
        if (GetGroupStandoffDistance() != pcomp->GetGroupStandoffDistance())
            return true;
        if (GetRushingAttackDistanceMult() != pcomp->GetRushingAttackDistanceMult())
            return true;
        if (GetRushingAttackPercentChance() != pcomp->GetRushingAttackPercentChance())
            return true;
        if (Data.cFlags != pcomp->Data.cFlags || Data.uNewFlags != pcomp->Data.uNewFlags)
            return true;
        if (!IsFlagSet(USE_ADVANCED_SETTINGS))
            return false;
        {
            if (GetDodgeFatigueMult() != pcomp->GetDodgeFatigueMult())
            return true;
            if (GetDodgeFatigueBase() != pcomp->GetDodgeFatigueBase())
            return true;
            if (GetDodgeSpeedBase() != pcomp->GetDodgeSpeedBase())
            return true;
            if (GetDodgeSpeedMult() != pcomp->GetDodgeSpeedMult())
            return true;
            if (GetDodgeDuringAttackMult() != pcomp->GetDodgeDuringAttackMult())
            return true;
            if (GetDodgeNoAttackMult() != pcomp->GetDodgeNoAttackMult())
            return true;
            if (GetDodgeBackDuringAttackMult() != pcomp->GetDodgeBackDuringAttackMult())
            return true;
            if (GetDodgeBackNoAttackMult() != pcomp->GetDodgeBackNoAttackMult())
            return true;
            if (GetDodgeForwardWhileAttackingMult() != pcomp->GetDodgeForwardWhileAttackingMult())
            return true;
            if (GetDodgeForwardNotAttackingMult() != pcomp->GetDodgeForwardNotAttackingMult())
            return true;
            if (GetBlockSkillMult() != pcomp->GetBlockSkillMult())
            return true;
            if (GetBlockSkillBase() != pcomp->GetBlockSkillBase())
            return true;
            if (GetBlockDuringAttackMult() != pcomp->GetBlockDuringAttackMult())
            return true;
            if (GetBlockNoAttackMult() != pcomp->GetBlockNoAttackMult())
            return true;
            if (GetAttackDuringAttackMult() != pcomp->GetAttackDuringAttackMult())
            return true;
            if (GetAttackDuringBlockMult() != pcomp->GetAttackDuringBlockMult())
            return true;
            if (GetAttackNoAttackMult() != pcomp->GetAttackNoAttackMult())
            return true;
            if (GetPowerAttackFatigueBase() != pcomp->GetPowerAttackFatigueBase())
            return true;
            if (GetPowerAttackFatigueMult() != pcomp->GetPowerAttackFatigueMult())
            return true;
        }
        return false;
    }
}

// FUNCTION PC1.2.1 0x004A9BF0 XB1.2.1 0x821DB298 PC1.2 0x004A9900 PC1.1 0x004A1EA0 PC1.0 0x004A1FD0 XB1.0 ?.
AdvancedCombatStyleData::AdvancedCombatStyleData() throw()
{
    fDodgeFatigueMult = fAIDefaultDodgeFatigueMult.uValue.f;
    fDodgeFatigueBase = fAIDefaultDodgeFatigueBase.uValue.f;
    fDodgeSpeedBase = fAIDefaultDodgeSpeedBase.uValue.f;
    fDodgeSpeedMult = fAIDefaultDodgeSpeedMult.uValue.f;
    fDodgeDuringAttackMult = fAIDefaultDodgeDuringAttackMult.uValue.f;
    fDodgeNoAttackMult = fAIDefaultDodgeNoAttackMult.uValue.f;
    fDodgeBackDuringAttackMult = fAIDefaultDodgeBackDuringAttackMult.uValue.f;
    fDodgeBackNoAttackMult = fAIDefaultDodgeBackNoAttackMult.uValue.f;
    fDodgeForwardWhileAttackingMult = fAIDefaultDodgeForwardWhileAttackingMult.uValue.f;
    fDodgeForwardNotAttackingMult = fAIDefaultDodgeForwardNotAttackingMult.uValue.f;
    fBlockSkillMult = fAIDefaultBlockSkillMult.uValue.f;
    fBlockSkillBase = fAIDefaultBlockSkillBase.uValue.f;
    fBlockDuringAttackMult = fAIDefaultBlockDuringAttackMult.uValue.f;
    fBlockNoAttackMult = fAIDefaultBlockNoAttackMult.uValue.f;
    fAttackSkillMult = fAIDefaultAttackSkillMult.uValue.f;
    fAttackSkillBase = fAIDefaultAttackSkillBase.uValue.f;
    fAttackDuringAttackMult = fAIDefaultAttackDuringAttackMult.uValue.f;
    fAttackNoAttackMult = fAIDefaultAttackNoAttackMult.uValue.f;
    fAttackDuringBlockMult = fAIDefaultAttackDuringBlockMult.uValue.f;
    fPowerAttackFatigueBase = fAIDefaultPowerAttackFatigueBase.uValue.f;
    fPowerAttackFatigueMult = fAIDefaultPowerAttackFatigueMult.uValue.f;
}

// Implicit constructor, emitted out of line before 1.2.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004A4B40 PC1.0 0x004A4C90 XB1.0 ? DefaultCombatStyle::DefaultCombatStyle.

// The default combat style.
// INIT PC1.2.1 0x009E11D0 XB1.2.1 0x829E2870 PC1.2 0x009E0EF0 PC1.1 0x009A9730 PC1.0 0x0099FCB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE40 XB1.2.1 0x82A18B08 PC1.2 0x00A1AB60 PC1.1 0x009F1520 PC1.0 0x009DFEA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35788 XB1.2.1 ? PC1.2 0x00B35788 PC1.1 0x00AF1C40 PC1.0 0x00ADA008 XB1.0 ?. Name src: OR PDB
DefaultCombatStyle gDefaultCombatStyle;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESCombatStyle::SetFlag(NewCombatStyleFlags aeFlag, bool abSet)
{
    if (abSet)
        Data.uNewFlags |= aeFlag;
    else
        this->Data.uNewFlags &= ~aeFlag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 F0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
void TESObjectTREE::InitItem()
{
    if (!GetInitialized())
        SetInitialized(1);
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x004A4AC0 PC1.0 0x004A4C10 XB1.0 ?.

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/XBlendSettings.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "TESShared/Havok/XBlendSettings.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include <windows.h>
#include "BSShared/BSUtilities.h"
#ifdef XENON
#include "TESShared/Settings/XSettingsFile.h"
#endif

template <class T>
T SettingT<T>::stCollection;

// Name src: EXE.
// FUNCTION PC1.2.1 0x009E44A0 XB1.2.1 ? PC1.2 0x009E41C0 PC1.1 0x009B3040 PC1.0 0x009A5260 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A1D240 XB1.2.1 ? PC1.2 0x00A1CF60 PC1.1 0x009F28F0 PC1.0 0x009E1270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11C40 XB1.2.1 ? PC1.2 0x00B11C40 PC1.1 0x00AF51B8 PC1.0 0x00ADC448 XB1.0 ? SettingT<BlendSettingCollection>::stCollection. Name src: OR PDB
template BlendSettingCollection SettingT<BlendSettingCollection>::stCollection;

namespace BlendHit
{
// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009E44B0 XB1.2.1 0x829E5FF8 PC1.2 0x009E41D0 PC1.1 0x009B3060 PC1.0 0x009A5280 XB1.0 ?.
// DEST PC1.2.1 0x00A1C6A0 XB1.2.1 0x82A19B20 PC1.2 0x00A1C3C0 PC1.1 0x009F2510 PC1.0 0x009E0E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A24 XB1.2.1 ? PC1.2 0x00B11A24 PC1.1 0x00AF53E4 PC1.0 0x00ADC62C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fGetUpTime("fGetUpTime:HIT", 1.0f);
// INIT PC1.2.1 0x009E4510 XB1.2.1 0x829E6038 PC1.2 0x009E4230 PC1.1 0x009B3080 PC1.0 0x009A52A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C6D0 XB1.2.1 0x82A19B30 PC1.2 0x00A1C3F0 PC1.1 0x009F2520 PC1.0 0x009E0EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A2C XB1.2.1 ? PC1.2 0x00B11A2C PC1.1 0x00AF537C PC1.0 0x00ADC60C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fKnockDownTime("fKnockDownTime:HIT", 0.25f);
// INIT PC1.2.1 0x009E4570 XB1.2.1 0x829E6078 PC1.2 0x009E4290 PC1.1 0x009B30A0 PC1.0 0x009A52C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C700 XB1.2.1 0x82A19B40 PC1.2 0x00A1C420 PC1.1 0x009F2530 PC1.0 0x009E0EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A34 XB1.2.1 ? PC1.2 0x00B11A34 PC1.1 0x00AF52DC PC1.0 0x00ADC584 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fMinVelGain("fMinVelGain:HIT", 0.95f);
// INIT PC1.2.1 0x009E45D0 XB1.2.1 0x829E60B8 PC1.2 0x009E42F0 PC1.1 0x009B30C0 PC1.0 0x009A52E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C730 XB1.2.1 0x82A19B50 PC1.2 0x00A1C450 PC1.1 0x009F2540 PC1.0 0x009E0EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A3C XB1.2.1 ? PC1.2 0x00B11A3C PC1.1 0x00AF54E0 PC1.0 0x00ADC72C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fMinHeirGain("fMinHeirGain:HIT", 0.3f);
// INIT PC1.2.1 0x009E4630 XB1.2.1 0x829E60F8 PC1.2 0x009E4350 PC1.1 0x009B30E0 PC1.0 0x009A5300 XB1.0 ?.
// DEST PC1.2.1 0x00A1C760 XB1.2.1 0x82A19B60 PC1.2 0x00A1C480 PC1.1 0x009F2550 PC1.0 0x009E0ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A44 XB1.2.1 ? PC1.2 0x00B11A44 PC1.1 0x00AF536C PC1.0 0x00ADC594 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fHitForceMin("fHFMin:HIT", 0.0f);
// INIT PC1.2.1 0x009E4690 XB1.2.1 0x829E6138 PC1.2 0x009E43B0 PC1.1 0x009B3100 PC1.0 0x009A5320 XB1.0 ?.
// DEST PC1.2.1 0x00A1C790 XB1.2.1 0x82A19B70 PC1.2 0x00A1C4B0 PC1.1 0x009F2560 PC1.0 0x009E0EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A4C XB1.2.1 ? PC1.2 0x00B11A4C PC1.1 0x00AF5364 PC1.0 0x00ADC67C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fHitForceMax("fHFMax:HIT", 0.0f);
// INIT PC1.2.1 0x009E46F0 XB1.2.1 0x829E6178 PC1.2 0x009E4410 PC1.1 0x009B3120 PC1.0 0x009A5340 XB1.0 ?.
// DEST PC1.2.1 0x00A1C7C0 XB1.2.1 0x82A19B80 PC1.2 0x00A1C4E0 PC1.1 0x009F2570 PC1.0 0x009E0EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A54 XB1.2.1 ? PC1.2 0x00B11A54 PC1.1 0x00AF53B4 PC1.0 0x00ADC574 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fBlockForceMin("fBFMin:HIT", 0.0f);
// INIT PC1.2.1 0x009E4750 XB1.2.1 0x829E61B8 PC1.2 0x009E4470 PC1.1 0x009B3140 PC1.0 0x009A5360 XB1.0 ?.
// DEST PC1.2.1 0x00A1C7F0 XB1.2.1 0x82A19B90 PC1.2 0x00A1C510 PC1.1 0x009F2580 PC1.0 0x009E0F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A5C XB1.2.1 ? PC1.2 0x00B11A5C PC1.1 0x00AF52CC PC1.0 0x00ADC66C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fBlockForceMax("fBFMax:HIT", 0.0f);
// INIT PC1.2.1 0x009E47B0 XB1.2.1 0x829E61F8 PC1.2 0x009E44D0 PC1.1 0x009B3160 PC1.0 0x009A5380 XB1.0 ?.
// DEST PC1.2.1 0x00A1C820 XB1.2.1 0x82A19BA0 PC1.2 0x00A1C540 PC1.1 0x009F2590 PC1.0 0x009E0F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A64 XB1.2.1 ? PC1.2 0x00B11A64 PC1.1 0x00AF5348 PC1.0 0x00ADC55C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> sHitSpot("sHitSpot:HIT", "Bip01 Spine2");
// INIT PC1.2.1 0x009E4810 XB1.2.1 0x829E6238 PC1.2 0x009E4530 PC1.1 0x009B3180 PC1.0 0x009A53A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C850 XB1.2.1 0x82A19BB0 PC1.2 0x00A1C570 PC1.1 0x009F25A0 PC1.0 0x009E0F20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A6C XB1.2.1 ? PC1.2 0x00B11A6C PC1.1 0x00AF52D4 PC1.0 0x00ADC57C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> sHitStart("sHitStart:HIT", "Bip01 Spine1");
// INIT PC1.2.1 0x009E4870 XB1.2.1 0x829E6278 PC1.2 0x009E4590 PC1.1 0x009B31A0 PC1.0 0x009A53C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C880 XB1.2.1 0x82A19BC0 PC1.2 0x00A1C5A0 PC1.1 0x009F25B0 PC1.0 0x009E0F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A74 XB1.2.1 ? PC1.2 0x00B11A74 PC1.1 0x00AF540C PC1.0 0x00ADC6BC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RHand("sRHand:HIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E48D0 XB1.2.1 0x829E62B8 PC1.2 0x009E45F0 PC1.1 0x009B31C0 PC1.0 0x009A53E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C8B0 XB1.2.1 0x82A19BD0 PC1.2 0x00A1C5D0 PC1.1 0x009F25C0 PC1.0 0x009E0F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A7C XB1.2.1 ? PC1.2 0x00B11A7C PC1.1 0x00AF5444 PC1.0 0x00ADC6B4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RForeArm("sRForeArm:HIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4930 XB1.2.1 0x829E62F8 PC1.2 0x009E4650 PC1.1 0x009B31E0 PC1.0 0x009A5400 XB1.0 ?.
// DEST PC1.2.1 0x00A1C8E0 XB1.2.1 0x82A19BE0 PC1.2 0x00A1C600 PC1.1 0x009F25D0 PC1.0 0x009E0F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A84 XB1.2.1 ? PC1.2 0x00B11A84 PC1.1 0x00AF549C PC1.0 0x00ADC6EC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RUpperArm("sRUpperArm:HIT", "0.2, 0.5");
// INIT PC1.2.1 0x009E4990 XB1.2.1 0x829E6338 PC1.2 0x009E46B0 PC1.1 0x009B3200 PC1.0 0x009A5420 XB1.0 ?.
// DEST PC1.2.1 0x00A1C910 XB1.2.1 0x82A19BF0 PC1.2 0x00A1C630 PC1.1 0x009F25E0 PC1.0 0x009E0F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A8C XB1.2.1 ? PC1.2 0x00B11A8C PC1.1 0x00AF5358 PC1.0 0x00ADC684 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LHand("sLHand:HIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E49F0 XB1.2.1 0x829E6378 PC1.2 0x009E4710 PC1.1 0x009B3220 PC1.0 0x009A5440 XB1.0 ?.
// DEST PC1.2.1 0x00A1C940 XB1.2.1 0x82A19C00 PC1.2 0x00A1C660 PC1.1 0x009F25F0 PC1.0 0x009E0F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A94 XB1.2.1 ? PC1.2 0x00B11A94 PC1.1 0x00AF544C PC1.0 0x00ADC6E4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LForeArm("sLForeArm:HIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4A50 XB1.2.1 0x829E63B8 PC1.2 0x009E4770 PC1.1 0x009B3240 PC1.0 0x009A5460 XB1.0 ?.
// DEST PC1.2.1 0x00A1C970 XB1.2.1 0x82A19C10 PC1.2 0x00A1C690 PC1.1 0x009F2600 PC1.0 0x009E0F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11A9C XB1.2.1 ? PC1.2 0x00B11A9C PC1.1 0x00AF5384 PC1.0 0x00ADC5EC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LUpperArm("sLUpperArm:HIT", "0.2, 0.5");
// INIT PC1.2.1 0x009E4AB0 XB1.2.1 0x829E63F8 PC1.2 0x009E47D0 PC1.1 0x009B3260 PC1.0 0x009A5480 XB1.0 ?.
// DEST PC1.2.1 0x00A1C9A0 XB1.2.1 0x82A19C20 PC1.2 0x00A1C6C0 PC1.1 0x009F2610 PC1.0 0x009E0F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AA4 XB1.2.1 ? PC1.2 0x00B11AA4 PC1.1 0x00AF53A8 PC1.0 0x00ADC654 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine2("sSpine2:HIT", "0.5, 0.7");
// INIT PC1.2.1 0x009E4B10 XB1.2.1 0x829E6438 PC1.2 0x009E4830 PC1.1 0x009B3280 PC1.0 0x009A54A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C9D0 XB1.2.1 0x82A19C30 PC1.2 0x00A1C6F0 PC1.1 0x009F2620 PC1.0 0x009E0FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AAC XB1.2.1 ? PC1.2 0x00B11AAC PC1.1 0x00AF548C PC1.0 0x00ADC5BC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine1("sSpine1:HIT", "0.6, 0.8");
// INIT PC1.2.1 0x009E4B70 XB1.2.1 0x829E6478 PC1.2 0x009E4890 PC1.1 0x009B32A0 PC1.0 0x009A54C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CA00 XB1.2.1 0x82A19C40 PC1.2 0x00A1C720 PC1.1 0x009F2630 PC1.0 0x009E0FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AB4 XB1.2.1 ? PC1.2 0x00B11AB4 PC1.1 0x00AF5394 PC1.0 0x00ADC694 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Body("sBody:HIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4BD0 XB1.2.1 0x829E64B8 PC1.2 0x009E48F0 PC1.1 0x009B32C0 PC1.0 0x009A54E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CA30 XB1.2.1 0x82A19C50 PC1.2 0x00A1C750 PC1.1 0x009F2640 PC1.0 0x009E0FC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11ABC XB1.2.1 ? PC1.2 0x00B11ABC PC1.1 0x00AF54B8 PC1.0 0x00ADC704 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Head("sHead:HIT", "0.4, 0.6");
}  // namespace BlendHit
namespace BlendHitQuad
{
// INIT PC1.2.1 0x009E4C30 XB1.2.1 0x829E64F8 PC1.2 0x009E4950 PC1.1 0x009B32E0 PC1.0 0x009A5500 XB1.0 ?.
// DEST PC1.2.1 0x00A1CA60 XB1.2.1 0x82A19C60 PC1.2 0x00A1C780 PC1.1 0x009F2650 PC1.0 0x009E0FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AC4 XB1.2.1 ? PC1.2 0x00B11AC4 PC1.1 0x00AF54F8 PC1.0 0x00ADC73C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> sHitSpot("sHitSpot:QUADHIT", "Bip01 Head");
// INIT PC1.2.1 0x009E4C90 XB1.2.1 0x829E6538 PC1.2 0x009E49B0 PC1.1 0x009B3300 PC1.0 0x009A5520 XB1.0 ?.
// DEST PC1.2.1 0x00A1CA90 XB1.2.1 0x82A19C70 PC1.2 0x00A1C7B0 PC1.1 0x009F2660 PC1.0 0x009E0FE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11ACC XB1.2.1 ? PC1.2 0x00B11ACC PC1.1 0x00AF543C PC1.0 0x00ADC6AC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> sHitStart("sHitStart:QUADHIT", "Bip01 Head");
// INIT PC1.2.1 0x009E4CF0 XB1.2.1 0x829E6578 PC1.2 0x009E4A10 PC1.1 0x009B3320 PC1.0 0x009A5540 XB1.0 ?.
// DEST PC1.2.1 0x00A1CAC0 XB1.2.1 0x82A19C80 PC1.2 0x00A1C7E0 PC1.1 0x009F2670 PC1.0 0x009E0FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AD4 XB1.2.1 ? PC1.2 0x00B11AD4 PC1.1 0x00AF5424 PC1.0 0x00ADC68C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RCalf("sRCalf:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4D50 XB1.2.1 0x829E65B8 PC1.2 0x009E4A70 PC1.1 0x009B3340 PC1.0 0x009A5560 XB1.0 ?.
// DEST PC1.2.1 0x00A1CAF0 XB1.2.1 0x82A19C90 PC1.2 0x00A1C810 PC1.1 0x009F2680 PC1.0 0x009E1000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11ADC XB1.2.1 ? PC1.2 0x00B11ADC PC1.1 0x00AF5338 PC1.0 0x00ADC5C4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RThigh("sRThigh:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4DB0 XB1.2.1 0x829E65F8 PC1.2 0x009E4AD0 PC1.1 0x009B3360 PC1.0 0x009A5580 XB1.0 ?.
// DEST PC1.2.1 0x00A1CB20 XB1.2.1 0x82A19CA0 PC1.2 0x00A1C840 PC1.1 0x009F2690 PC1.0 0x009E1010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AE4 XB1.2.1 ? PC1.2 0x00B11AE4 PC1.1 0x00AF5300 PC1.0 0x00ADC624 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RForeArm("sRForeArm:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4E10 XB1.2.1 0x829E6638 PC1.2 0x009E4B30 PC1.1 0x009B3380 PC1.0 0x009A55A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CB50 XB1.2.1 0x82A19CB0 PC1.2 0x00A1C870 PC1.1 0x009F26A0 PC1.0 0x009E1020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AEC XB1.2.1 ? PC1.2 0x00B11AEC PC1.1 0x00AF53DC PC1.0 0x00ADC5D4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RUpperArm("sRUpperArm:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4E70 XB1.2.1 0x829E6678 PC1.2 0x009E4B90 PC1.1 0x009B33A0 PC1.0 0x009A55C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CB80 XB1.2.1 0x82A19CC0 PC1.2 0x00A1C8A0 PC1.1 0x009F26B0 PC1.0 0x009E1030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AF4 XB1.2.1 ? PC1.2 0x00B11AF4 PC1.1 0x00AF5324 PC1.0 0x00ADC5AC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LCalf("sLCalf:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4ED0 XB1.2.1 0x829E66B8 PC1.2 0x009E4BF0 PC1.1 0x009B33C0 PC1.0 0x009A55E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CBB0 XB1.2.1 0x82A19CD0 PC1.2 0x00A1C8D0 PC1.1 0x009F26C0 PC1.0 0x009E1040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11AFC XB1.2.1 ? PC1.2 0x00B11AFC PC1.1 0x00AF54D8 PC1.0 0x00ADC724 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LThigh("sLThigh:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4F30 XB1.2.1 0x829E66F8 PC1.2 0x009E4C50 PC1.1 0x009B33E0 PC1.0 0x009A5600 XB1.0 ?.
// DEST PC1.2.1 0x00A1CBE0 XB1.2.1 0x82A19CE0 PC1.2 0x00A1C900 PC1.1 0x009F26D0 PC1.0 0x009E1050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B04 XB1.2.1 ? PC1.2 0x00B11B04 PC1.1 0x00AF5414 PC1.0 0x00ADC674 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LForeArm("sLForeArm:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4F90 XB1.2.1 0x829E6738 PC1.2 0x009E4CB0 PC1.1 0x009B3400 PC1.0 0x009A5620 XB1.0 ?.
// DEST PC1.2.1 0x00A1CC10 XB1.2.1 0x82A19CF0 PC1.2 0x00A1C930 PC1.1 0x009F26E0 PC1.0 0x009E1060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B0C XB1.2.1 ? PC1.2 0x00B11B0C PC1.1 0x00AF52F4 PC1.0 0x00ADC604 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LUpperArm("sLUpperArm:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E4FF0 XB1.2.1 0x829E6778 PC1.2 0x009E4D10 PC1.1 0x009B3420 PC1.0 0x009A5640 XB1.0 ?.
// DEST PC1.2.1 0x00A1CC40 XB1.2.1 0x82A19D00 PC1.2 0x00A1C960 PC1.1 0x009F26F0 PC1.0 0x009E1070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B14 XB1.2.1 ? PC1.2 0x00B11B14 PC1.1 0x00AF5480 PC1.0 0x00ADC6DC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine2("sSpine2:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5050 XB1.2.1 0x829E67B8 PC1.2 0x009E4D70 PC1.1 0x009B3440 PC1.0 0x009A5660 XB1.0 ?.
// DEST PC1.2.1 0x00A1CC70 XB1.2.1 0x82A19D10 PC1.2 0x00A1C990 PC1.1 0x009F2700 PC1.0 0x009E1080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B1C XB1.2.1 ? PC1.2 0x00B11B1C PC1.1 0x00AF5340 PC1.0 0x00ADC5CC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine1("sSpine1:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E50B0 XB1.2.1 0x829E67F8 PC1.2 0x009E4DD0 PC1.1 0x009B3460 PC1.0 0x009A5680 XB1.0 ?.
// DEST PC1.2.1 0x00A1CCA0 XB1.2.1 0x82A19D20 PC1.2 0x00A1C9C0 PC1.1 0x009F2710 PC1.0 0x009E1090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B24 XB1.2.1 ? PC1.2 0x00B11B24 PC1.1 0x00AF54C8 PC1.0 0x00ADC70C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Body("sBody:QUADHIT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5110 XB1.2.1 0x829E6838 PC1.2 0x009E4E30 PC1.1 0x009B3480 PC1.0 0x009A56A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CCD0 XB1.2.1 0x82A19D30 PC1.2 0x00A1C9F0 PC1.1 0x009F2720 PC1.0 0x009E10A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B2C XB1.2.1 ? PC1.2 0x00B11B2C PC1.1 0x00AF539C PC1.0 0x00ADC5FC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Head("sHead:QUADHIT", "0.3, 0.9");
}  // namespace BlendHitQuad
namespace BlendDefault
{
// INIT PC1.2.1 0x009E5170 XB1.2.1 0x829E6878 PC1.2 0x009E4E90 PC1.1 0x009B34A0 PC1.0 0x009A56C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CD00 XB1.2.1 0x82A19D40 PC1.2 0x00A1CA20 PC1.1 0x009F2730 PC1.0 0x009E10B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B34 XB1.2.1 ? PC1.2 0x00B11B34 PC1.1 0x00AF538C PC1.0 0x00ADC5F4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Head("sHead:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E51D0 XB1.2.1 0x829E68B8 PC1.2 0x009E4EF0 PC1.1 0x009B34C0 PC1.0 0x009A56E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CD30 XB1.2.1 0x82A19D50 PC1.2 0x00A1CA50 PC1.1 0x009F2740 PC1.0 0x009E10C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B3C XB1.2.1 ? PC1.2 0x00B11B3C PC1.1 0x00AF53F4 PC1.0 0x00ADC564 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Body("sBody:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5230 XB1.2.1 0x829E68F8 PC1.2 0x009E4F50 PC1.1 0x009B34E0 PC1.0 0x009A5700 XB1.0 ?.
// DEST PC1.2.1 0x00A1CD60 XB1.2.1 0x82A19D60 PC1.2 0x00A1CA80 PC1.1 0x009F2750 PC1.0 0x009E10D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B44 XB1.2.1 ? PC1.2 0x00B11B44 PC1.1 0x00AF5404 PC1.0 0x00ADC65C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine1("sSpine1:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5290 XB1.2.1 0x829E6938 PC1.2 0x009E4FB0 PC1.1 0x009B3500 PC1.0 0x009A5720 XB1.0 ?.
// DEST PC1.2.1 0x00A1CD90 XB1.2.1 0x82A19D70 PC1.2 0x00A1CAB0 PC1.1 0x009F2760 PC1.0 0x009E10E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B4C XB1.2.1 ? PC1.2 0x00B11B4C PC1.1 0x00AF54C0 PC1.0 0x00ADC714 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Spine2("sSpine2:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E52F0 XB1.2.1 0x829E6978 PC1.2 0x009E5010 PC1.1 0x009B3520 PC1.0 0x009A5740 XB1.0 ?.
// DEST PC1.2.1 0x00A1CDC0 XB1.2.1 0x82A19D80 PC1.2 0x00A1CAE0 PC1.1 0x009F2770 PC1.0 0x009E10F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B54 XB1.2.1 ? PC1.2 0x00B11B54 PC1.1 0x00AF5470 PC1.0 0x00ADC644 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LUpperArm("sLUpperArm:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5350 XB1.2.1 0x829E69B8 PC1.2 0x009E5070 PC1.1 0x009B3540 PC1.0 0x009A5760 XB1.0 ?.
// DEST PC1.2.1 0x00A1CDF0 XB1.2.1 0x82A19D90 PC1.2 0x00A1CB10 PC1.1 0x009F2780 PC1.0 0x009E1100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B5C XB1.2.1 ? PC1.2 0x00B11B5C PC1.1 0x00AF5478 PC1.0 0x00ADC6D4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LForeArm("sLForeArm:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E53B0 XB1.2.1 0x829E69F8 PC1.2 0x009E50D0 PC1.1 0x009B3560 PC1.0 0x009A5780 XB1.0 ?.
// DEST PC1.2.1 0x00A1CE20 XB1.2.1 0x82A19DA0 PC1.2 0x00A1CB40 PC1.1 0x009F2790 PC1.0 0x009E1110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B64 XB1.2.1 ? PC1.2 0x00B11B64 PC1.1 0x00AF5374 PC1.0 0x00ADC5A4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LHand("sLHand:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5410 XB1.2.1 0x829E6A38 PC1.2 0x009E5130 PC1.1 0x009B3580 PC1.0 0x009A57A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CE50 XB1.2.1 0x82A19DB0 PC1.2 0x00A1CB70 PC1.1 0x009F27A0 PC1.0 0x009E1120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B6C XB1.2.1 ? PC1.2 0x00B11B6C PC1.1 0x00AF54F0 PC1.0 0x00ADC734 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LThigh("sLThigh:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5470 XB1.2.1 0x829E6A78 PC1.2 0x009E5190 PC1.1 0x009B35A0 PC1.0 0x009A57C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CE80 XB1.2.1 0x82A19DC0 PC1.2 0x00A1CBA0 PC1.1 0x009F27B0 PC1.0 0x009E1130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B74 XB1.2.1 ? PC1.2 0x00B11B74 PC1.1 0x00AF53BC PC1.0 0x00ADC63C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LCalf("sLCalf:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E54D0 XB1.2.1 0x829E6AB8 PC1.2 0x009E51F0 PC1.1 0x009B35C0 PC1.0 0x009A57E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CEB0 XB1.2.1 0x82A19DD0 PC1.2 0x00A1CBD0 PC1.1 0x009F27C0 PC1.0 0x009E1140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B7C XB1.2.1 ? PC1.2 0x00B11B7C PC1.1 0x00AF53D4 PC1.0 0x00ADC61C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> LFoot("sLFoot:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5530 XB1.2.1 0x829E6AF8 PC1.2 0x009E5250 PC1.1 0x009B35E0 PC1.0 0x009A5800 XB1.0 ?.
// DEST PC1.2.1 0x00A1CEE0 XB1.2.1 0x82A19DE0 PC1.2 0x00A1CC00 PC1.1 0x009F27D0 PC1.0 0x009E1150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B84 XB1.2.1 ? PC1.2 0x00B11B84 PC1.1 0x00AF541C PC1.0 0x00ADC5DC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RUpperArm("sRUpperArm:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5590 XB1.2.1 0x829E6B38 PC1.2 0x009E52B0 PC1.1 0x009B3600 PC1.0 0x009A5820 XB1.0 ?.
// DEST PC1.2.1 0x00A1CF10 XB1.2.1 0x82A19DF0 PC1.2 0x00A1CC30 PC1.1 0x009F27E0 PC1.0 0x009E1160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B8C XB1.2.1 ? PC1.2 0x00B11B8C PC1.1 0x00AF54D0 PC1.0 0x00ADC71C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RForeArm("sRForeArm:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E55F0 XB1.2.1 0x829E6B78 PC1.2 0x009E5310 PC1.1 0x009B3620 PC1.0 0x009A5840 XB1.0 ?.
// DEST PC1.2.1 0x00A1CF40 XB1.2.1 0x82A19E00 PC1.2 0x00A1CC60 PC1.1 0x009F27F0 PC1.0 0x009E1170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B94 XB1.2.1 ? PC1.2 0x00B11B94 PC1.1 0x00AF5318 PC1.0 0x00ADC6C4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RHand("sRHand:DEFAULT", "1.0f, 1.0");
// INIT PC1.2.1 0x009E5650 XB1.2.1 0x829E6BB8 PC1.2 0x009E5370 PC1.1 0x009B3640 PC1.0 0x009A5860 XB1.0 ?.
// DEST PC1.2.1 0x00A1CF70 XB1.2.1 0x82A19E10 PC1.2 0x00A1CC90 PC1.1 0x009F2800 PC1.0 0x009E1180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11B9C XB1.2.1 ? PC1.2 0x00B11B9C PC1.1 0x00AF542C PC1.0 0x00ADC664 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RThigh("sRThigh:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E56B0 XB1.2.1 0x829E6BF8 PC1.2 0x009E53D0 PC1.1 0x009B3660 PC1.0 0x009A5880 XB1.0 ?.
// DEST PC1.2.1 0x00A1CFA0 XB1.2.1 0x82A19E20 PC1.2 0x00A1CCC0 PC1.1 0x009F2810 PC1.0 0x009E1190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BA4 XB1.2.1 ? PC1.2 0x00B11BA4 PC1.1 0x00AF53FC PC1.0 0x00ADC64C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RCalf("sRCalf:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5710 XB1.2.1 0x829E6C38 PC1.2 0x009E5430 PC1.1 0x009B3680 PC1.0 0x009A58A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1CFD0 XB1.2.1 0x82A19E30 PC1.2 0x00A1CCF0 PC1.1 0x009F2820 PC1.0 0x009E11A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BAC XB1.2.1 ? PC1.2 0x00B11BAC PC1.1 0x00AF53EC PC1.0 0x00ADC56C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> RFoot("sRFoot:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5770 XB1.2.1 0x829E6C78 PC1.2 0x009E5490 PC1.1 0x009B36A0 PC1.0 0x009A58C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D000 XB1.2.1 0x82A19E40 PC1.2 0x00A1CD20 PC1.1 0x009F2830 PC1.0 0x009E11B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BB4 XB1.2.1 ? PC1.2 0x00B11BB4 PC1.1 0x00AF53CC PC1.0 0x00ADC614 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Tail("sTail:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E57D0 XB1.2.1 0x829E6CB8 PC1.2 0x009E54F0 PC1.1 0x009B36C0 PC1.0 0x009A58E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D030 XB1.2.1 0x82A19E50 PC1.2 0x00A1CD50 PC1.1 0x009F2840 PC1.0 0x009E11C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BBC XB1.2.1 ? PC1.2 0x00B11BBC PC1.1 0x00AF5468 PC1.0 0x00ADC6CC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> SideWeapon("sSideWeapon:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5830 XB1.2.1 0x829E6CF8 PC1.2 0x009E5550 PC1.1 0x009B36E0 PC1.0 0x009A5900 XB1.0 ?.
// DEST PC1.2.1 0x00A1D060 XB1.2.1 0x82A19E60 PC1.2 0x00A1CD80 PC1.1 0x009F2850 PC1.0 0x009E11D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BC4 XB1.2.1 ? PC1.2 0x00B11BC4 PC1.1 0x00AF54E8 PC1.0 0x00ADC5E4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Shield("sShield:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5890 XB1.2.1 0x829E6D38 PC1.2 0x009E55B0 PC1.1 0x009B3700 PC1.0 0x009A5920 XB1.0 ?.
// DEST PC1.2.1 0x00A1D090 XB1.2.1 0x82A19E70 PC1.2 0x00A1CDB0 PC1.1 0x009F2860 PC1.0 0x009E11E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BCC XB1.2.1 ? PC1.2 0x00B11BCC PC1.1 0x00AF5350 PC1.0 0x00ADC5B4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> Quiver("sQuiver:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E58F0 XB1.2.1 0x829E6D78 PC1.2 0x009E5610 PC1.1 0x009B3720 PC1.0 0x009A5940 XB1.0 ?.
// DEST PC1.2.1 0x00A1D0C0 XB1.2.1 0x82A19E80 PC1.2 0x00A1CDE0 PC1.1 0x009F2870 PC1.0 0x009E11F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BD4 XB1.2.1 ? PC1.2 0x00B11BD4 PC1.1 0x00AF545C PC1.0 0x00ADC634 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> BackWeapon("sBackWeapon:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E5950 XB1.2.1 0x829E6DB8 PC1.2 0x009E5670 PC1.1 0x009B3740 PC1.0 0x009A5960 XB1.0 ?.
// DEST PC1.2.1 0x00A1D0F0 XB1.2.1 0x82A19E90 PC1.2 0x00A1CE10 PC1.1 0x009F2880 PC1.0 0x009E1200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BDC XB1.2.1 ? PC1.2 0x00B11BDC PC1.1 0x00AF52E4 PC1.0 0x00ADC58C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> PonyTail("sPonyTail:DEFAULT", "1.0, 1.0");
// INIT PC1.2.1 0x009E59B0 XB1.2.1 0x829E6DF8 PC1.2 0x009E56D0 PC1.1 0x009B3760 PC1.0 0x009A5980 XB1.0 ?.
// DEST PC1.2.1 0x00A1D120 XB1.2.1 0x82A19EA0 PC1.2 0x00A1CE40 PC1.1 0x009F2890 PC1.0 0x009E1210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BE4 XB1.2.1 ? PC1.2 0x00B11BE4 PC1.1 0x00AF54AC PC1.0 0x00ADC6FC XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fHighTrans("fHighTrans:DEFAULT", 0.07f);
// INIT PC1.2.1 0x009E5A10 XB1.2.1 0x829E6E38 PC1.2 0x009E5730 PC1.1 0x009B3780 PC1.0 0x009A59A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D150 XB1.2.1 0x82A19EB0 PC1.2 0x00A1CE70 PC1.1 0x009F28A0 PC1.0 0x009E1220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BEC XB1.2.1 ? PC1.2 0x00B11BEC PC1.1 0x00AF5434 PC1.0 0x00ADC69C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fHighRot("fHighRot:DEFAULT", 0.005f);
// INIT PC1.2.1 0x009E5A70 XB1.2.1 0x829E6E78 PC1.2 0x009E5790 PC1.1 0x009B37A0 PC1.0 0x009A59C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D180 XB1.2.1 0x82A19EC0 PC1.2 0x00A1CEA0 PC1.1 0x009F28B0 PC1.0 0x009E1230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BF4 XB1.2.1 ? PC1.2 0x00B11BF4 PC1.1 0x00AF5494 PC1.0 0x00ADC59C XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fLowTrans("fLowTrans:DEFAULT", 0.7f);
// INIT PC1.2.1 0x009E5AD0 XB1.2.1 0x829E6EB8 PC1.2 0x009E57F0 PC1.1 0x009B37C0 PC1.0 0x009A59E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D1B0 XB1.2.1 0x82A19ED0 PC1.2 0x00A1CED0 PC1.1 0x009F28C0 PC1.0 0x009E1240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11BFC XB1.2.1 ? PC1.2 0x00B11BFC PC1.1 0x00AF532C PC1.0 0x00ADC6A4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fLowRot("fLowRot:DEFAULT", 0.2f);
// INIT PC1.2.1 0x009E5B30 XB1.2.1 0x829E6EF8 PC1.2 0x009E5850 PC1.1 0x009B37E0 PC1.0 0x009A5A00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D1E0 XB1.2.1 0x82A19EE0 PC1.2 0x00A1CF00 PC1.1 0x009F28D0 PC1.0 0x009E1250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11C04 XB1.2.1 ? PC1.2 0x00B11C04 PC1.1 0x00AF54A4 PC1.0 0x00ADC6F4 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fPassOutTime("fPassOutTime:DEFAULT", 1.2f);
// INIT PC1.2.1 0x009E5B90 XB1.2.1 0x829E6F38 PC1.2 0x009E58B0 PC1.1 0x009B3800 PC1.0 0x009A5A20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D210 XB1.2.1 0x82A19EF0 PC1.2 0x00A1CF30 PC1.1 0x009F28E0 PC1.0 0x009E1260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11C0C XB1.2.1 ? PC1.2 0x00B11C0C PC1.1 0x00AF5508 PC1.0 0x00ADC744 XB1.0 ?. Name src: OR PDB
SettingT<BlendSettingCollection> fPassOutForce("fPassOutForce:DEFAULT", -1e+01f);
}  // namespace BlendDefault

// Per-slot get up times.
// Per-slot knock down times.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8228EE48 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BlendHit::SetBlends(const Setting& apString, NiPoint2& aiIndex)
{
    float x = 1.0f;
    float y = 1.0f;
    sscanf(apString.uValue.str, "%f, %f", &x, &y);
    aiIndex.x = x;
    aiIndex.y = y;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053A1B0 XB1.2.1 0x8228ED10 PC1.2 0x0053A200 PC1.1 0x0052EB10 PC1.0 0x0052F0B0 XB1.0 ?.
void BlendHit::Init()
{
    SetBlends(BlendHit::Head, bhkBlendController::pHitBlendA[1]);
    SetBlends(BlendHit::Body, bhkBlendController::pHitBlendA[2]);
    SetBlends(BlendHit::Spine1, bhkBlendController::pHitBlendA[3]);
    SetBlends(BlendHit::Spine2, bhkBlendController::pHitBlendA[4]);
    SetBlends(BlendHit::LUpperArm, bhkBlendController::pHitBlendA[5]);
    SetBlends(BlendHit::LForeArm, bhkBlendController::pHitBlendA[6]);
    SetBlends(BlendHit::LHand, bhkBlendController::pHitBlendA[7]);
    SetBlends(BlendHit::RUpperArm, bhkBlendController::pHitBlendA[11]);
    SetBlends(BlendHit::RForeArm, bhkBlendController::pHitBlendA[12]);
    SetBlends(BlendHit::RHand, bhkBlendController::pHitBlendA[13]);
    bhkBlendController::fMinVelGainS = BlendHit::fMinVelGain.uValue.f;
    bhkBlendController::fMinHeirGainS = BlendHit::fMinHeirGain.uValue.f;
    for (UInt32 i = 0; i < 32; i++)
    {
        if (bhkBlendController::pGetUpBlendA[i] >= 0.0f)
            bhkBlendController::pGetUpBlendA[i] = BlendHit::fGetUpTime.uValue.f;
        if (bhkBlendController::pKnockDownBlendA[i] >= 0.0f)
            bhkBlendController::pKnockDownBlendA[i] = BlendHit::fKnockDownTime.uValue.f;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8228EF98 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BlendHitQuad::SetBlends(const Setting& apString, NiPoint2& aiIndex)
{
    float x = 1.0f;
    float y = 1.0f;
    sscanf(apString.uValue.str, "%f, %f", &x, &y);
    aiIndex.x = x;
    aiIndex.y = y;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053A460 XB1.2.1 0x8228EEB8 PC1.2 0x0053A4B0 PC1.1 0x0052EDF0 PC1.0 0x0052F390 XB1.0 ?.
void BlendHitQuad::Init()
{
    SetBlends(BlendHitQuad::Head, bhkBlendController::pHitBlendQuadA[1]);
    SetBlends(BlendHitQuad::Body, bhkBlendController::pHitBlendQuadA[2]);
    SetBlends(BlendHitQuad::Spine1, bhkBlendController::pHitBlendQuadA[3]);
    SetBlends(BlendHitQuad::Spine2, bhkBlendController::pHitBlendQuadA[4]);
    SetBlends(BlendHitQuad::LUpperArm, bhkBlendController::pHitBlendQuadA[5]);
    SetBlends(BlendHitQuad::LForeArm, bhkBlendController::pHitBlendQuadA[6]);
    SetBlends(BlendHitQuad::LThigh, bhkBlendController::pHitBlendQuadA[8]);
    SetBlends(BlendHitQuad::LCalf, bhkBlendController::pHitBlendQuadA[9]);
    SetBlends(BlendHitQuad::RUpperArm, bhkBlendController::pHitBlendQuadA[11]);
    SetBlends(BlendHitQuad::RForeArm, bhkBlendController::pHitBlendQuadA[12]);
    SetBlends(BlendHitQuad::RThigh, bhkBlendController::pHitBlendQuadA[14]);
    SetBlends(BlendHitQuad::RCalf, bhkBlendController::pHitBlendQuadA[15]);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8228F1C8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BlendDefault::SetBlends(const Setting& apString, NiPoint2& aiIndex)
{
    float x = 1.0f;
    float y = 1.0f;
    sscanf(apString.uValue.str, "%f, %f", &x, &y);
    aiIndex.x = x;
    aiIndex.y = y;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053A720 XB1.2.1 0x8228F008 PC1.2 0x0053A770 PC1.1 0x0052F0F0 PC1.0 0x0052F690 XB1.0 ?.
void BlendDefault::Init()
{
    SetBlends(BlendDefault::Head, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[1]);
    SetBlends(BlendDefault::Body, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[2]);
    SetBlends(BlendDefault::Spine1, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[3]);
    SetBlends(BlendDefault::Spine2, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[4]);
    SetBlends(BlendDefault::LUpperArm, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[5]);
    SetBlends(BlendDefault::LForeArm, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[6]);
    SetBlends(BlendDefault::LHand, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[7]);
    SetBlends(BlendDefault::LThigh, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[8]);
    SetBlends(BlendDefault::LCalf, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[9]);
    SetBlends(BlendDefault::LFoot, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[10]);
    SetBlends(BlendDefault::RUpperArm, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[11]);
    SetBlends(BlendDefault::RForeArm, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[12]);
    SetBlends(BlendDefault::RHand, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[13]);
    SetBlends(BlendDefault::RThigh, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[14]);
    SetBlends(BlendDefault::RCalf, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[15]);
    SetBlends(BlendDefault::RFoot, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[16]);
    SetBlends(BlendDefault::Tail, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[17]);
    SetBlends(BlendDefault::SideWeapon, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[18]);
    SetBlends(BlendDefault::Shield, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[19]);
    SetBlends(BlendDefault::Quiver, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[20]);
    SetBlends(BlendDefault::BackWeapon, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[21]);
    SetBlends(BlendDefault::PonyTail, *(NiPoint2*)bhkBlendCollisionObject::pDefaultBlendA[23]);
    bhkBlendController::fPassOutForce = BlendDefault::fPassOutForce.uValue.f;
    bhkBlendController::fPassOutTime = BlendDefault::fPassOutTime.uValue.f;
    bhkRigidBody::SetDeactivatorValues(BlendDefault::fHighTrans.uValue.f, BlendDefault::fHighRot.uValue.f, BlendDefault::fLowTrans.uValue.f, BlendDefault::fLowRot.uValue.f);
}

// GLOBAL PC1.2.1 0x00B11A20 XB1.2.1 ? PC1.2 0x00B11A20 PC1.1 0x00AD2990 PC1.0 0x00ABD390 XB1.0 ?. Name src: OR PDB
char* pBlendSettingFile = const_cast<char*>("BlendSettings.ini");
// Folder the blend settings file lives in.
// Collection of the HIT, QUADHIT and DEFAULT blend settings.
// Declared as raw storage: INISettingCollection is abstract in our headers.

#ifndef XENON
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0053AC60 XB1.2.1 - PC1.2 0x0053ACB0 PC1.1 0x0052F740 PC1.0 0x0052FCE0 XB1.0 -.
void ReadBlendSettings()
{
    if (GetPrivateProfileInt("DEFAULT", "VERSION", 0, pBlendSettingFile) >= 14)
    {
        char pblendSettingsPath[0x104];
        strcpy(pblendSettingsPath, BSUtilities::pPersonalPath);
        strcat(pblendSettingsPath, pBlendSettingFile);
        ((INISettingCollection*)&SettingT<BlendSettingCollection>::stCollection)->ReadSettingsFromFile(pblendSettingsPath);
    }
    BlendHit::Init();
    BlendHitQuad::Init();
    BlendDefault::Init();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053AD60 XB1.2.1 - PC1.2 0x0053ADB0 PC1.1 0x0052F7F0 PC1.0 0x0052FD90 XB1.0 -.
void WriteBlendSettings()
{
    char pbuffer[0x40];
    sprintf(pbuffer, "%d", 14);
    WritePrivateProfileString("DEFAULT", "VERSION", pbuffer, pBlendSettingFile);
    char pblendSettingsPath[0x104];
    strcpy(pblendSettingsPath, BSUtilities::pPersonalPath);
    strcat(pblendSettingsPath, pBlendSettingFile);
    INISettingCollection* pCollection = (INISettingCollection*)&SettingT<BlendSettingCollection>::stCollection;
    strcpy(pCollection->pSettingFile, pblendSettingsPath);
    if (pCollection->Open(true))
    {
        pCollection->WriteSettings();
        pCollection->Close();
    }
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void ReadBlendSettings()
{
    if (GetPrivateProfileInt("DEFAULT", "VERSION", 0, pBlendSettingFile) >= 14)
    {
        INISettingCollection* pCollection = (INISettingCollection*)&SettingT<BlendSettingCollection>::stCollection;
        pCollection->ReadSettingsFromFile(pBlendSettingFile);
    }
    BlendHit::Init();
    BlendHitQuad::Init();
    BlendDefault::Init();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void WriteBlendSettings()
{
    char acVersion[0x40];
    sprintf(acVersion, "%d", 14);
    WritePrivateProfileString("DEFAULT", "VERSION", acVersion, pBlendSettingFile);
    ((SettingCollection<Setting>*)&SettingT<BlendSettingCollection>::stCollection)->WriteSettingsToFile(pBlendSettingFile);
}
#endif


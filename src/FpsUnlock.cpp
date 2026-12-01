// See FpsUnlock.h.
#ifdef TES4_FPS_UNLOCK

#include "FpsUnlock.h"
#include "BSHavok/bhkWorld.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/TES.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/BSTimer.h"
#include "Oblivion/Interface/FaderManager.h"
#include "BSHavok/bhkCharacterController.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <windows.h>
#include <psapi.h>
#include <malloc.h>
#include <mmsystem.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <intrin.h>

SettingT<INISettingCollection> iMaxFPS("iMaxFPS:Display", 0);
SettingT<INISettingCollection> bPhysicsInterpolation("bPhysicsInterpolation:HAVOK", true);
SettingT<INISettingCollection> bFPSLog("bFPSLog:General", false);
SettingT<INISettingCollection> iRefreshRateSetting("iRefreshRate:Display", 0);
SettingT<INISettingCollection> sHarnessLoadSave("sHarnessLoadSave:General", "");
SettingT<INISettingCollection> fHarnessQuitAfter("fHarnessQuitAfter:General", 0.0f);
SettingT<INISettingCollection> bHarnessAlwaysActive("bHarnessAlwaysActive:General", false);
SettingT<INISettingCollection> fHarnessTurnRate("fHarnessTurnRate:General", 0.0f);
SettingT<INISettingCollection> fHarnessLoadDelay("fHarnessLoadDelay:General", 1.5f);
SettingT<INISettingCollection> bFPSLogFrames("bFPSLogFrames:General", false);
SettingT<INISettingCollection> bProfilePhases("bProfilePhases:General", false);
SettingT<INISettingCollection> fHarnessMoveSpeed("fHarnessMoveSpeed:General", 0.0f);
SettingT<INISettingCollection> iHarnessCellTest("iHarnessCellTest:General", 0);
SettingT<INISettingCollection> bHarnessGodMode("bHarnessGodMode:General", false);
SettingT<INISettingCollection> sHarnessTour("sHarnessTour:General", "");
SettingT<INISettingCollection> fHarnessTourDwell("fHarnessTourDwell:General", 15.0f);
SettingT<INISettingCollection> fHarnessGameHour("fHarnessGameHour:General", -1.0f);

// GameHour (global 0x38) = fHarnessGameHour when >= 0, so runs share a time of day.
static void HarnessSetHour()
{
    if (fHarnessGameHour.uValue.f < 0.0f)
        return;
    TESGlobal* pHour = (TESGlobal*)TESForm::GetFormByNumericID(0x38);
    if (pHour)
        pHour->SetValue(fHarnessGameHour.uValue.f);
}

static int s_bHarnessInWorld;     // 0 = not in the world, else the tour stop (1 = where the save loads)

static LARGE_INTEGER s_kFreq;

static LONGLONG Now()
{
    LARGE_INTEGER k;
    QueryPerformanceCounter(&k);
    return k.QuadPart;
}

void FpsUnlock::Init()
{
    timeBeginPeriod(1);
    QueryPerformanceFrequency(&s_kFreq);
}

void FpsUnlock::ApplyPhysicsSettings()
{
    bhkWorld::bFixedStepInterp = bhkWorld::QUpdateType() == 0 && bPhysicsInterpolation.uValue.b;
}

UInt32 FpsUnlock::QRefreshRate(UInt32 auiWidth, UInt32 auiHeight)
{
    UInt32 uiwanted = iRefreshRateSetting.uValue.u;
    if (!uiwanted)
        return 0;
    DEVMODEA kmode;
    memset(&kmode, 0, sizeof(kmode));
    kmode.dmSize = sizeof(kmode);
    for (DWORD i = 0; EnumDisplaySettingsA(0, i, &kmode); i++)
    {
        if (kmode.dmPelsWidth == auiWidth && kmode.dmPelsHeight == auiHeight && kmode.dmDisplayFrequency == uiwanted)
            return uiwanted;
    }
    return 0;
}

void FpsUnlock::LimitFrame()
{
    static LONGLONG s_iNext;
    UInt32 uiFps = iMaxFPS.uValue.u;
    if (!uiFps || uiFps > 1000 || !s_kFreq.QuadPart)
    {
        s_iNext = 0;
        return;
    }
    LONGLONG iPeriod = s_kFreq.QuadPart / uiFps;
    LONGLONG inow = Now();
    // First frame or over a period behind (load, hitch): restart the schedule rather than catch up.
    if (!s_iNext || inow - s_iNext > iPeriod)
    {
        s_iNext = inow + iPeriod;
        return;
    }
    for (;;)
    {
        LONGLONG iremain = s_iNext - Now();
        if (iremain <= 0)
            break;
        double fms = (double)iremain * 1000.0 / (double)s_kFreq.QuadPart;
        if (fms > 2.0)
            Sleep((DWORD)(fms - 1.5));  // coarse wait, leaves ~1.5 ms for the spin
        else
            _mm_pause();
    }
    s_iNext += iPeriod;
}

void FpsUnlock::FrameStats(float afGameDelta, UInt32 auiPhysicsSteps)
{
    static LONGLONG s_iWindowStart, s_iLast;
    static UInt32 s_uiFrames, s_uiSteps;
    static double s_fGameTime, s_fMaxFrameMs;
    static FILE* s_pLog;
    static FILE* s_pFrames;
    static LONGLONG s_iFirst, s_iPrevF;
    if (bFPSLogFrames.uValue.b && s_kFreq.QuadPart)
    {
        LONGLONG inowF = Now();
        if (!s_pFrames)
        {
            s_pFrames = fopen("FPSFrames.csv", "w");
            if (s_pFrames)
            {
                setvbuf(s_pFrames, 0, _IOFBF, 1 << 20);
                fputs("t_ms,frame_ms,in_world\n", s_pFrames);
            }
            s_iFirst = inowF;
        }
        else if (s_iPrevF)
            fprintf(s_pFrames, "%.3f,%.4f,%d\n", (double)(inowF - s_iFirst) * 1000.0 / (double)s_kFreq.QuadPart,
                (double)(inowF - s_iPrevF) * 1000.0 / (double)s_kFreq.QuadPart, (int)s_bHarnessInWorld);
        s_iPrevF = inowF;
    }
    if (!bFPSLog.uValue.b || !s_kFreq.QuadPart)
        return;
    LONGLONG inow = Now();
    if (!s_iWindowStart)
    {
        s_iWindowStart = s_iLast = inow;
        return;
    }
    double fframeMs = (double)(inow - s_iLast) * 1000.0 / (double)s_kFreq.QuadPart;
    s_iLast = inow;
    if (fframeMs > s_fMaxFrameMs)
        s_fMaxFrameMs = fframeMs;
    s_uiFrames++;
    s_uiSteps += auiPhysicsSteps;
    s_fGameTime += afGameDelta;
    double freal = (double)(inow - s_iWindowStart) / (double)s_kFreq.QuadPart;
    if (freal < 2.0)
        return;
    if (!s_pLog)
        s_pLog = fopen("FPSUnlock.log", "w");
    if (s_pLog)
    {
        PROCESS_MEMORY_COUNTERS_EX kMem = {sizeof(kMem)};
        GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&kMem, sizeof(kMem));
        fprintf(s_pLog, "fps %7.1f | avg %6.2f ms max %7.2f ms | physics %6.1f steps/s (step %.4f s, interp %d) | game/real time %.3f"
            " | mem %u MB private, %u MB peak working set\n",
            s_uiFrames / freal, freal * 1000.0 / s_uiFrames, s_fMaxFrameMs, s_uiSteps / freal,
            bhkWorld::QFixedStep(), (int)bhkWorld::bFixedStepInterp, s_fGameTime / freal,
            (unsigned)(kMem.PrivateUsage >> 20), (unsigned)(kMem.PeakWorkingSetSize >> 20));
        fflush(s_pLog);
        if (s_pFrames)
            fflush(s_pFrames);
    }
    s_iWindowStart = inow;
    s_uiFrames = s_uiSteps = 0;
    s_fGameTime = s_fMaxFrameMs = 0.0;
}

// ---- test harness ---------------------------------------------------------------------------------------------

static void HarnessLog(const char* apMessage)
{
    FILE* pLog = fopen("Harness.log", "a");
    if (pLog)
    {
        fprintf(pLog, "%.3f %s\n", (double)Now() / (double)s_kFreq.QuadPart, apMessage);
        fclose(pLog);
    }
}

void FpsUnlock::ProfMark(int aiMark)
{
    static LONGLONG s_aiMarks[9];
    static FILE* s_pPhases;
    if (!bProfilePhases.uValue.b || !s_kFreq.QuadPart || aiMark < 0 || aiMark > 8)
        return;
    s_aiMarks[aiMark] = Now();
    if (aiMark != 8 || !s_aiMarks[0])
        return;
    if (!s_pPhases)
    {
        s_pPhases = fopen("FPSPhases.csv", "w");
        if (!s_pPhases)
            return;
        setvbuf(s_pPhases, 0, _IOFBF, 1 << 20);
        fputs("t_ms,in_world,io,pre,ai,trees,grid,anim,ui,render\n", s_pPhases);
    }
    double fscale = 1000.0 / (double)s_kFreq.QuadPart;
    fprintf(s_pPhases, "%.3f,%d", (double)s_aiMarks[8] * fscale, (int)s_bHarnessInWorld);
    for (int i = 1; i <= 8; i++)
    {
        // start mark skipped this frame (early return): count from the previous mark
        LONGLONG iprev = s_aiMarks[i - 1] ? s_aiMarks[i - 1] : s_aiMarks[0];
        LONGLONG icur = s_aiMarks[i] ? s_aiMarks[i] : iprev;
        fprintf(s_pPhases, ",%.3f", (double)(icur - iprev) * fscale);
    }
    fputc('\n', s_pPhases);
    static UInt32 s_uiFlush;
    if (++s_uiFlush % 256 == 0)
        fflush(s_pPhases);
    for (int i = 0; i <= 8; i++)
        s_aiMarks[i] = 0;
}

static void HarnessLogPos()
{
    if (!pPlayer)
        return;
    NiPoint3 kpos = pPlayer->GetLocationOnReference();
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    char acMsg[200];
    _snprintf(acMsg, sizeof(acMsg) - 1, "player at %.0f %.0f %.0f (cell %d,%d)", kpos.x, kpos.y, kpos.z,
        (int)floorf(kpos.x / 4096.0f), (int)floorf(kpos.y / 4096.0f));
    acMsg[sizeof(acMsg) - 1] = 0;
    HarnessLog(acMsg);
}

bool FpsUnlock::QAlwaysActive()
{
    return bHarnessAlwaysActive.uValue.b;
}

bool FpsUnlock::QHarnessAutoAnswer(const char* apText)
{
    const char* pSave = sHarnessLoadSave.uValue.str;
    if (!((pSave && *pSave) || fHarnessQuitAfter.uValue.f > 0.0f || fHarnessTurnRate.uValue.f != 0.0f))
        return false;
    char acMsg[400];
    _snprintf(acMsg, sizeof(acMsg) - 1, "modal auto-answered (first button): %s", apText ? apText : "");
    acMsg[sizeof(acMsg) - 1] = 0;
    HarnessLog(acMsg);
    return true;
}

void FpsUnlock::HarnessTick()
{
    enum { WAIT_MENU, WAIT_WORLD, RUNNING, TOUR_WAIT, DONE };
    static int s_iState = WAIT_MENU;
    static LONGLONG s_iMark, s_iLastTurn, s_iTourStart;
    static const char* s_pTourNext;          // next stop in sHarnessTour
    static char s_acTourCell[128];
    static bool s_bTourSawLoad;
    static TESObjectCELL* s_pTourFromCell;
    const char* pSave = sHarnessLoadSave.uValue.str;
    bool bHasSave = pSave && *pSave;
    bool bTour = sHarnessTour.uValue.str && *sHarnessTour.uValue.str;
    if ((!bHasSave && fHarnessQuitAfter.uValue.f <= 0.0f && fHarnessTurnRate.uValue.f == 0.0f
            && fHarnessMoveSpeed.uValue.f == 0.0f && !iHarnessCellTest.uValue.i) || s_iState == DONE
        || !s_kFreq.QuadPart)
        return;
    LONGLONG inow = Now();
    double fsince = s_iMark ? (double)(inow - s_iMark) / (double)s_kFreq.QuadPart : 0.0;
    switch (s_iState)
    {
    case WAIT_MENU:
        if (!Tile::GetMenuByClass(Interface::eMainMenu))
            return;
        if (!s_iMark)
        {
            s_iMark = inow;
            HarnessLog("main menu up");
            return;
        }
        if (fsince < fHarnessLoadDelay.uValue.f)   // let the menu and startup loader tasks finish
            return;
        if (bHasSave)
        {
            char acMsg[300];
            bool bok = pSaveLoadGame->LoadGame(0, pSave, false);
            _snprintf(acMsg, sizeof(acMsg) - 1, "load '%s': %s", pSave, bok ? "started" : "FAILED");
            acMsg[sizeof(acMsg) - 1] = 0;
            HarnessLog(acMsg);
            if (bok)
                MainMenu::Close();
            s_iState = bok ? WAIT_WORLD : RUNNING;
        }
        else
            s_iState = RUNNING;
        s_iMark = inow;
        return;
    case WAIT_WORLD:
        if (pSaveLoadGame->GetLoading() || Interface::GetMenuMode() || !pPlayer || !pPlayer->GetParentCell())
        {
            if (fsince > 300.0)
            {
                HarnessLog("timed out waiting for the world");
                PostMessageA((HWND)appMain->GetWindow(), WM_CLOSE, 0, 0);  // WM_DESTROY sets Main::bQuitGame
                s_iState = DONE;
            }
            return;
        }
        HarnessLog("in world");
        HarnessLogPos();
        if (bHarnessGodMode.uValue.b)
        {
            bGodMode = true;   // console tgm: benchmark runs must not die
            HarnessLog("god mode on");
        }
        s_bHarnessInWorld = 1;
        HarnessSetHour();
        s_pTourNext = bTour ? sHarnessTour.uValue.str : 0;
        if (iHarnessCellTest.uValue.i > 0)
        {
            HarnessLog("TestAllCells started");
            tes->TestAllCells(iHarnessCellTest.uValue.i, 0);
        }
        s_iState = RUNNING;
        s_iMark = inow;
        return;
    case RUNNING:
        if (s_bHarnessInWorld && fHarnessTurnRate.uValue.f != 0.0f && !Interface::GetMenuMode())
        {
            if (s_iLastTurn)
            {
                float fdt = (float)((double)(inow - s_iLastTurn) / (double)s_kFreq.QuadPart);
                pPlayer->SetHeading(pPlayer->GetHeading() + fHarnessTurnRate.uValue.f * 0.017453292f * fdt);
            }
            s_iLastTurn = inow;
        }
        if (s_bHarnessInWorld && fHarnessMoveSpeed.uValue.f != 0.0f && !Interface::GetMenuMode())
        {
            static LONGLONG s_iLastMove;
            if (s_iLastMove)
            {
                float fdt = (float)((double)(inow - s_iLastMove) / (double)s_kFreq.QuadPart);
                if (fdt > 0.1f)
                    fdt = 0.1f;   // don't jump across a hitch
                float fheading = pPlayer->GetHeading();
                NiPoint3 kpos = pPlayer->GetLocationOnReference();
                kpos.x += sinf(fheading) * fHarnessMoveSpeed.uValue.f * fdt;
                kpos.y += cosf(fheading) * fHarnessMoveSpeed.uValue.f * fdt;
                float fground;
                if (tes->GetLandHeight(kpos, fground))
                    kpos.z = fground + 20.0f;
                pPlayer->SetLocationOnReference(kpos);
                bhkCharacterController* pcontroller = pPlayer->GetCharController();
                if (pcontroller)
                    pcontroller->SetPosition(kpos);  // the controller owns the position
            }
            s_iLastMove = inow;
        }
        if (bTour && fsince >= fHarnessTourDwell.uValue.f)
        {
            // next stop, or quit after the last one
            while (s_pTourNext && (*s_pTourNext == ';' || *s_pTourNext == ' '))
                ++s_pTourNext;
            if (!s_pTourNext || !*s_pTourNext)
            {
                HarnessLogPos();
                HEAP_SUMMARY kHeap = {sizeof(kHeap)};   // walks the heap (~70 ms): once, at quit
                HeapSummary((HANDLE)_get_heap_handle(), 0, &kHeap);
                char acHeap[64];
                _snprintf(acHeap, sizeof(acHeap) - 1, "game heap %u MB", (unsigned)(kHeap.cbAllocated >> 20));
                acHeap[sizeof(acHeap) - 1] = 0;
                HarnessLog(acHeap);
                HarnessLog("tour done; quit");
                PostMessageA((HWND)appMain->GetWindow(), WM_CLOSE, 0, 0);
                s_iState = DONE;
                return;
            }
            size_t n = strcspn(s_pTourNext, ";");
            if (n >= sizeof(s_acTourCell))
                n = sizeof(s_acTourCell) - 1;
            memcpy(s_acTourCell, s_pTourNext, n);
            s_acTourCell[n] = 0;
            s_pTourNext += n;
            char acMsg[200];
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': coc", s_acTourCell);
            acMsg[sizeof(acMsg) - 1] = 0;
            HarnessLog(acMsg);
            s_bHarnessInWorld = 0;
            s_bTourSawLoad = false;
            s_pTourFromCell = pPlayer->GetParentCell();
            s_iTourStart = inow;
            s_iState = TOUR_WAIT;
            pPlayer->CenterOnCell(s_acTourCell, 0);
            return;
        }
        if (!bTour && fHarnessQuitAfter.uValue.f > 0.0f && fsince >= fHarnessQuitAfter.uValue.f)
        {
            HarnessLogPos();
            HarnessLog("quit");
            PostMessageA((HWND)appMain->GetWindow(), WM_CLOSE, 0, 0);  // WM_DESTROY sets Main::bQuitGame
            s_iState = DONE;
        }
        return;
    case TOUR_WAIT:
    {
        double fload = (double)(inow - s_iTourStart) / (double)s_kFreq.QuadPart;
        bool bbusy = pSaveLoadGame->GetLoading() || Interface::GetMenuMode() || !pPlayer->GetParentCell();
        if (bbusy)
            s_bTourSawLoad = true;
        char acMsg[200];
        if (bbusy || (!s_bTourSawLoad && pPlayer->GetParentCell() == s_pTourFromCell && fload < 3.0))
        {
            static bool s_bStallLogged;
            if (fload > 30.0 && !s_bStallLogged)
            {
                s_bStallLogged = true;   // intermittent stuck coc: record what is still open
                char acStall[200];
                _snprintf(acStall, sizeof(acStall) - 1, "tour stall: menumode %d type %d loadingmenu %d mainmenu %d savegame-loading %d cell %p",
                    (int)Interface::GetMenuMode(), (int)Interface::GetMenuModeType(),
                    Tile::GetMenuByClass(Interface::eLoadingMenu) != 0, Tile::GetMenuByClass(Interface::eMainMenu) != 0,
                    (int)pSaveLoadGame->GetLoading(), (void*)pPlayer->GetParentCell());
                acStall[sizeof(acStall) - 1] = 0;
                HarnessLog(acStall);
                for (int f = 0; f < 3; ++f)
                {
                    _snprintf(acStall, sizeof(acStall) - 1, "tour stall: fader %d root %d fadingin %d alpha %.3f speed %.3f",
                        f, FaderData[f].pRoot != 0, (int)FaderData[f].bFadingIn, FaderData[f].fAlpha, FaderData[f].fFadeSpeed);
                    acStall[sizeof(acStall) - 1] = 0;
                    HarnessLog(acStall);
                }
                _snprintf(acStall, sizeof(acStall) - 1, "tour stall: appTimer enabled %d delta %.6f",
                    (int)appTimer.QEnabled(), appTimer.GetSeconds());
                acStall[sizeof(acStall) - 1] = 0;
                HarnessLog(acStall);
            }
            if (fload > 300.0)
            {
                HarnessLog("tour: timed out loading");
                PostMessageA((HWND)appMain->GetWindow(), WM_CLOSE, 0, 0);
                s_iState = DONE;
            }
            return;
        }
        static int s_iStop = 1;
        ++s_iStop;
        if (!s_bTourSawLoad && pPlayer->GetParentCell() == s_pTourFromCell)
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': NOT FOUND (stop %d)", s_acTourCell, s_iStop);
        else
            _snprintf(acMsg, sizeof(acMsg) - 1, "tour '%s': loaded in %.3f s (stop %d)", s_acTourCell, fload, s_iStop);
        acMsg[sizeof(acMsg) - 1] = 0;
        s_bHarnessInWorld = s_iStop;
        HarnessSetHour();
        HarnessLog(acMsg);
        HarnessLogPos();
        s_iLastTurn = 0;
        s_iState = RUNNING;
        s_iMark = inow;
        return;
    }
    }
}

#endif

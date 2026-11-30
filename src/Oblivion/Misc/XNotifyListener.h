// File src: inferred.
// Class name src: inferred
#ifndef OBLIVION_XNOTIFYLISTENER_H
#define OBLIVION_XNOTIFYLISTENER_H

#include "Types.h"
#ifdef XENON
#include <xtl.h>
#endif

#ifdef XENON
// System notification flags polled by the menus. Only the members the ported callers touch are named.
// Type location src: inferred.
class XNotifyListener
{
public:
    // Lazily allocates and constructs the singleton.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5118 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static XNotifyListener* Instance();
    // Per-frame: runs a finished request's callback and handles the system notifications.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5830 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Update();
    // Reads the queued system notifications; true when one needs handling.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F51C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool ReadNotifications();
    // Pops the finished request off the event stack.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5610 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void FinishRequest();
    // Shows the system UI for the request on top of the event stack.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F56F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void StartRequest();
    // Drops the queued requests and runs the failure callback.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5BC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CancelRequests();
    // Restarts the title through the launch data (message box callback).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5C18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Restart()
    {
        bool* pbRestart = new bool;
        *pbRestart = true;
        XSetLaunchData(pbRestart, 4);
        XLaunchNewImage("default.xex", 0);
    }

    // Creates the XNotifyCreateListener(0x2F) handle.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5078 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XNotifyListener();

    // Queues a storage-device request (and a sign-in request when the active player is signed out); the
    // callback runs once the request completes.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5B28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void QueueStorageRequest(UInt32 auiParam, void (*apCallback)(), void* apArg);

    // Asks the active player to sign in; the callback runs afterwards.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RequestSignIn(void (*apCallback)(), void* apArg)
    {
        pSuccessCallback = apCallback;
        pCallbackArg = apArg;
        kEventStack.Push(1);
    }

    // True while a system notification blocks the game (any of the three flags, only when no request is pending).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822F5178 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool XUIIsUp()
    {
        if (iPauseDelay != -1)
            return false;
        return bUIIsUp || bWaitingForResult || bControllerDisconnected;
    }

    void (*pSuccessCallback)();        // 00. Name src: FNV PDB
    void* pCallbackArg;         // 04. Name src: inferred
    bool bUIIsUp;                // 08. Name src: FNV PDB
    bool bControllerDisconnected;                // 09. Name src: FNV PDB
    UInt16 pad0A;               // 0A. Name src: inferred
    XOVERLAPPED kOverlapped;    // 0C device selector request. Name src: inferred
    XCONTENTDEVICEID uiDeviceID; // 28 storage device of the save in progress, -1 when none. Name src: inferred
    HANDLE hNotificationListener;           // 2C XNotifyCreateListener handle. Name src: FNV PDB
    UInt32 uiFileSize;      // 30. Name src: FNV PDB
    // Pending requests (5 slots). Name src: inferred
    // Type location src: inferred.
    struct RequestQueue
    {
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        RequestQueue() { iCount = 0; }
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        void Push(SInt32 aiRequest)
        {
            if (iCount + 1 < 5)
            {
                aiItems[iCount] = aiRequest;
                iCount++;
            }
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        SInt32 Top() { return iCount ? aiItems[iCount - 1] : 0; }
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        void Pop()
        {
            if (iCount > 0)
                iCount--;
        }

        SInt32 aiItems[5];      // 00. Name src: inferred
        SInt32 iCount;          // 14. Name src: inferred
    };
    RequestQueue kEventStack;     // 34. Name src: FNV PDB
    SInt32 iRestart;          // 4C. Name src: FNV PDB
    SInt32 iPauseDelay;              // 50 -1 when idle (ctor). Name src: FNV PDB
    bool bWaitingForResult;                // 54. Name src: FNV PDB
    bool bShowTrailer;                // 55. Name src: FNV PDB
    bool bNeedToLoadSettings;                // 56. Name src: FNV PDB
    bool bNeedtoClearNextSaveNumber;                // 57. Name src: FNV PDB
    bool bHandleSuccess;                // 58. Name src: FNV PDB
    bool bSaveDeviceChanged;                // 59 menus close themselves and reopen the options menu when set. Name src: FNV PDB
    bool bShowDeviceRemoved;                // 5A. Name src: FNV PDB
    bool bAskProfileRestart;                // 5B. Name src: FNV PDB
    bool bForceReload;                // 5C. Name src: FNV PDB
    bool bDuringLoad;                // 5D. Name src: FNV PDB
    UInt8 pad5E[2];    // 5E. Name src: inferred
};

// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1560 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern XNotifyListener* pXNotifyListener;
#endif

#endif

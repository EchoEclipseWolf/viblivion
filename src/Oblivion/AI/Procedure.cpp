// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Procedure.cpp).
#include "BSHavok/bhkCharacterController.h"
#include <intrin.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/Procedure.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00673980 XB1.2.1 0x824259A8 PC1.2 0x00673440 PC1.1 0x0065DE20 PC1.0 0x0065E070 XB1.0 ?.
SInt32 Procedure::GetProcedureCount(PACKAGE_PROCEDURE_TYPE aetype)
{
    SInt32 ivalue = -1;
    switch (aetype)
    {
    case 1:
        ivalue = 3;
        break;
    case 2:
        ivalue = 3;
        break;
    case 3:
        ivalue = 3;
        break;
    case 6:
        ivalue = 3;
        break;
    case 9:
        ivalue = 3;
        break;
    case 13:
        ivalue = 3;
        break;
    case 17:
        ivalue = 3;
        break;
    case 18:
        ivalue = 3;
        break;
    case 20:
        ivalue = 3;
        break;
    case 23:
        ivalue = 3;
        break;
    case 4:
        ivalue = 4;
        break;
    case 8:
        ivalue = 5;
        break;
    case 11:
        ivalue = 5;
        break;
    case 27:
        ivalue = 5;
        break;
    case 33:
        ivalue = 5;
        break;
    case 5:
        ivalue = 4;
        break;
    case 10:
        ivalue = 4;
        break;
    case 22:
        ivalue = 4;
        break;
    case 26:
        ivalue = 4;
        break;
    case 28:
        ivalue = 4;
        break;
    case 30:
        ivalue = 4;
        break;
    case 32:
        ivalue = 4;
        break;
    case 0:
        ivalue = 2;
        break;
    case 7:
        ivalue = 2;
        break;
    case 12:
        ivalue = 2;
        break;
    case 14:
        ivalue = 2;
        break;
    case 15:
        ivalue = 2;
        break;
    case 16:
        ivalue = 2;
        break;
    case 19:
        ivalue = 2;
        break;
    case 21:
        ivalue = 2;
        break;
    case 24:
        ivalue = 2;
        break;
    case 25:
        ivalue = 2;
        break;
    case 29:
        ivalue = 2;
        break;
    case 31:
        ivalue = 2;
        break;
    case 34:
        ivalue = 2;
        break;
    case 35:
        ivalue = 2;
        break;
    case 36:
        ivalue = 2;
        break;
    case 37:
        ivalue = 2;
        break;
    case 38:
        ivalue = 2;
        break;
    case 39:
        ivalue = 2;
        break;
    }
    return ivalue;
}

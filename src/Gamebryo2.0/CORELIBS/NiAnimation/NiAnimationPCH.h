// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h).
// Per-library header that every NiAnimation and NiParticle source includes first.
#ifndef GAMEBRYO_NIANIMATIONPCH_H
#define GAMEBRYO_NIANIMATIONPCH_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationSDM.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBRotKey.h"

// Loader registration statics. Name src: inferred
static int NiFloatKeyRegistered = NiFloatKey::RegisterLoader();
static int NiBezFloatKeyRegistered = NiBezFloatKey::RegisterLoader();
static int NiPosKeyRegistered = NiPosKey::RegisterLoader();
static int NiBezPosKeyRegistered = NiBezPosKey::RegisterLoader();
static int NiRotKeyRegistered = NiRotKey::RegisterLoader();
static int NiBezRotKeyRegistered = NiBezRotKey::RegisterLoader();
static int NiBoolKeyRegistered = NiBoolKey::RegisterLoader();
static int NiColorKeyRegistered = NiColorKey::RegisterLoader();
static int NiEulerRotKeyRegistered = NiEulerRotKey::RegisterLoader();
static int NiLinColorKeyRegistered = NiLinColorKey::RegisterLoader();
static int NiLinFloatKeyRegistered = NiLinFloatKey::RegisterLoader();
static int NiLinPosKeyRegistered = NiLinPosKey::RegisterLoader();
static int NiLinRotKeyRegistered = NiLinRotKey::RegisterLoader();
static int NiTCBPosKeyRegistered = NiTCBPosKey::RegisterLoader();
static int NiTCBRotKeyRegistered = NiTCBRotKey::RegisterLoader();
static int NiTCBFloatKeyRegistered = NiTCBFloatKey::RegisterLoader();
static int NiStepBoolKeyRegistered = NiStepBoolKey::RegisterLoader();
static int NiStepColorKeyRegistered = NiStepColorKey::RegisterLoader();
static int NiStepFloatKeyRegistered = NiStepFloatKey::RegisterLoader();
static int NiStepPosKeyRegistered = NiStepPosKey::RegisterLoader();
static int NiStepRotKeyRegistered = NiStepRotKey::RegisterLoader();

// Name src: Gamebryo 2.3.0.1
static NiAnimationSDM NiAnimationSDMObject;

#endif

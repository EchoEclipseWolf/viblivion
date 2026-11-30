// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTopicDef.h).
// Def header holds an enum.
#ifndef TESSHARED_TESTOPICDEF_H
#define TESSHARED_TESTOPICDEF_H

// Enum src: OR PDB
// Type location src: inferred.
enum DIALOGUE_EMOTION
{
    DE_NEUTRAL = 0,
    DE_ANGER = 1,
    DE_DISGUST = 2,
    DE_FEAR = 3,
    DE_SAD = 4,
    DE_HAPPY = 5,
    DE_SURPRISE = 6,
    DIALOGUE_EMOTION_COUNT = 7,
};

// Enum src: OR PDB
// Type location src: inferred.
enum DIALOGUE_TYPE
{
    DT_TOPIC = 0,
    DT_CONVERSATION = 1,
    DT_COMBAT = 2,
    DT_PERSUASION = 3,
    DT_DETECTION = 4,
    DT_SERVICE = 5,
    DT_MISCELLANEOUS = 6,
    DIALOGUE_TYPE_COUNT = 7,
};

// Enum src: OR PDB
// Type location src: inferred.
enum DIALOGUE_SPEAKER
{
    DS_TARGET = 0,
    DS_SELF = 1,
    DS_EITHER = 2,
    DIALOGUE_SPEAKER_COUNT = 3,
};

#endif

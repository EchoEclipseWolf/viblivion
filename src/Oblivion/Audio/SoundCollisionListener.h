// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/SoundCollisionListener.h).
#ifndef OBLIVION_SOUNDCOLLISIONLISTENER_H
#define OBLIVION_SOUNDCOLLISIONLISTENER_H

#include "BSHavok/bhkBackfaceCollisionListener.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS SoundCollisionListener. Name src: EXE
class SoundCollisionListener : public bhkBackfaceCollisionListener
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SoundCollisionListener() {}

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00405430 PC1.0 0x004056D0 XB1.0 ?.
    virtual ~SoundCollisionListener() {}
    // Plays the impact sound of a new contact point.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B4630 XB1.2.1 0x82470718 PC1.2 0x006B4010 PC1.1 0x0069B5B0 PC1.0 0x0069B520 XB1.0 ?.
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& arEvent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& arEvent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& arEvent);
};

#endif

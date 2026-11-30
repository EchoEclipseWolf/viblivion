// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBackfaceCollisionListener.h).
#ifndef BSHAVOK_BHKBACKFACECOLLISIONLISTENER_H
#define BSHAVOK_BHKBACKFACECOLLISIONLISTENER_H

#include "BSHavok/bhkCollisionListener.h"
#include "Types.h"

// CLASS bhkBackfaceCollisionListener. Name src: OR PDB
class hkCdBody;
class hkContactPointAddedEvent;
// Type location src: OR PDB.
class bhkBackfaceCollisionListener : public bhkCollisionListener
{
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D3D0 XB1.2.1 ? PC1.2 0x006E5800 PC1.1 0x006F7F30 PC1.0 0x006F8490 XB1.0 ?.
    static bool CheckBackface(const hkCdBody& arBody, hkContactPointAddedEvent& arEvent);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkBackfaceCollisionListener() { pListener = this; }
    // Inlined into ~SoundCollisionListener.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00405430 PC1.0 0x004056D0 XB1.0 ?.
    ~bhkBackfaceCollisionListener() { pListener = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void KillInstance()
    {
        if (pListener)
            delete pListener;
    }
    // Base contact callback: flags the event when either body hits a backface.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D4E0 XB1.2.1 ? PC1.2 0x006E5910 PC1.1 0x006F8010 PC1.0 0x006F8570 XB1.0 ?.
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& arEvent);

protected:
    friend class bhkWorld;
    static bhkBackfaceCollisionListener* pListener;
};

#endif

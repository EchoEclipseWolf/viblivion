// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPhantomOverlapListener.h).
#ifndef BSHAVOK_BHKPHANTOMOVERLAPLISTENER_H
#define BSHAVOK_BHKPHANTOMOVERLAPLISTENER_H

#include <hkdynamics/phantom/hkPhantomOverlapListener.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkPhantomOverlapListener. Name src: OR PDB
class bhkPhantomOverlapListener : public hkPhantomOverlapListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~bhkPhantomOverlapListener() { pListener = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void KillInstance()
    {
        if (pListener)
            delete pListener;
    }

protected:
    static bhkPhantomOverlapListener* pListener;
};

#endif

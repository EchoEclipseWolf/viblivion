// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HavokStreambufFactory.h).
#ifndef BSHAVOK_HAVOKSTREAMBUFFACTORY_H
#define BSHAVOK_HAVOKSTREAMBUFFACTORY_H

#include <hkbase/stream/hkStreambufFactory.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS HavokStreambufFactory. Name src: EXE
class HavokStreambufFactory : public hkStreambufFactory
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00534400 XB1.2.1 ? PC1.2 F0x0079DF50 PC1.1 F0x00528EA0 PC1.0 F0x005293F0 XB1.0 ?.
    virtual hkStreamWriter* openConsole(hkStreambufFactory::StdStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534310 XB1.2.1 0x82288BD0 PC1.2 0x00534220 PC1.1 0x00528DA0 PC1.0 0x005292F0 XB1.0 ?.
    virtual hkStreamReader* openReader(const char* apName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534340 XB1.2.1 0x82288C30 PC1.2 0x00534250 PC1.1 0x00528DD0 PC1.0 0x00529320 XB1.0 ?.
    virtual hkStreamWriter* openWriter(const char*);
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkCdVertex.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_HKCDVERTEX_H
#define HK_SDK_HKCOLLIDE_SHAPE_HKCDVERTEX_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>

// Type location src: TDU PDB.
class hkCdVertex : public hkVector4
{
public:
    // The vertex id lives in the low 16 bits of w; read as the whole int w (the game loads the word, callers
    // truncate).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getId() const { return reinterpret_cast<const int*>(this)[3]; }
    hkCdVertex(hkCdVertex*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdVertex() {}
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.h).
#ifndef NIBEZROTKEY_H
#define NIBEZROTKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"

// Type location src: OR PDB.
class NiBezRotKey : public NiRotKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezRotKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezRotKey (float fTime, float fAngle, const NiPoint3& axis);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezRotKey (float fTime, const NiQuaternion& quat);
    
protected:
    // intermediate quaternion values used for interpolation
    NiQuaternion m_IntQuat;  // Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.inl"

#endif

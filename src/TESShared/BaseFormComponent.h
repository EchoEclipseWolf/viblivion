// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BaseFormComponent.h).
#ifndef TESSHARED_BASEFORMCOMPONENT_H
#define TESSHARED_BASEFORMCOMPONENT_H

#include "Types.h"

// Base of every form building block (name, model, value, ...). Forms inherit
// several components; CopyFromBase/CompareWithBase take another component and
// dynamic_cast it to their own type.
// Type location src: OR PDB.
// CLASS BaseFormComponent. Name src: OR PDB
class BaseFormComponent
{
public:
    virtual void InitializeDataComponent() = 0;                                          // 00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearDataComponent();                                        // 01
    virtual void CopyComponent(BaseFormComponent* component) = 0;      // 02
    // Returns true when the components differ (or are of different types).
    virtual bool CompareComponent(BaseFormComponent* component) = 0;   // 03

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init() { InitializeDataComponent(); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Clear() { ClearDataComponent(); }
};

#endif

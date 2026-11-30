// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GenericStack.h).
#ifndef TESSHARED_GENERICSTACK_H
#define TESSHARED_GENERICSTACK_H

#include "Types.h"

// Fixed size stack; top is -1 when empty.
// Type location src: FNV PDB.
// CLASS Stack. Name src: OR PDB
template <class T, int N>
class Stack
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Stack() : top(-1) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void push(T aItem) { items[++top] = aItem; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T pop() { return items[top--]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int empty() { return top == -1; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int full() { return top + 1 == N; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void reset() { top = -1; }

    T items[N];                         // 000. Name src: inferred
    SInt32 top;                         // N * sizeof(T). Name src: OR PDB
};

#endif

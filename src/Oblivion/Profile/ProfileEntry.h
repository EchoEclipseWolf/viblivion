// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Profile/ProfileEntry.h).
#ifndef OBLIVION_PROFILEENTRY_H
#define OBLIVION_PROFILEENTRY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStopWatch.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "TESShared/BSString.h"
#include "Types.h"

class AverageEntry;

// Timed section of the profiler, as read by the averaging code. Only the members used so far.
// Type location src: inferred.
// CLASS ProfileEntry. Name src: OR PDB
class ProfileEntry : public NiRefObject
{
    friend class AverageEntry;
private:
    bool active;                                        // 08. Name src: OR PDB
public:
    UInt8 pad09[0x3];                                   // 09. Name src: inferred
private:
    BSStringT<char> sectionName;                        // 0C. Name src: OR PDB
    NiStopWatch stopWatch;                              // 14. Name src: OR PDB
    NiTPointerList<NiPointer<ProfileEntry> > children; // 24. Name src: OR PDB
    const ProfileEntry* pParent;                        // 34. Name src: OR PDB
    UInt32 time;                                        // 38. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTime() const { return time; }
private:
    // Name src: OR PDB
    ProfileEntry();
};

// Type location src: inferred.
// CLASS AverageEntry. Name src: EXE
class AverageEntry : public NiRefObject
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AverageEntry() {}
public:
    // FUNCTION PC1.2.1 0x006B9BD0 XB1.2.1 ? PC1.2 0x006B9600 PC1.1 0x006A0750 PC1.0 0x006A0610 XB1.0 ?.
    AverageEntry(const char* apName, const AverageEntry* apParent);

    // Appends a child entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9B40 XB1.2.1 ? PC1.2 0x006B9570 PC1.1 0x006A04E0 PC1.0 0x006A0380 XB1.0 ?.
    void AddChild(AverageEntry* apChild);
    // Divides the times of the tree by a frame count.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9610 XB1.2.1 ? PC1.2 0x006B8FF0 PC1.1 0x006A0320 PC1.0 0x006A02E0 XB1.0 ?.
    void Divide(UInt32 auiCount);
    // qsort comparator: larger time first.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B9640 XB1.2.1 ? PC1.2 0x006B9020 PC1.1 0x006A0260 PC1.0 0x006A0240 XB1.0 ?.
    static int Compare(const void* apA, const void* apB);
    // Index of the child with a name, or -1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B96F0 XB1.2.1 ? PC1.2 0x006B9120 PC1.1 0x006A0350 PC1.0 0x006A0310 XB1.0 ?.
    SInt32 GetChildIdx(const char* apName);
    // Sorts the children of the tree by time.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9930 XB1.2.1 ? PC1.2 0x006B9360 PC1.1 0x006A0560 PC1.0 0x006A0420 XB1.0 ?.
    void SortChildren();
    // Adds the times of a profile entry tree.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B9D10 XB1.2.1 ? PC1.2 0x006B9740 PC1.1 0x006A07E0 PC1.0 0x006A06A0 XB1.0 ?.
    void Accumulate(ProfileEntry* apEntry);
    // Adds an "Other" child holding the time the children do not account for.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9E10 XB1.2.1 ? PC1.2 0x006B9840 PC1.1 0x006A0A90 PC1.0 0x006A0950 XB1.0 ?.
    void CreateOtherEntry();
    // Draws the tree as debug text lines, children over a hundredth of the total indented.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9750 XB1.2.1 ? PC1.2 0x006B9180 PC1.1 0x006A08E0 PC1.0 0x006A07A0 XB1.0 ?.
    void Print(SInt32& aiY, SInt32 aiLineHeight, UInt32 auiTotal, const char* apPrefix) const;

private:
    BSStringT<char> sectionName;                                    // 08. Name src: OR PDB
    NiTPointerList<NiPointer<AverageEntry> > children;  // 10. Name src: OR PDB
    const AverageEntry* pParent;                              // 20. Name src: OR PDB
    UInt32 time;                                        // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTime() const { return time; }
};

#endif

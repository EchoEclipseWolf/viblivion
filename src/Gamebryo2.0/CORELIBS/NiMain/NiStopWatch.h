// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStopWatch.h).
#ifndef GAMEBRYO_NISTOPWATCH_H
#define GAMEBRYO_NISTOPWATCH_H

// Section timer.
// Type location src: Gamebryo 1.2.2.6.
// CLASS NiStopWatch. Name src: Gamebryo 1.2.2.6
class NiStopWatch
{
public:
    void Start();
    void Stop();
    void Hold();
    void Unhold();
    void Reset();

protected:
    unsigned int m_uiCount;     // 00. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiTime;      // 04. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiHoldTime;  // 08. Name src: Gamebryo 1.2.2.6
    bool m_bHold;               // 0C. Name src: Gamebryo 1.2.2.6
};

#endif

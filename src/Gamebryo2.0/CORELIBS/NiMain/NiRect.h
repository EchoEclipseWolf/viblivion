// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRect.h).
#ifndef GAMEBRYO_NIRECT_H
#define GAMEBRYO_NIRECT_H

// Type location src: FNV PDB.
// CLASS NiRect. Name src: Gamebryo 1.2.2.6
template <class T> class NiRect
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRect(T left = T(0), T right = T(0), T top = T(0), T bottom = T(0))
    {
        m_left = left;
        m_right = right;
        m_top = top;
        m_bottom = bottom;
    }

    T m_left, m_right, m_top, m_bottom;  // Name src: Gamebryo 1.2.2.6

    char* GetViewerString(const char* pPrefix) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070D270 XB1.2.1 0x825FF3A8 PC1.2 0x008D8980 PC1.1 0x00707A20 PC1.0 0x00707C00 XB1.0 ?.
template <> char* NiRect<float>::GetViewerString(const char* pPrefix) const;

#endif

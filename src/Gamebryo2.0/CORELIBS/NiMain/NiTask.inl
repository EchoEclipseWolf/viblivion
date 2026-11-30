// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTask.inl).
// Inline functions of NiTask.h; included at the end of it, like Gamebryo's NiTask.inl.

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTask::SetStatus(TaskStatus eStatus)
{
    m_eStatus = eStatus;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825C16C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline NiTask::NiTask()
    : m_eStatus(IDLE)
{
}

// FUNCTION PC1.2.1 0x0056B7C0 XB1.2.1 0x825CC308 PC1.2 0x0056B6E0 PC1.1 0x0055EDA0 PC1.0 0x0055F3F0 XB1.0 ?.
inline NiTask::~NiTask() throw()
{
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0056B700 XB1.2.1 0x821AD730 PC1.2 0x0056B620 PC1.1 0x0055ED20 PC1.0 0x0055F370 XB1.0 ?.
inline bool NiTask::Clear()
{
    if (m_eStatus == ABORTED || m_eStatus == COMPLETED)
        return true;
    return false;
}

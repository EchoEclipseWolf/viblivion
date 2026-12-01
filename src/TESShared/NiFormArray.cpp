// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/NiFormArray.cpp).
#include <float.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObject.h"
#include <time.h>

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F3C0 XB1.2.1 0x821C50B8 PC1.2 0x00494D10 PC1.1 0x00523F30 PC1.0 0x0048DB00 XB1.0 ?.
void NiFormArray::InsertFormAt(UInt32 aiIndex, TESForm* apForm)
{
    Compact();
    if (aiIndex > m_uiSize)
    {
        if (aiIndex >= m_uiMaxSize)
            SetSize(aiIndex + m_uiGrowBy);
        SetAt(aiIndex, apForm);
    }
    else
    {
        UInt32 newsize = m_uiSize + 1;
        if (m_uiMaxSize < newsize)
            SetSize(m_uiGrowBy + newsize);
        memmove(&m_pBase[aiIndex + 1], &m_pBase[aiIndex], (m_uiSize - aiIndex) * sizeof(*m_pBase));
        m_uiSize++;
        m_uiESize = m_uiSize;
        m_pBase[aiIndex] = apForm;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494E90 XB1.2.1 ? PC1.2 0x00494CB0 PC1.1 0x0048D780 PC1.0 0x0048DAA0 XB1.0 ?.
UInt32 NiFormArray::GetIndexForForm(TESForm* apForm)
{
    SInt32 result = -1;
    if (apForm)
    {
        UInt32 icount = m_uiSize;
        if (icount)
        {
            for (UInt32 i = 0; i < icount; i++)
            {
                if (m_pBase[i] == apForm)
                {
                    result = i;
                    break;
                }
            }
        }
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494ED0 XB1.2.1 ? PC1.2 0x00494CF0 PC1.1 0x0048D7C0 PC1.0 0x0048DAE0 XB1.0 ?.
TESForm* NiFormArray::GetFormAt(UInt32 aiIndex)
{
    TESForm* result = 0;
    if (aiIndex < m_uiSize)
        result = m_pBase[aiIndex];
    return result;
}


// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLoadScreen.cpp).
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESWorldSpace.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F99C0 XB1.2.1 0x822403A8 PC1.2 0x004F9A50 PC1.1 0x004EF470 PC1.0 0x004EF950 XB1.0 ?.
void TESLoadScreen::ClearLoadFormList()
{
    BSSimpleList<LOAD_FORM_DATA*>* plist = &LoadFormList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        delete plist->m_item;
        plist = plist->m_pkNext;
    }
    this->LoadFormList.RemoveAll();
}

// FUNCTION PC1.2.1 0x004F9CF0 XB1.2.1 ? PC1.2 0x004F9D80 PC1.1 0x004EF860 PC1.0 0x004EFD40 XB1.0 ?.
TESLoadScreen::~TESLoadScreen()
{
    ClearLoadFormList();
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004F9D90 XB1.2.1 0x8223FD00 PC1.2 0x004F9E20 PC1.1 0x004EF8F0 PC1.0 0x004EFDD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F96E0 XB1.2.1 0x8223FDE0 PC1.2 0x004F9770 PC1.1 0x004EF310 PC1.0 0x004EF7D0 XB1.0 ?.
void TESLoadScreen::Save()
{
    StartForm();
    CloseForm();
}

// FUNCTION PC1.2.1 0x004F9A40 XB1.2.1 ? PC1.2 0x004F9AD0 PC1.1 0x004EF7D0 PC1.0 0x004EFCB0 XB1.0 ?.
TESLoadScreen::TESLoadScreen()
{
    SetFormType(LSCR_ID);
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9AE0 XB1.2.1 0x8223FDA8 PC1.2 0x004F9B70 PC1.1 0x004EF4D0 PC1.0 0x004EF9B0 XB1.0 ?.
void TESLoadScreen::ClearData()
{
    ClearLoadFormList();
    TESForm::ClearData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9700 XB1.2.1 0x8223FE18 PC1.2 0x004F9790 PC1.1 0x004EF4E0 PC1.0 0x004EF9C0 XB1.0 ?.
bool TESLoadScreen::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'CSED':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                cDescText.Set(pMessage, 0);
            }
            break;
        case 'MANF':
            {
                Warning("File %s contains old data for loadscreen %s (%08X).",
                             apFile->GetFilename(), GetFormEditorID(), GetFormID());
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'MANL':
            {
                LOAD_FORM_DATA* pdata = new LOAD_FORM_DATA;
                apFile->GetChunkData(pdata, 0xC);
                LoadFormList.AddHead(pdata);
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9890 XB1.2.1 0x82240020 PC1.2 0x004F9920 PC1.1 0x004EF330 PC1.0 0x004EF810 XB1.0 ?.
void TESLoadScreen::InitItem()
{
    if (!GetInitialized())
    {
        for (BSSimpleList<LOAD_FORM_DATA*>* plist = &LoadFormList; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            LOAD_FORM_DATA* pdata = plist->m_item;
            if (pdata->iFormID)
                AddCompileIndex(pdata->iFormID, GetFile(-1));
            if (pdata->iWorldID)
                AddCompileIndex(pdata->iWorldID, GetFile(-1));
        }
        SetInitialized(1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9AF0 XB1.2.1 0x822400F0 PC1.2 0x004F9B80 PC1.1 0x004EF620 PC1.0 0x004EFB00 XB1.0 ?.
void TESLoadScreen::Copy(TESForm* apCopy)
{
    TESLoadScreen* pcopy = dynamic_cast<TESLoadScreen*>(apCopy);
    if (!pcopy)
        return;
    ClearLoadFormList();
    BSSimpleList<LOAD_FORM_DATA*>* pcopylist = &pcopy->LoadFormList;
    BSSimpleList<LOAD_FORM_DATA*>* plist = &this->LoadFormList;
    for (; pcopylist && (!pcopylist->IsEmpty()); pcopylist = pcopylist->m_pkNext)
    {
        LOAD_FORM_DATA* item = pcopylist->m_item;
        if (item)
        {
            BSSimpleList<LOAD_FORM_DATA*>* last = plist;
            while (last->m_pkNext)
                last = last->m_pkNext;
            if (last->m_item)
                last->m_pkNext = new BSSimpleList<LOAD_FORM_DATA*>(item);
            else
                last->m_item = item;
        }
        if (plist->GetNext())
            plist = plist->m_pkNext;
    }
    CopyAllComponents(pcopy);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9900 XB1.2.1 0x82240228 PC1.2 0x004F9990 PC1.1 0x004EF3A0 PC1.0 0x004EF880 XB1.0 ?.
bool TESLoadScreen::Compare(TESForm* apCompare)
{
    TESLoadScreen* pcomp = dynamic_cast<TESLoadScreen*>(apCompare);
    if (!pcomp)
        return true;
    BSSimpleList<LOAD_FORM_DATA*>* pcomplist = &pcomp->LoadFormList;
    if (this->LoadFormList.ItemsInList() != pcomplist->ItemsInList())
        return true;
    for (BSSimpleList<LOAD_FORM_DATA*>* node = pcomplist;
         node && (!node->IsEmpty()); node = node->m_pkNext)
    {
        LOAD_FORM_DATA* item = node->m_item;
        BSSimpleList<LOAD_FORM_DATA*>* search = &LoadFormList;
        while (search && search->m_item != item)
            search = search->m_pkNext;
        if (!search)
            return true;
    }
    return CompareAllComponents(pcomp) ? true : false;
}

// Folder of the loading screen textures.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F96F0 XB1.2.1 ? PC1.2 0x004F9780 PC1.1 0x004EF320 PC1.0 0x004EF7E0 XB1.0 ?.
char* TESLoadScreen::GetDefaultPath()
{
    return "Textures\\Menus\\Loading\\";
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F99B0 XB1.2.1 0x82240390 PC1.2 0x004F9A40 PC1.1 0x004EF460 PC1.0 0x004EF940 XB1.0 ?.
const char* TESLoadScreen::GetDescription(TESForm* apForm, CHUNK_ID aeChunk)
{
    return cDescText.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9BB0 XB1.2.1 0x82240460 PC1.2 0x004F9C40 PC1.1 0x004EF690 PC1.0 0x004EFB70 XB1.0 ?.
bool TESLoadScreen::CanDisplayForForm(TESForm* apLoadingForm)
{
    BSSimpleList<LOAD_FORM_DATA*>* plist = &LoadFormList;
    bool bretval = false;
    if (plist->IsEmpty())
        bretval = true;
    else if (apLoadingForm)
    {
        bool bSearch = true;
        UInt32 uiDirect;
        UInt32 uiIndirect;
        UInt32 uiGrid;
        switch (apLoadingForm->GetFormType())
        {
        case CELL_ID:
        {
            TESObjectCELL* pcell = (TESObjectCELL*)apLoadingForm;
            if (pcell->GetInterior())
            {
                uiDirect = pcell->GetFormID();
                uiIndirect = 0;
                uiGrid = 0;
                break;
            }
            TESWorldSpace* pworld = pcell->GetWorldSpace();
            if (!pworld)
            {
                bSearch = false;
                break;
            }
            uiIndirect = pworld->GetFormID();
            uiDirect = 0;
            uiGrid = TESWorldSpace::GetKeyForCellCoord(pcell->GetDataX(), pcell->GetDataY());
            break;
        }
        case WRLD_ID:
            uiDirect = apLoadingForm->GetFormID();
            uiIndirect = 0;
            uiGrid = 0;
            break;
        case REFR_ID:
        case ACHR_ID:
        case ACRE_ID:
        {
            TESObjectREFR* pRef = (TESObjectREFR*)apLoadingForm;
            TESObjectCELL* pcell = pRef->GetParentCell();
            if (pcell && pcell->GetInterior())
            {
                uiDirect = pcell->GetFormID();
                uiIndirect = 0;
                uiGrid = 0;
                break;
            }
            TESWorldSpace* pworld = pRef->GetWorldSpace();
            if (!pworld)
            {
                bSearch = false;
                break;
            }
            uiIndirect = pworld->GetFormID();
            uiDirect = 0;
            uiGrid = TESWorldSpace::GetKeyForWorldCoord(pRef->GetLocationOnReference());
            break;
        }
        default:
            bSearch = false;
            break;
        }
        if (bSearch)
        {
            for (BSSimpleList<LOAD_FORM_DATA*>* pNode = (BSSimpleList<LOAD_FORM_DATA*>*)&LoadFormList; pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
            {
                LOAD_FORM_DATA* pdata = pNode->m_item;
                if (uiDirect)
                {
                    if (pdata->iFormID == uiDirect)
                    {
                        bretval = true;
                        break;
                    }
                }
                else if (uiIndirect && pdata->iWorldID == uiIndirect && pdata->iCellKey == uiGrid)
                {
                    bretval = true;
                    break;
                }
            }
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9A20 XB1.2.1 ? PC1.2 0x004F9AB0 PC1.1 0x004EF4B0 PC1.0 0x004EF990 XB1.0 ?.
bool TESLoadScreen::IsDefaultLoadScreen()
{
    return LoadFormList.IsEmpty();
}

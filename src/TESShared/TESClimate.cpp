// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESClimate.cpp).
#include <malloc.h>
#include <string.h>
#include "TESShared/MessageHandler.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESWeather.h"

// FUNCTION PC1.2.1 0x004BEC50 XB1.2.1 0x821F2BF8 PC1.2 0x004BEBC0 PC1.1 0x004B5950 PC1.0 0x004B5A90 XB1.0 ?.
TESClimate::TESClimate()
{
    SetFormType(CLMT_ID);
    InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BEC30 XB1.2.1 0x821F2D40 PC1.2 0x004BEBA0 PC1.1 0x004B5780 PC1.0 0x004B58C0 XB1.0 ?.
void TESClimate::InitializeData()
{
    memset(ucData, 0, 6);
    SetMoonPhaseDays(3);
}

// FUNCTION PC1.2.1 0x004BE940 XB1.2.1 ? PC1.2 0x004BE8B0 PC1.1 0x004B5700 PC1.0 0x004B5840 XB1.0 ?.
TESClimate::~TESClimate()
{
    TESForm::ClearData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BECF0 XB1.2.1 0x821F2D60 PC1.2 0x004BEC60 PC1.1 0x004B5A00 PC1.0 0x004B5B40 XB1.0 ?.
bool TESClimate::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CLMT_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'LDOM':
            TESModel::LoadModelChunk(&mNightSky, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANF':
        case 'MANG':
        case 'MANH':
        case 'MANI':
        case 'MANJ':
        case 'MANK':
        case 'MANL':
        case 'MANM':
        case 'MANN':
        case 'MANO':
        case 'MANP':
            if ((SInt32)(chunkid - 'MANF') < 2)
                TESTexture::LoadTextureChunk(&txSkyObjects[chunkid - 'MANF'], apFile);
            break;
        case 'TSLW':
            {
                bool bstatus = MessageHandler::QDisableWarningMessageBox();
                SInt32 icount = MessageHandler::QWarningCount();
                MessageHandler::SetDisableWarningMessageBox(true);
                TESWeatherList::LoadWeatherListChunk(&weatherList, apFile, this);
                MessageHandler::SetDisableWarningMessageBox(bstatus);
                if (MessageHandler::QWarningCount() > icount)
                    Warning("Warnings were encountered while loading weather list chunk from climate %s",
                                 GetFormEditorID());
            }
            break;
        case 'MANT':
            apFile->GetChunkData(ucData, 6);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BE9D0 XB1.2.1 0x821F2F20 PC1.2 0x004BE940 PC1.1 0x004B57A0 PC1.0 0x004B58E0 XB1.0 ?.
void TESClimate::Save()
{
    StartForm();
    weatherList.Save(WLST_ID);
    for (SInt32 i = 0; i < 2; i++)
        txSkyObjects[i].Save((CHUNK_ID)(FNAM_ID + i));
    mNightSky.Save(MODL_ID, MODB_ID, MODT_ID);
    AddChunk(TNAM_ID, ucData, 6);
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BEA40 XB1.2.1 0x821F3010 PC1.2 0x004BE9B0 PC1.1 0x004B5810 PC1.0 0x004B5950 XB1.0 ?.
void TESClimate::Copy(TESForm* apCopy)
{
    TESClimate* pcopy = dynamic_cast<TESClimate*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        weatherList.CopyComponent(&pcopy->weatherList, 0);
        for (UInt32 i = 0; i < 2; i++)
            txSkyObjects[i].CopyComponent(&pcopy->txSkyObjects[i]);
        mNightSky.CopyComponent(&pcopy->mNightSky);
        memcpy(ucData, pcopy->ucData, 6);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BEAD0 XB1.2.1 0x821F30D0 PC1.2 0x004BEA40 PC1.1 0x004B58A0 PC1.0 0x004B59E0 XB1.0 ?.
bool TESClimate::Compare(TESForm* apCompare)
{
    TESClimate* pcomp = dynamic_cast<TESClimate*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    for (SInt32 i = 0; i < 2; i++)
    {
        if (txSkyObjects[i].CompareComponent(&pcomp->txSkyObjects[i]))
            return true;
    }
    if (mNightSky.CompareComponent(&pcomp->mNightSky))
        return true;
    else if (weatherList.CompareComponent(&pcomp->weatherList))
        return true;
    else
        return memcmp(ucData, pcomp->ucData, 6) ? true : false;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BEE70 XB1.2.1 0x821F31F0 PC1.2 0x004BEDE0 PC1.1 0x004B5B60 PC1.0 0x004B5CA0 XB1.0 ?.
void TESClimate::MakeDefault()
{
    txSkyObjects[0].SetTextureName("Sky\\Sun.dds");
    this->txSkyObjects[1].SetTextureName("Sky\\SunGlare.dds");
    mNightSky.SetModel("Sky\\Stars.nif");
    ucData[0] = 0x24;
    ucData[1] = 0x2A;
    ucData[2] = 0x6C;
    ucData[3] = 0x72;
    ucData[4] = 0;
    ucData[5] = 0xC3;
    weatherList.RemoveAll();
    WeatherEntry* pEntry = new WeatherEntry;
    pEntry->pWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(0x15E));
    pEntry->uiChance = 100;
    if (pEntry->pWeather)
    {
        this->weatherList.AddHead(pEntry);
        return;
    }
    delete pEntry;
    Warning("Unable to add default weather to default climate.  ( TESClimate::MakeDefault() )");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESClimate::SetMoonPhaseDays(UInt32 aucDays)
{
    ucData[5] = (ucData[5] & 0xC0) | (aucDays & 0x3F);
}

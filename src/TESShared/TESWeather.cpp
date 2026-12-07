// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeather.cpp).
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/TESClimate.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESWeather.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EE8C0 XB1.2.1 0x82230568 PC1.2 0x004EE890 PC1.1 0x004E44E0 PC1.0 0x004E4710 XB1.0 ?.
void TESWeather::MakeDefault()
{
    cloudTexture[1].SetTextureName("Sky\\CloudsCloudy.dds");
    this->cloudTexture[0].SetTextureName("Sky\\CloudsClear.dds");
    ucWeatherData[2] = ucWeatherData[1] = ucWeatherData[0] = 0x33;
    this->ucWeatherData[9] = this->ucWeatherData[7] = this->ucWeatherData[5] = this->ucWeatherData[4] = this->ucWeatherData[3] = 0xFF;
    fFogData[0] = fFogData[2] = 27852.8f;
    this->fFogData[1] = this->fFogData[3] = 163840.0f;
    uiColorData[0][0] = uiColorData[7][0] = 0x846C66;
    uiColorData[0][1] = uiColorData[7][1] = 0x71533E;
    uiColorData[0][2] = uiColorData[7][2] = 0x846D66;
    uiColorData[0][3] = uiColorData[7][3] = 0x100A05;
    uiColorData[1][0] = uiColorData[8][0] = 0x5F6DB6;
    uiColorData[1][1] = uiColorData[8][1] = 0xD19A83;
    uiColorData[1][2] = uiColorData[8][2] = 0x5782A8;
    uiColorData[1][3] = uiColorData[8][3] = 0x261B0F;
    uiColorData[2][0] = uiColorData[9][0] = 0x5B4B46;
    uiColorData[2][1] = uiColorData[9][1] = 0x9B9B9B;
    uiColorData[2][2] = uiColorData[9][2] = 0x6C5953;
    ucWeatherData[6] = 0;
    ucWeatherData[8] = 0;
    ucWeatherData[10] = 0x32;
    ucWeatherData[11] = 0;
    uiColorData[2][3] = uiColorData[9][3] = 0x1C140F;
    uiColorData[3][0] = 0x252212;
    uiColorData[3][1] = 0x857065;
    uiColorData[3][2] = 0x35221A;
    uiColorData[3][3] = 0x281C15;
    uiColorData[4][0] = 0x79A5FF;
    uiColorData[4][1] = 0xCAEDFF;
    uiColorData[4][2] = 0x499AE2;
    uiColorData[4][3] = 0x764D34;
    uiColorData[5][0] = 0x779FF2;
    uiColorData[5][1] = 0xBED9DE;
    uiColorData[5][2] = 0x9DBDFF;
    uiColorData[5][3] = 0x000000;
}

// FUNCTION PC1.2.1 0x004EEAF0 XB1.2.1 0x8222FB00 PC1.2 0x004EEAC0 PC1.1 0x004E4700 PC1.0 0x004E4930 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BEC10 XB1.2.1 0x821F2CA0 PC1.2 0x004BEB80 PC1.1 0x004B59E0 PC1.0 0x004B5B20 XB1.0 ?.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EE140 XB1.2.1 0x8222FEF8 PC1.2 0x004EE110 PC1.1 0x004E4030 PC1.0 0x004E4260 XB1.0 ?.
void TESWeather::Save()
{
    StartForm();
    cloudTexture[1].Save(CNAM_ID);
    this->cloudTexture[0].Save(DNAM_ID);
    precipNIF.Save(MODL_ID, MODB_ID, MODT_ID);
    AddChunk(NAM0_ID, uiColorData, sizeof(uiColorData));
    AddChunk(FNAM_ID, fFogData, sizeof(fFogData));
    AddChunk(HNAM_ID, fHDRData, sizeof(fHDRData));
    AddChunk(DATA_ID, ucWeatherData, sizeof(ucWeatherData));
    for (BSSimpleList<void*>* psl = &soundList; psl && psl->GetItem(); psl = psl->m_pkNext)
    {
        WeatherSound sound = *static_cast<const WeatherSound*>(psl->m_item);
        sound.uiSoundFormID = GetNumericIDForSave(sound.uiSoundFormID);
        static_assert(sizeof(sound) == 8, "SNAM stores the sound FormID and sound type");
        AddChunk(SNAM_ID, &sound, sizeof(sound));
    }
    CloseForm();
}

// FUNCTION PC1.2.1 0x004EE7C0 XB1.2.1 0x8222FA70 PC1.2 0x004EE790 PC1.1 0x004E43E0 PC1.0 0x004E4610 XB1.0 ?.
TESWeather::TESWeather()
{
    SetFormType(WTHR_ID);
    InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EDF20 XB1.2.1 0x8222FB90 PC1.2 0x004EDEF0 PC1.1 0x004E3E20 PC1.0 0x004E4050 XB1.0 ?.
bool TESWeather::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != WTHR_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            if (apFile->GetChunkSize() == 0xF)
                apFile->GetChunkData(ucWeatherData, 0xF);
            else if (apFile->GetChunkSize() == 0xC)
            {
                apFile->GetChunkData(this->ucWeatherData, 0xC);
                memset(&ucWeatherData[0xC], 0xFF, 3);
            }
            break;
        case '0MAN':
            if (apFile->GetChunkSize() == sizeof(uiColorData))
                apFile->GetChunkData(this->uiColorData, sizeof(this->uiColorData));
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LDOM':
        case 'BDOM':
            TESModel::LoadModelChunk(&precipNIF, apFile);
            break;
        case 'MANC':
            TESTexture::LoadTextureChunk(&cloudTexture[1], apFile);
            break;
        case 'MAND':
            TESTexture::LoadTextureChunk(&this->cloudTexture[0], apFile);
            break;
        case 'MANF':
            apFile->GetChunkData(fFogData, sizeof(fFogData));
            break;
        case 'MANH':
            apFile->GetChunkData(fHDRData, sizeof(fHDRData));
            break;
        case 'MANS':
            {
                WeatherSound* pWeatherSound = new WeatherSound;
                apFile->GetChunkData(pWeatherSound, sizeof(WeatherSound));
                AddCompileIndex(pWeatherSound->uiSoundFormID, apFile);
                soundList.Append(pWeatherSound);
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EE200 XB1.2.1 0x82230050 PC1.2 0x004EE1D0 PC1.1 0x004E40F0 PC1.0 0x004E4320 XB1.0 ?.
void TESWeather::Copy(TESForm* apCopy)
{
    TESWeather* pcopy = dynamic_cast<TESWeather*>(apCopy);
    if (!pcopy)
        return;
    CopyAllComponents(pcopy);
    for (TESWeather::CloudLayer l = TESWeather::UPPER; l < TESWeather::NUM_LAYERS; ++l)
        cloudTexture[l].CopyComponent(&pcopy->cloudTexture[l]);
    precipNIF.CopyComponent(&pcopy->precipNIF);
    memcpy(ucWeatherData, pcopy->ucWeatherData, sizeof(ucWeatherData));
    memcpy(uiColorData, pcopy->uiColorData, sizeof(uiColorData));
    memcpy(fFogData, pcopy->fFogData, sizeof(fFogData));
    memcpy(fHDRData, pcopy->fHDRData, sizeof(fHDRData));
    soundList.RemoveAll();
    for (BSSimpleList<void*>* psl = &pcopy->soundList; psl && psl->GetItem(); psl = psl->m_pkNext)
    {
        WeatherSound* copy = new WeatherSound(((WeatherSound*)psl->m_item)->uiSoundFormID, ((WeatherSound*)psl->m_item)->eType);
#ifndef XENON
        if (copy)
#endif
            this->soundList.AddTail(copy);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EE370 XB1.2.1 0x822301F8 PC1.2 0x004EE340 PC1.1 0x004E4270 PC1.0 0x004E44A0 XB1.0 ?.
bool TESWeather::Compare(TESForm* apCompare)
{
    TESWeather* pcomp = dynamic_cast<TESWeather*>(apCompare);
    if (!pcomp)
        return true;
    BSSimpleList<void*>* pCompSL = &pcomp->soundList;
    BSSimpleList<void*>* pThisSL = &this->soundList;
    if (pCompSL->ItemsInList() == pThisSL->ItemsInList())
    {
        for (; pCompSL && pThisSL && pCompSL->GetItem() && pThisSL->GetItem();
             pCompSL = pCompSL->m_pkNext, pThisSL = pThisSL->m_pkNext)
        {
            if (memcmp(pCompSL->m_item, pThisSL->m_item, sizeof(WeatherSound)))
                return true;
        }
        for (TESWeather::CloudLayer l = TESWeather::UPPER; l < TESWeather::NUM_LAYERS; ++l)
        {
            if (((TESTexture*)GetCloudTexture(l))->CompareComponent(&pcomp->cloudTexture[l]))
                return true;
        }
        return CompareAllComponents(pcomp) || precipNIF.CompareComponent(&pcomp->precipNIF)
            || memcmp(ucWeatherData, pcomp->ucWeatherData, sizeof(ucWeatherData)) != 0
            || memcmp(uiColorData, pcomp->uiColorData, sizeof(uiColorData)) != 0
            || memcmp(fFogData, pcomp->fFogData, sizeof(fFogData)) != 0
            || memcmp(fHDRData, pcomp->fHDRData, sizeof(fHDRData)) != 0;
    }
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EE770 XB1.2.1 ? PC1.2 0x004EE740 PC1.1 - PC1.0 - XB1.0 ?.
#endif
void TESWeather::WeatherSoundList::FlushList()
{
    BSSimpleList<void*>* node = this;
    while (node && node->m_item)
    {
        delete (WeatherSound*)node->m_item;
        node = node->m_pkNext;
    }
    RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EDED0 XB1.2.1 0x82230490 PC1.2 0x004EDEA0 PC1.1 0x004E3DD0 PC1.0 0x004E4000 XB1.0 ?.
void TESWeather::InitializeData()
{
    memset(uiColorData, 0, sizeof(uiColorData));
    memset(ucWeatherData, 0, sizeof(ucWeatherData));
    memset(fFogData, 0, sizeof(fFogData));
    memset(fHDRData, 0, sizeof(fHDRData));
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EE8A0 XB1.2.1 0x82230508 PC1.2 0x004EE870 PC1.1 0x004E44A0 PC1.0 0x004E46D0 XB1.0 ?.
void TESWeather::ClearData()
{
    soundList.FlushList();
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004EEA60 XB1.2.1 ? PC1.2 0x004EEA30 PC1.1 0x004E4680 PC1.0 0x004E48B0 XB1.0 ?.
TESWeather::~TESWeather()
{
    ClearData();
}


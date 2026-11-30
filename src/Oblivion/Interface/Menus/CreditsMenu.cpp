// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/CreditsMenu.cpp).
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FBCE0 XB1.2.1 ? PC1.2 0x009FBA00 PC1.1 0x009CAFB0 PC1.0 0x009BB360 XB1.0 ?.
// DEST PC1.2.1 0x00A24A80 XB1.2.1 ? PC1.2 0x00A247A0 PC1.1 0x009F9890 PC1.0 0x009E8210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13FC4 XB1.2.1 0x82A74D5C PC1.2 0x00B13FC4 PC1.1 0x00AFBDB0 PC1.0 0x00AE2808 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed:Menu", 4e+01f);

// FUNCTION PC1.2.1 0x0059C9D0 XB1.2.1 0x82303DC0 PC1.2 0x0059C8F0 PC1.1 0x0058F550 PC1.0 0x0058F750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B290 XB1.2.1 ? PC1.2 0x00B3B290 PC1.1 0x00AFBD74 PC1.0 0x00AE27CC XB1.0 ?. Name src: OR PDB
bool bPlayingCreditsMenuMovie;

// FUNCTION PC1.2.1 0x0059C960 XB1.2.1 ? PC1.2 0x0059C880 PC1.1 0x0058F2A0 PC1.0 0x0058F4A0 XB1.0 ?.
CreditsMenu::CreditsMenu()
{
    eFont = FONT_2;
    iJustification = 1;
    pClickRect = 0;
    iFileOffset = 0;
    iFileSize = 0;
    pFileData = 0;
    pScrollRoot = 0;
    iX = 0;
    iY = 0;
    Color = NiColorA::WHITE;
    bPlayingCreditsMenuMovie = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059C930 XB1.2.1 0x82304338 PC1.2 0x0059C850 PC1.1 0x0058F430 PC1.0 0x0058F630 XB1.0 ?.
void CreditsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == eClickRect)
        pClickRect = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059CB30 XB1.2.1 0x82304450 PC1.2 0x0059CA50 PC1.1 0x0058F500 PC1.0 0x0058F700 XB1.0 ?.
bool CreditsMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (aiButton != Interface::eButtonIdleEvent && aiButton != Interface::eButtonNone && aiButton != Interface::eButtonDPadDown && aiButton != Interface::eButtonDPadLeft && aiButton != Interface::eButtonDPadRight && aiButton != Interface::eButtonDPadUp
        && afValue >= 1.0)
    {
        Close();
        return true;
    }
    return false;
}

// Credits scroll speed.
// GLOBAL PC1.2.1 0x00B13FC4 XB1.2.1 0x82A74D5C PC1.2 0x00B13FC4 PC1.1 0x00AFBDB0 PC1.0 0x00AE2808 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fCreditsScrollSpeed;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059C9F0 XB1.2.1 0x82304270 PC1.2 0x0059C910 PC1.1 0x0058F3B0 PC1.0 0x0058F5B0 XB1.0 ?.
void CreditsMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eCreditsMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
            Tile* mainTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
            MainMenu* mainMenu = dynamic_cast<MainMenu*>(mainTile->GetMenu());
            if (mainMenu)
                mainMenu->ShowButtons();
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059CA70 XB1.2.1 0x82304348 PC1.2 0x0059C990 PC1.1 0x0058F450 PC1.0 0x0058F650 XB1.0 ?.
void CreditsMenu::DoIdle()
{
    Controls* pcontrols = appMain->GetControls();
    if (pcontrols->GetMouseButton(0, 1) || pcontrols->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED) || pcontrols->CheckMenuButton(Interface::eButtonA) == 2)
        Close();
    if (pScrollRoot)
    {
        NiPoint3 pos = pScrollRoot->GetLocalTransform().m_Translate;
        pos.z = appTimer.fDelta * fCreditsScrollSpeed.uValue.f + pos.z;
        pScrollRoot->SetTranslate(pos);
        pScrollRoot->Update(0.0f, 1);
        float fdoubleBound = pScrollRoot->GetWorldBound().m_fRadius * 2;
        if (pos.z > fdoubleBound)
            Close();
    }
}

// FUNCTION PC1.2.1 0x0059C890 XB1.2.1 0x82303DC0 PC1.2 0x0059C7B0 PC1.1 0x0058F320 PC1.0 0x0058F520 XB1.0 ?.
CreditsMenu::~CreditsMenu()
{
    if (bPlayingCreditsMenuMovie)
    {
        Tile* mainTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
        if (mainTile)
        {
            MainMenu* mainMenu = dynamic_cast<MainMenu*>(mainTile->GetMenu());
            if (mainMenu)
                mainMenu->ShowButtons();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059CB70 XB1.2.1 0x82304CA0 PC1.2 0x0059CA90 PC1.1 0x0058F570 PC1.0 0x0058F770 XB1.0 ?.
void CreditsMenu::GetString(BSStringT<char>* apString)
{
    char message[260];
    char* pBuffer = pFileData;
    char ch = pBuffer[iFileOffset];
    UInt32 istringOffset = 0;
    while (ch != '\r')
    {
        if (ch == '<' || ch == '>' || ch == '*')
            break;
        if (iFileOffset >= iFileSize)
            break;
        message[istringOffset++] = ch;
        iFileOffset++;
        if (iFileOffset < iFileSize)
            ch = pBuffer[iFileOffset];
    }
    message[istringOffset] = 0;
    apString->Set(message, 0);
}


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059D680 XB1.2.1 0x82303E78 PC1.2 0x0059D5A0 PC1.1 0x005900C0 PC1.0 0x005902C0 XB1.0 ?.
bool CreditsMenu::Create()
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eCreditsMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\credits_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x417)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        CreditsMenu* pme = dynamic_cast<CreditsMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Credits Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (bPlayingCreditsMenuMovie)
        {
            Tile* pbackgroundTile = ptile->GetChildByName("background");
            if (pbackgroundTile)
                pbackgroundTile->Set(Tile::eAlpha, 0.0f);
            Tile* pmainTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
            if (pmainTile)
            {
                MainMenu* pmainMenu = dynamic_cast<MainMenu*>(pmainTile->GetMenu());
                if (pmainMenu)
                    pmainMenu->HideButtons();
            }
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        ptile->Set(Tile::eUser0, (float)(pin->IsInMenuMode()));
        pme->InitCreditsRoot();
        if ((float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth() != 0.75f)
        {
            NiAVObject* pnode = pme->pClickRect->GetModel();
            NiPoint3 pos = pnode->GetLocalTransform().m_Translate;
            pos.x = pos.x + 214.0f;
            pnode->SetTranslate(pos);
            pnode->Update(0.0f, 0);
        }
        return true;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CreditsMenu::SkipLine()
{
    while (pFileData[iFileOffset] != '\n' && iFileOffset < iFileSize)
        ++iFileOffset;
}

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CreditsMenu::SkipKey()
{
    for (;;)
    {
        if (pFileData[iFileOffset] == '>')
        {
            ++iFileOffset;
            break;
        }
        if (++iFileOffset >= iFileSize)
            break;
    }
}

// Builds the credits scroll from Data\Credits.txt: each line is a text object in the current font, colour and
// justification; '*' lines are comments and tags set the position (<X>, <Y>), the font (<F>), the colour (<C>),
// the justification (<J>) or add an image (<I>).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059D030 XB1.2.1 0x823044C8 PC1.2 0x0059CF50 PC1.1 0x0058FA70 PC1.0 0x0058FC70 XB1.0 ?.
void CreditsMenu::InitCreditsRoot()
{
    BSFile pfile(XENON_DATA_ROOT "Data\\Credits.txt", NiFile::READ_ONLY, 0x2800, false);
    if (!pfile)
        return;
    iFileSize = pfile.GetSize() + 1;
    pFileData = new char[iFileSize];
    pFileData[iFileSize - 1] = 0;
    if (pfile.NiBinaryStream::Read(pFileData, iFileSize - 1) != iFileSize - 1)
    {
        delete[] pFileData;
        pFileData = 0;
        return;
    }
    NiNode* pRoot = new NiNode(0);
    pScrollRoot = pRoot;
    pRoot->SetName("Credits Scroll Root");
    pScrollRoot->SetTranslate(NiPoint3(0.0f, 0.0f, (float)-Renderer::GetScreenHeight()));
    ((NiNode*)pClickRect->GetModel())->AttachChild(pScrollRoot, true);
    NiAlphaProperty* palpha = new NiAlphaProperty();
    palpha->SetAlphaBlending(true);
    pScrollRoot->AttachProperty(palpha);
    Font* pfont = FontManager::Instance()->GetFont(eFont);
    BSStringT<char> string;
    while (iFileOffset < iFileSize)
    {
        char* pcLine = &pFileData[iFileOffset];
        if (*pcLine == '\r')
            iY = iY - pfont->GetFontHeight();
        while (pFileData[iFileOffset] != '\n' && iFileOffset < iFileSize)
        {
            char c = pFileData[iFileOffset];
            switch (c)
            {
            case '*':
                SkipLine();
                break;
            case '<':
                {
                    ++iFileOffset;
                    switch (pFileData[iFileOffset])
                    {
                    case 'X':
                        if (pFileData[iFileOffset + 2] == '+')
                            iX += atoi(&pFileData[iFileOffset + 3]);
                        else if (pFileData[iFileOffset + 2] == '-')
                            iX -= atoi(&pFileData[iFileOffset + 3]);
                        else
                            iX = atoi(&pFileData[iFileOffset + 2]);
                        break;
                    case 'Y':
                        if (pFileData[iFileOffset + 2] == '+')
                            iY -= atoi(&pFileData[iFileOffset + 3]);
                        else if (pFileData[iFileOffset + 2] == '-')
                            iY += atoi(&pFileData[iFileOffset + 3]);
                        else
                            iY = atoi(&pFileData[iFileOffset + 2]);
                        break;
                    case 'I':
                    {
                        SInt32 iwidth = atoi(&pFileData[iFileOffset + 2]);
                        SInt32 iimageHeight = atoi(&pFileData[iFileOffset + 7]);
                        SInt32 iimageWidth = atoi(&pFileData[iFileOffset + 12]);
                        iFileOffset += 0x10;
                        float fimageAlpha = iimageWidth / 255.0f;
                        GetString(&string);
                        NiNode* pimage = CreateImage(&string, iwidth, iimageHeight, fimageAlpha);
                        ((NiNode*)pScrollRoot)->AttachChild(pimage, true);
                        iY -= iimageHeight;
                        break;
                    }
                    case 'J':
                        if (pFileData[iFileOffset + 2] == 'C')
                            iJustification = 2;
                        else
                            iJustification = pFileData[iFileOffset + 2] == 'R' ? 4 : 1;
                        break;
                    case 'F':
                        eFont = (FONTS)(pFileData[iFileOffset + 2] - '1');
                        pfont = FontManager::Instance()->GetFont(eFont);
                        break;
                    case 'C':
                        Color.r = atoi(&pFileData[iFileOffset + 2]) / 255.0f;
                        Color.g = atoi(&pFileData[iFileOffset + 6]) / 255.0f;
                        Color.b = atoi(&pFileData[iFileOffset + 10]) / 255.0f;
                        Color.a = atoi(&pFileData[iFileOffset + 14]) / 255.0f;
                        break;
                    }
                    SkipKey();
                }
                break;
            default:
                if (c < ' ')
                    ++iFileOffset;
                else
                {
                    GetString(&string);
                    SInt32 iwidth = 0x500;
                    NiAVObject* pobj = pfont->MakeString(0.0f, 0.0f, 0.0f, string, iwidth, iJustification,
                        Color, true);
                    pobj->SetTranslate(NiPoint3((float)iX, 0.0f, (float)iY));
                    pobj->SetName(string.m_data);
                    ((NiNode*)pScrollRoot)->AttachChild(pobj, true);
                    iY = iY - pfont->GetFontHeight();
                }
                break;
            }
        }
        SkipLine();
        ++iFileOffset;
    }
    delete[] pFileData;
    pFileData = 0;
    pScrollRoot->UpdateProperties();
    pScrollRoot->UpdateEffects();
    pScrollRoot->Update(0.0f, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float Font::GetFontHeight() const
{
    return fFontHeight;
}

// Builds a textured credits image quad.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059CC00 XB1.2.1 0x82304D50 PC1.2 0x0059CB20 PC1.1 0x0058F600 PC1.0 0x0058F800 XB1.0 ?.
NiNode* CreditsMenu::CreateImage(BSStringT<char>* apImageFilename, SInt32 aiWidth, SInt32 aiHeight, float afAlpha)
{
    NiPoint3* pvertices = (NiPoint3*)operator new(sizeof(NiPoint3) * 4);
    NiPoint2* ptextures = (NiPoint2*)operator new(sizeof(NiPoint2) * 4);
    UInt16* pvertOrder = (UInt16*)operator new(sizeof(UInt16) * 6);
    pvertices[0] = NiPoint3(0.0f, 0.01f, 0.0f);
    pvertices[1] = NiPoint3(0.0f, 0.01f, (float)-aiHeight);
    pvertices[2] = NiPoint3((float)aiWidth, 0.01f, 0.0f);
    pvertices[3] = NiPoint3((float)aiWidth, 0.01f, (float)-aiHeight);
    ptextures[0] = NiPoint2(0.0f, 0.0f);
    ptextures[1] = NiPoint2(0.0f, 1.0f);
    ptextures[2] = NiPoint2(1.0f, 0.0f);
    ptextures[3] = NiPoint2(1.0f, 1.0f);
    pvertOrder[0] = 0;
    pvertOrder[1] = 1;
    pvertOrder[2] = 2;
    pvertOrder[3] = 2;
    pvertOrder[4] = 1;
    pvertOrder[5] = 3;
    NiNode* pnode = new NiNode(0);
    pnode->SetName(apImageFilename->String());
    {
        SInt32 ix = iX;
        if (iJustification == 2)
            ix = (SInt32)(ix - (float)aiWidth * 0.5f);
        else if (iJustification == 4)
            ix -= aiWidth;
        pnode->SetTranslate(NiPoint3((float)ix, 0.0f, (float)iY));
    }
    NiAlphaProperty* palphaProp = new NiAlphaProperty();
    palphaProp->SetAlphaBlending(true);
    pnode->AttachProperty(palphaProp);
    NiTriShape* ptri = new NiTriShape(4, pvertices, 0, 0, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvertOrder);
    pnode->AttachChild(ptri, true);
    BSStringT<char> textureFilename;
    textureFilename.SPrintF("Textures\\Menus\\Credits\\%s", apImageFilename->String());
    ptri->SetName(textureFilename.m_data);
    NiSourceTexture* ptexture = NiSourceTexture::Create(textureFilename.m_data, NiSourceTexture::ms_kDefaultPrefs, true);
    NiTexturingProperty* ptextureProp = new NiTexturingProperty();
    ptextureProp->SetBaseTexture(ptexture);
    ptextureProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    ptri->AttachProperty(ptextureProp);
    NiMaterialProperty* pmaterial = new NiMaterialProperty();
    pmaterial->SetEmittance(NiColor::WHITE);
    pmaterial->SetAmbientColor(NiColor::WHITE);
    ptri->AttachProperty(pmaterial);
    ptri->GetModelData()->GetBound().ComputeFromData(4, pvertices);
    BSShaderManager::PrepareObject(pnode, 1, 0, 1);
    NiBSLODNode::RecursiveSetMaterialAlpha(pnode, afAlpha);
    return pnode;
}

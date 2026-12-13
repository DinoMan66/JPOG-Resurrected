// AFrontEndNewGameState (SimJP.exe): the front end screen for a new game.
#ifndef AFRONTENDNEWGAMESTATE_H
#define AFRONTENDNEWGAMESTATE_H
#include "TObject.h"

namespace Toshi
{
class TGUIFocusChangeEvent;
}

namespace Toshi
{
class TGUIScreen;
}

class ASimJPTerrainPreview;

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndNewGameState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFrontEndNewGameState)

public:
    bool HasInitialized();

private:
    /* 0x04 */ unsigned char m_unk04[0x60];
    /* 0x64 */ bool m_bUnk64;
    /* 0x65 */ unsigned char m_unk65[0xC7];
    /* 0x12C */ bool m_bInitialized;

protected:
    void ShowTrees(bool);

private:
    /* 0x12D */ unsigned char m_unk12D[0x17];
    /* 0x144 */ ASimJPTerrainPreview* m_pTerrainPreview;
    /* 0x148 */ bool m_bSiteB;

protected:
    void GenTextureFromTerrain(bool);

protected:
    void GenerateTrees();

protected:
    void GenerateTerrain();

public:
    virtual void Render();

public:
    static bool __stdcall OnFocusChange(AFrontEndNewGameState*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

public:
    void SetSiteB(bool siteB);
};

#endif

// ATacMapState (SimJP.exe): the full screen park map.
#ifndef ATACMAPSTATE_H
#define ATACMAPSTATE_H
#include "TObject.h"
#include "AModalDialogState.h"
#include "APPMHandler.h"
#include "TCString.h"
#include "TGUIColour.h"
#include "TGUIScreen.h"
#include "TListenerList.h"
#include "TNodeList.h"
#include "TRenderInterface.h"
#include "TVector.h"

class AGameDialog;
class PGUIButton;
namespace Toshi { class TGUIActionEvent; class TGUIFont; class TGUITextureSection; class TTextureResource; }

using Toshi::TClass;
using Toshi::TObject;

class ATacMapState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(ATacMapState)

public:
    ATacMapState();
    virtual ~ATacMapState();

public:
    void SetYouAreHereFadeTime(float time);
    static void __stdcall CreateTextures();
    static bool __stdcall BeginSceneCallback(ATacMapState* state, Toshi::TRenderInterface* renderer,
                                             Toshi::TRenderInterface::BeginSceneEvent* event);

private:
    void AddCurrentPositionInMap(unsigned short* pixels);
    void AddEvents(unsigned short* pixels);
    void InitMaterial();

private:
    // A damaged building on the map, in pixels
    class ADamagedArea : public Toshi::TNodeList<ADamagedArea>::TNode
    {
    public:
        ~ADamagedArea() {}

        /* 0x0C */ int m_iMinX;
        /* 0x10 */ int m_iMinY;
        /* 0x14 */ int m_iMaxX;
        /* 0x18 */ int m_iMaxY;
    };

    /* 0x4C */ bool m_unk4C;
    /* 0x4D */ bool m_unk4D;
    /* 0x4E */ bool m_unk4E;
    /* 0x4F */ bool m_unk4F;
    /* 0x50 */ bool m_unk50;
    /* 0x51 */ bool m_unk51;
    /* 0x52 */ bool m_unk52;
    /* 0x53 */ bool m_unk53;
    /* 0x54 */ bool m_bShowMusterTriggers;                   // name: caller (InitStaticTexture)
    /* 0x55 */ bool m_unk55;
    /* 0x56 */ unsigned char m_unk56[2];
    /* 0x58 */ Toshi::TListener<ATacMapState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintBorderListener;      // name: guess
    /* 0x6C */ Toshi::TListener<ATacMapState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintRecticleListener;
    /* 0x80 */ Toshi::TListener<ATacMapState, PGUIButton, Toshi::TGUIActionEvent> m_oWeatherListener;                      // name: guess
    /* 0x94 */ Toshi::TGUIWidget* m_pWeatherButton;          // name: caller (OnWeatherAction)
    /* 0x98 */ AGameDialog* m_pWeatherDialog;                // name: caller (OnWeatherAction)
    /* 0x9C */ Toshi::TGUIWidget* m_pTacMap;                // name: string ("TacMap", OnInsertion)
    /* 0xA0 */ float m_unkA0;
    /* 0xA4 */ unsigned char m_unkA4[0x8];
    /* 0xAC */ float m_fCameraRotation;                      // names: caller (InitCameraInfo)
    /* 0xB0 */ float m_fCameraDistance;
    /* 0xB4 */ float m_fCameraMaxDistance;
    /* 0xB8 */ float m_fCameraMinDistance;
    /* 0xBC */ unsigned char m_unkBC[0x60];
    /* 0x11C */ Toshi::TVector3 m_vCameraTarget;
    /* 0x128 */ bool m_unk128;
    /* 0x129 */ unsigned char m_unk129;
    /* 0x12A */ unsigned short m_usBuildingColour;           // names: guess (AddStructures: the colour of each kind of block)
    /* 0x12C */ unsigned short m_usUnk12C;
    /* 0x12E */ unsigned short m_usUnk12E;
    /* 0x130 */ unsigned short m_usUnk130;
    /* 0x132 */ unsigned short m_usFenceColour;
    /* 0x134 */ unsigned short m_usRoadColour;
    /* 0x136 */ unsigned short m_usUnk136;
    /* 0x138 */ unsigned short m_usUnk138;
    /* 0x13A */ unsigned short m_usUnk13A;
    /* 0x13C */ unsigned short m_usUnk13C;
    /* 0x13E */ unsigned short m_usDamageColour;             // name: caller (AddDamageFlash)
    /* 0x140 */ unsigned short m_usUnk140;
    /* 0x142 */ unsigned short m_usSafariPointColour;
    /* 0x144 */ unsigned int m_uiPixelShift;                 // names: guess (AddStructures: terrain units per map pixel, as a shift)
    /* 0x148 */ unsigned int m_uiPixelsX;
    /* 0x14C */ unsigned int m_uiPixelsZ;
    /* 0x150 */ int m_iMapWidth;                             // names: caller (CopyStaticTextureIntoDynamic)
    /* 0x154 */ int m_iMapHeight;
    /* 0x158 */ int m_unk158;
    /* 0x15C */ float m_unk15C;
    /* 0x160 */ float m_unk160;                              // float: the constructor stores 0 as an immediate, like the other floats
    /* 0x164 */ float m_unk164;
    /* 0x168 */ bool m_unk168;
    /* 0x16C */ Toshi::TGUIFont* m_pFont;                   // name: caller (the constructor finds "Jungle14")
    /* 0x170 */ Toshi::TWString m_oLabel;
    /* 0x178 */ Toshi::TGUIColour m_oColour;               // opaque white from the constructor
    /* 0x17C */ int m_unk17C;
    /* 0x180 */ int m_unk180;
    /* 0x184 */ float m_fYouAreHereFadeTime;

private:
    void AddWhite(unsigned int, bool);

private:
    void AddBlack(unsigned int);

private:
    void UpdateContextButtons();

private:
    /* 0x188 */ unsigned char m_unk188;
    /* 0x189 */ unsigned char m_unk189[0x3];
    /* 0x18C */ int m_unk18C;
    /* 0x190 */ int m_unk190;
    /* 0x194 */ Toshi::TGUITextureSection* m_unk194;          // "IslandMapCursor"; names: caller (OnInsertion)
    /* 0x198 */ Toshi::TGUITextureSection* m_unk198;          // "WeatherTornado"
    /* 0x19C */ Toshi::TGUITextureSection* m_unk19C;          // "IslandMapCursorDir"
    /* 0x1A0 */ Toshi::TGUITextureSection* m_unk1A0;          // "radar_circle_small"
    /* 0x1A4 */ bool m_bGotoEnabled;

public:
    void SetGotoEnabled(bool);

private:
    /* 0x1A8 */ Toshi::TGUITextureSection* m_pTextureSection;
    /* 0x1AC */ short m_sTexture;                           // name: caller (OnRemoval)
    /* 0x1B0 */ unsigned short* m_pusStaticPixels;           // name: caller (CopyStaticTextureIntoDynamic)
    /* 0x1B4 */ bool m_bDamageFlash;                         // name: caller (AddDamageFlash)
    /* 0x1B8 */ float m_unk1B8;
    /* 0x1BC */ float m_unk1BC;
    /* 0x1C0 */ Toshi::TNodeList<ADamagedArea> m_oDamagedAreas;
    /* 0x1D0 */ Toshi::TTextureResource* m_pDynamicTexture;  // name: caller (LockTexture)
    /* 0x1D4 */ bool m_unk1D4;
    /* 0x1D5 */ unsigned char m_unk1D5[0xB];
    /* 0x1E0 */ Toshi::TVector3 m_vUnk1E0;
    /* 0x1EC */ Toshi::TListener<ATacMapState, Toshi::TRenderInterface, Toshi::TRenderInterface::BeginSceneEvent> m_oBeginSceneListener;

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void AddDynamicUnits(unsigned short *);
    void AddDamageFlash(unsigned short *);

private:
    void AddDynamicObjectsToTexture(unsigned short *);

public:
    static bool __stdcall OnGUIPaintRecticle(ATacMapState *, Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);

private:
    void RefreshCamera();
    void AddTerrain();
    void AddStructures();
    void AddMusterTriggers();
    void FindDamagedStructures();

public:
    static bool __stdcall OnWeatherAction(ATacMapState *, PGUIButton *, Toshi::TGUIActionEvent *);
    void InitStaticTexture();

private:
    void UnLockTexture();
    unsigned short * LockTexture();
    void CopyStaticTextureIntoDynamic(unsigned short *);

private:
    void AddBlue(unsigned int);

private:
    void AddGreen(unsigned int);

private:
    void AddRed(unsigned int);

private:
    void RenderIcon(Toshi::TGUIScreen*, Toshi::TGUITextureSection*, int, int);

public:
    static bool __stdcall OnGUIPaintBorder(ATacMapState*, Toshi::TGUIScreen*, Toshi::TGUIScreenPaintEvent*);

private:
    void SetMusterOrange(unsigned int);
    unsigned int Get32BitColour(const Toshi::TVector3& colour, float alpha);
    unsigned short Get16BitColour(const Toshi::TVector3& colour, float alpha);

    static APPMHandler s_oRock;
    static APPMHandler s_oGrass;

private:
    void InitCameraInfo();
};

#endif

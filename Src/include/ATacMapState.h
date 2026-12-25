// ATacMapState (SimJP.exe): the full screen park map.
#ifndef ATACMAPSTATE_H
#define ATACMAPSTATE_H
#include "TObject.h"
#include "AModalDialogState.h"
#include "TCString.h"
#include "TGUIScreen.h"
#include "TListenerList.h"
#include "TNodeList.h"
#include "TRenderInterface.h"
#include "TVector.h"

class AGameDialog;
class PGUIButton;
namespace Toshi { class TGUIActionEvent; class TGUITextureSection; class TTextureResource; }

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
    /* 0x55 */ unsigned char m_unk55[3];
    /* 0x58 */ Toshi::TListener<ATacMapState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintBorderListener;      // name: guess
    /* 0x6C */ Toshi::TListener<ATacMapState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintRecticleListener;
    /* 0x80 */ Toshi::TListener<ATacMapState, PGUIButton, Toshi::TGUIActionEvent> m_oWeatherListener;                      // name: guess
    /* 0x94 */ Toshi::TGUIWidget* m_pWeatherButton;          // name: caller (OnWeatherAction)
    /* 0x98 */ AGameDialog* m_pWeatherDialog;                // name: caller (OnWeatherAction)
    /* 0x9C */ unsigned char m_unk9C[0x10];
    /* 0xAC */ float m_fCameraRotation;                      // names: caller (InitCameraInfo)
    /* 0xB0 */ float m_fCameraDistance;
    /* 0xB4 */ float m_fCameraMaxDistance;
    /* 0xB8 */ float m_fCameraMinDistance;
    /* 0xBC */ unsigned char m_unkBC[0x60];
    /* 0x11C */ Toshi::TVector3 m_vCameraTarget;
    /* 0x128 */ unsigned char m_unk128[0x16];
    /* 0x13E */ unsigned short m_usDamageColour;             // name: caller (AddDamageFlash)
    /* 0x140 */ unsigned char m_unk140[0x10];
    /* 0x150 */ int m_iMapWidth;                             // names: caller (CopyStaticTextureIntoDynamic)
    /* 0x154 */ int m_iMapHeight;
    /* 0x158 */ unsigned char m_unk158[0x10];
    /* 0x168 */ bool m_unk168;
    /* 0x16C */ int m_unk16C;
    /* 0x170 */ Toshi::TWString m_oLabel;
    /* 0x178 */ int m_unk178;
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
    /* 0x194 */ int m_unk194;
    /* 0x198 */ int m_unk198;
    /* 0x19C */ int m_unk19C;
    /* 0x1A0 */ int m_unk1A0;
    /* 0x1A4 */ bool m_bGotoEnabled;

public:
    void SetGotoEnabled(bool);

private:
    /* 0x1A8 */ Toshi::TGUITextureSection* m_pTextureSection;
    /* 0x1AC */ short m_sTexture;                           // name: caller (OnRemoval)
    /* 0x1B0 */ unsigned short* m_pusStaticPixels;           // name: caller (CopyStaticTextureIntoDynamic)
    /* 0x1B4 */ bool m_bDamageFlash;                         // name: caller (AddDamageFlash)
    /* 0x1B8 */ int m_unk1B8[2];
    /* 0x1C0 */ Toshi::TNodeList<ADamagedArea> m_oDamagedAreas;
    /* 0x1D0 */ Toshi::TTextureResource* m_pDynamicTexture;  // name: caller (LockTexture)
    /* 0x1D4 */ int m_unk1D4[6];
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

private:
    void InitCameraInfo();
};

#endif

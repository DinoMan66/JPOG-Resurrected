// AGUISystem (SimJP.exe): the game's user interface - menus, dialogs, HUD and hints.
#ifndef AGUISYSTEM_H
#define AGUISYSTEM_H
#include "TLString.h"
#include "TPString.h"
#include "TObject.h"
#include "TManagedPtr.h"

using Toshi::TClass;
using Toshi::TObject;

class ADialogFieldManager;
class AGUIMenuItem;
class AGUISystem;
class PGUIMenuTreeItemStyle;
class PGUITRDisplayContext;
class PGUITRFontFactory;
class PGUITRTextureFactory;

namespace Toshi
{
class TGUIFocusChangeEvent;
class TGUIScreen;
class TGUIWidget;
class TLString;

class TScene;
class TSpriteShader;

class TGUIInterface
{
public:
    /* 0x00 */ void* m_unk00;
    /* 0x04 */ int m_iRefCount;
    void Delete();
};
}

class AGUIInputContext
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void UpdateButtonLabels();

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();
};

class AGUIMenu
{
public:
    AGUIMenuItem* FindItemByCommand(const Toshi::TPCString& command, bool recursive);
    void f675610();

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

private:
    /* 0x00 */ unsigned char m_unk00[0x10];
    /* 0x10 */ class AGUIMenuItem* m_pRootItem;
};

class AGUIGameHUD
{
public:
    enum HUDComponents { };
    enum ContextButton { };

public:
    void OnDeactivate();
    void AddToHUD(HUDComponents components);
    void RemoveFromHUD(HUDComponents components);
    void ToggleHUD(HUDComponents components);
    void SetHUD(HUDComponents components);

private:
    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ Toshi::TLString m_oHintMessage;
    /* 0x08 */ HUDComponents m_eComponents;

public:
    AGUIGameHUD::HUDComponents GetHUD();

public:
    Toshi::TLString GetHintMessage();
};

class ARootTask
{
public:
    class AAnimationSystem* GetAnimationSystem();
    AGUISystem* GetGUISystem();
    class ACameraManager* GetCameraManager() const;
};

#include "AApplication.h"


class AGUISystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUISystem)

public:
    enum Menu { };
    enum DialogLocation { };

    static int DIALOG_MARGIN_BOTTOM;
    static int DIALOG_MARGIN_LEFT;
    static int DIALOG_MARGIN_RIGHT;
    static int DIALOG_MARGIN_TOP;

private:
    void f67e3b0(const Toshi::TLString& message);

public:
    Toshi::TManagedPtr<Toshi::TGUIInterface> GetTGUIInterface() const;
    PGUITRFontFactory* GetFontFactory() const;
    PGUITRTextureFactory* GetTextureFactory() const;
    AGUIInputContext* GetInputContext() const;
    PGUITRDisplayContext* GetDisplayContext() const;
    Toshi::TGUIWidget* GetContextMenu();
    PGUIMenuTreeItemStyle* GetListMenuStyle();
    PGUIMenuTreeItemStyle* GetDiscMenuStyleNoIcon();
    PGUIMenuTreeItemStyle* GetDiscMenuStyle();
    Toshi::TGUIScreen* GetScreen() const;
    void SetDialogMarginBottom(int margin);
    void SetDialogMarginTop(int margin);
    void SetDialogMarginRight(int margin);
    void SetDialogMarginLeft(int margin);
    Toshi::TScene* GetScene(int index);
    Toshi::TSpriteShader* GetShader();
    ADialogFieldManager* GetDialogFieldManager() const;
    virtual void OnDeactivate();
    bool IsHUDVisible() const;
    void RefreshHints();
    static AGUISystem* __stdcall GetGUISystem();
    AGUIMenuItem* FindMenu(Menu menu);
    AGUIMenuItem* GetMenu(Menu menu);
    AGUIMenu* GetMenu();
    void LockHintMessage(const Toshi::TLString& message);
    void UpdateContextButtonLabels();
    Toshi::TGUIWidget* GetHUDDialog(AGUIGameHUD::HUDComponents component);
    Toshi::TManagedPtr<Toshi::TGUIInterface> GetGUIInterface() const;
protected:
    static bool __stdcall OnFocusChange(AGUISystem* system, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TManagedPtr<Toshi::TGUIInterface> m_pInterface;
    /* 0x28 */ Toshi::TGUIScreen* m_pScreen;
    /* 0x2C */ Toshi::TGUIWidget* m_pHUDDialog;
    /* 0x30 */ Toshi::TGUIWidget* m_pContextMenu;
    /* 0x34 */ unsigned char m_unk34[0x20];
    /* 0x54 */ Toshi::TGUIWidget* m_pRadarDialog;
    /* 0x58 */ unsigned char m_unk58[0xC];
    /* 0x64 */ AGUIMenu* m_pMenu;
    /* 0x68 */ PGUIMenuTreeItemStyle* m_pDiscMenuStyle;
    /* 0x6C */ PGUIMenuTreeItemStyle* m_pDiscMenuStyleNoIcon;
    /* 0x70 */ PGUIMenuTreeItemStyle* m_pListMenuStyle;
    /* 0x74 */ unsigned char m_unk74[0x30];
    /* 0xA4 */ PGUITRDisplayContext* m_pDisplayContext;
    /* 0xA8 */ PGUITRTextureFactory* m_pTextureFactory;
    /* 0xAC */ PGUITRFontFactory* m_pFontFactory;
    /* 0xB0 */ unsigned char m_unkB0[0x8];
    /* 0xB8 */ AGUIInputContext* m_pInputContext;
    /* 0xBC */ bool m_bHUDVisible;
    /* 0xBD */ unsigned char m_unkBD[3];
    /* 0xC0 */ int m_iHUDState;
    /* 0xC4 */ unsigned char m_unkC4[0x80];
    /* 0x144 */ Toshi::TSpriteShader* m_pShader;
    /* 0x148 */ ADialogFieldManager* m_pDialogFieldManager;
    /* 0x14C */ Toshi::TPCString m_aMenuCommands[0x11];
    /* 0x190 */ Toshi::TScene* m_apScenes[2];
    /* 0x198 */ bool m_bHintLocked;
};

#endif

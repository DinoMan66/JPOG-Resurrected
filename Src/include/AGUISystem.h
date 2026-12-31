// AGUISystem (SimJP.exe): the game's user interface - menus, dialogs, HUD and hints.
#ifndef AGUISYSTEM_H
#define AGUISYSTEM_H
#include "AFeatureInfo.h"
#include "TPointerMap.h"
#include "TGUIInputContext.h"
#include "AGUICommands.h"
#include "TLString.h"
#include "TPString.h"
#include "TObject.h"
#include "TTask.h"
#include "TManagedPtr.h"
#include "TGUIInterface.h"
#include "PGUIMenuTree.h"
#include "AGUIMenuItem.h"

using Toshi::TClass;
using Toshi::TObject;

class AHudElement;
class AInputMap;
class AGameDialog;
class ADialogFieldManager;
class AGUIMatLibPicture;
class PGUIDialog;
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
class TGUIRectangle;
class TGUIWidget;
class TLString;

class TScene;
class TSpriteShader;
}

class AUnitFactoryUnitType;

class PGUIMenuTreeItem;

class AGUIInputContext : public Toshi::TGUIInputContext
{
    TOSHI_DECLARE_CLASS(AGUIInputContext)

public:
    // A context command that is shown on a button and in the context menu
    struct ContextButton : public ContextCommandInfo // name: function SetContextButton
    {
        ContextButton(int command, Toshi::TGUIWidget* widget, int parameter, PGUIMenuTreeItem* menuItem)
            : ContextCommandInfo(command), m_pWidget(widget), m_iParameter(parameter), m_pMenuItem(menuItem)
        {
        }

        /* 0x14 */ Toshi::TGUIWidget* m_pWidget;
        /* 0x18 */ int m_iParameter;            // the widget parameter that holds the text
        /* 0x1C */ PGUIMenuTreeItem* m_pMenuItem;
        /* 0x20 */ int m_iCurrentCommand;       // name: caller (SetContextCommand)
    };

    AGUIInputContext();
    virtual ~AGUIInputContext();

    void SetContextButton(int item, int command, Toshi::TGUIWidget* widget, int parameter);
    void Create();
    void RemoveContextButton(Toshi::TGUIWidget* widget);
    bool PopupContextMenu(Toshi::TGUIWidget* widget);
    virtual void UpdateStatusDisplay();
    virtual void FireWidgetAction(Toshi::TGUIWidget* widget, Toshi::TGUIWidgetAction* action);
    static Toshi::TGUIWidgetAction* __stdcall AddWidgetAction(Toshi::TGUIWidget* widget, int action, AGUICommands::eSimJPCommandEnum command);

protected:
    virtual void SetContextCommand(ContextCommandInfo& info, int command, const Toshi::TLString& text);

private:
    static bool __stdcall OnActionEvent(AGUIInputContext* context, PGUIMenuTree* menu, Toshi::TGUIActionEvent* event);

    /* 0x28 */ AGUIMenu* m_pMenu;               // the context menu
    /* 0x2C */ bool m_bMenuOpen;                // name: caller (PopupContextMenu)
    /* 0x30 */ Toshi::TGUIWidget* m_pMenuWidget; // the widget that the context menu was opened for
    /* 0x34 */ Toshi::TListener<AGUIInputContext, PGUIMenuTree, Toshi::TGUIActionEvent> m_oActionListener;
};

class AGUIMenu : public PGUIMenuTree
{
    TOSHI_DECLARE_CLASS(AGUIMenu)

public:
    AGUIMenu();
    virtual ~AGUIMenu();
    AGUIMenuItem* GetRootItem() const { return static_cast<AGUIMenuItem*>(m_pRootItem); }
    AGUIMenuItem* FindItemByCommand(const Toshi::TPCString& command, bool recursive);
    bool Load(const char* file, PGUIMenuTreeItemStyle* style, PGUIMenuTreeItemStyle* noIconStyle);
    void ResolveUnits();
    AGUIMenuItem* GetSelectedMenuItem() const                   // name: guess (AGUISystem::DeactivateMenu reads the member)
    {
        return static_cast<AGUIMenuItem*>(m_pSelectedItem);
    }

protected:
    void ResolveUnits(AGUIMenuItem* item);

public:
    void RefreshHints();

protected:
    void RefreshHints(AGUIMenuItem* item, AGUIMenuItem::HintTypes type);
    bool LoadMenu(PProperties* properties, const Toshi::TPCString& name, PGUIMenuTreeItem* parent, PGUIMenuTreeItemStyle* style,
                  PGUIMenuTreeItemStyle* noIconStyle);
};

class AGUIGameHUD
{
    friend class ARootStateController;
public:
    enum HUDComponents { };
    enum ContextButton { };

public:
    void OnActivate();
    void OnDeactivate();
    void AddToHUD(HUDComponents components);
    void RemoveFromHUD(HUDComponents components);
    void ToggleHUD(HUDComponents components);
    void SetHUD(HUDComponents components);
    void SetHintMessage(Toshi::TLString message, float time);

    AGUIGameHUD();
    ~AGUIGameHUD();
    AGUIGameHUD& operator=(const AGUIGameHUD& other);
    void SetStatusMessage(Toshi::TLString message);

    // name: guess (AMiniGameState::ProcessInput sends the first and second command after those of the buttons)
    AGUICommands::eSimJPCommandEnum GetContextCommand(int button) const
    {
        return m_aeContextCommands[button];
    }
    const Toshi::TLString& GetContextText(int button) const
    {
        return m_aoContextTexts[button];
    }
    HUDComponents GetHUD() const        // name: guess (AGameMenuState::OnInsertion adds a component to it)
    {
        return m_eComponents;
    }

private:
    enum { NUM_CONTEXT_BUTTONS = 4 };

    /* 0x00 */ Toshi::TLString m_oStatusMessage;
    /* 0x04 */ Toshi::TLString m_oHintMessage;
    /* 0x08 */ HUDComponents m_eComponents;
    /* 0x0C */ AGUICommands::eSimJPCommandEnum m_aeContextCommands[NUM_CONTEXT_BUTTONS];
    /* 0x1C */ Toshi::TLString m_aoContextTexts[NUM_CONTEXT_BUTTONS];
    /* 0x2C */ Toshi::TCString m_sBackgroundMatLib;
    /* 0x34 */ float m_fHintEndTime;               // 0 when the hint stays; name: caller (OnActivate)

    friend class AGUISystem;

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AGUIGameHUD::HUDComponents GetHUD()
    {
        return m_eComponents;
    }

public:
    __declspec(dllexport) Toshi::TLString GetHintMessage()
    {
        return m_oHintMessage;
    }

public:
    void SetContextCommands(AGUICommands::eSimJPCommandEnum, AGUICommands::eSimJPCommandEnum, AGUICommands::eSimJPCommandEnum, AGUICommands::eSimJPCommandEnum);

public:
    void SetContextCommand(ContextButton, Toshi::TLString);
    void SetContextCommand(ContextButton, AGUICommands::eSimJPCommandEnum);
    void SetContextCommand(ContextButton, AGUICommands::eSimJPCommandEnum, Toshi::TLString);

public:
    void ClearBackgroundPicture();
    void SetBackgroundMatLib(char const *);

public:
};

#include "ARootTask.h"

#include "AApplication.h"


class AGUITempAudioContext;
class AGUITempSoundFactory;
namespace Toshi { class TGUIScreenPaintEvent; }

// The 8-byte elements of AGUISystem's two arrays at 0x168 and 0x178; what they hold is not known yet
struct AGUISystemPair
{
    /* 0x00 */ int m_unk00;
    /* 0x04 */ int m_unk04;
};

class AGUISystem : public Toshi::TTask
{
    friend class AMenuState;
    TOSHI_DECLARE_CLASS(AGUISystem)

public:
    bool NotifyInputEvent(Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    void AddHudElement(AHudElement* element);
    void RemoveHudElement(AHudElement* element);
    AHudElement* FindHudElement(const Toshi::TClass* elementClass);
    AGUISystem();
    virtual ~AGUISystem();

public:
    enum Menu { };
    enum DialogLocation { };

    // names: caller (PositionHudElement does the arithmetic for each)
    enum AbsolutePosition
    {
        ABSOLUTE_TOP_LEFT,
        ABSOLUTE_TOP_RIGHT,
        ABSOLUTE_BOTTOM_LEFT,
        ABSOLUTE_BOTTOM_RIGHT
    };
    enum RelativePosition
    {
        RELATIVE_LEFT,
        RELATIVE_RIGHT,
        RELATIVE_ABOVE,
        RELATIVE_BELOW
    };
    enum BetweenPosition
    {
        BETWEEN_HORIZONTAL,
        BETWEEN_VERTICAL
    };

    static int SCREEN_MARGIN_BOTTOM;
    static int SCREEN_MARGIN_LEFT;
    static int SCREEN_MARGIN_RIGHT;
    static int SCREEN_MARGIN_TOP;

    static int DIALOG_MARGIN_BOTTOM;
    static int DIALOG_MARGIN_LEFT;
    static int DIALOG_MARGIN_RIGHT;
    static int DIALOG_MARGIN_TOP;

private:
    void UpdateHintMessageText(const Toshi::TLString& message);

public:
    Toshi::TManagedPtr<Toshi::TGUIInterface> GetTGUIInterface() const;
    PGUITRFontFactory* GetFontFactory() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) PGUITRTextureFactory* GetTextureFactory() const
    {
        return m_pTextureFactory;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AGUIInputContext* GetInputContext() const
    {
        return m_pInputContext;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) PGUITRDisplayContext* GetDisplayContext() const
    {
        return m_pDisplayContext;
    }
    Toshi::TGUIWidget* GetContextMenu();
    PGUIMenuTreeItemStyle* GetListMenuStyle();
    PGUIMenuTreeItemStyle* GetDiscMenuStyleNoIcon();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) PGUIMenuTreeItemStyle* GetDiscMenuStyle()
    {
        return m_pDiscMenuStyle;
    }
    __declspec(dllexport) Toshi::TGUIScreen* GetScreen() const
    {
        return m_pScreen;
    }
    void SetDialogMarginBottom(int margin);
    void SetDialogMarginTop(int margin);
    void SetDialogMarginRight(int margin);
    void SetDialogMarginLeft(int margin);
    Toshi::TScene* GetScene(int index);
    // In-class inline: the original never calls it out of line (ACRIMoviePlayer::InitializeVideoResource).
    __declspec(dllexport) Toshi::TSpriteShader* GetShader()
    {
        return m_pShader;
    }
    // In-class inline: ADialogField::Deserialise reads the member directly.
    __declspec(dllexport) ADialogFieldManager* GetDialogFieldManager() const
    {
        return m_pDialogFieldManager;
    }
    virtual void OnDeactivate();
    bool IsHUDVisible() const;
    void RefreshHints();
    static AGUISystem* __stdcall GetGUISystem();
    AGameDialog* GetCachedGameDialog(const Toshi::TClass* dialogClass);
    AGameDialog* GetCachedUnitDialog(AUnitFactoryUnitType* unitType);
    AGameDialog* GetCachedBuildingDialog(AUnitFactoryUnitType* unitType);
    bool DeactivateDialog(AGameDialog* dialog);
    void SetHUDVisible(bool visible);
    void UpdateHUDComponents();
    void FlushDialogCaches();
    AGUIMenuItem* FindMenu(Menu menu);
    AGUIMenuItem* GetMenu(Menu menu);
    AGUIMenu* GetMenu();
    void SetFeatureNAMessage(const Toshi::TWString& message);
    void LockHintMessage(const Toshi::TLString& message);
    void LockHintMessage();
    void UnlockHintMessage();
    void RemoveDialog(Toshi::TGUIWidget* dialog);
    void UpdateContextButtonLabels();
    Toshi::TGUIWidget* GetHUDDialog(AGUIGameHUD::HUDComponents component);
    Toshi::TManagedPtr<Toshi::TGUIInterface> GetGUIInterface() const;
protected:
public:
    static bool __stdcall OnFeatureChange(AGUISystem* system, AFeatureInfo* features, AFeatureInfo::FeatureChangeEvent* event);

protected:
    static bool __stdcall OnFocusChange(AGUISystem* system, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);
    static bool __stdcall OnScreenPaint(AGUISystem* system, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);

    /* 0x24 */ Toshi::TManagedPtr<Toshi::TGUIInterface> m_pInterface;
    /* 0x28 */ Toshi::TGUIScreen* m_pScreen;
    /* 0x2C */ Toshi::TGUIWidget* m_pHUDDialog;
    /* 0x30 */ Toshi::TGUIWidget* m_pContextMenu;
    /* 0x34 */ Toshi::TGUIWidget* m_apContextButtons[4];       // names: string ("CONTEXT1" to "CONTEXT4", SetupGUIMenus)
    /* 0x44 */ Toshi::TGUIWidget* m_apContextIcons[4];         // "CONTEXTICON1" to "CONTEXTICON4"
    /* 0x54 */ Toshi::TGUIWidget* m_pRadarDialog;
    /* 0x58 */ Toshi::TGUIWidget* m_pFeatureMessage;         // name: caller (SetFeatureNAMessage)
    /* 0x5C */ Toshi::TGUIWidget* m_pStatusPanel;             // names: caller (UpdateHintMessage shows the status message in them)
    /* 0x60 */ Toshi::TGUIWidget* m_pStatusLabel;
    /* 0x64 */ AGUIMenu* m_pMenu;
    /* 0x68 */ PGUIMenuTreeItemStyle* m_pDiscMenuStyle;
    /* 0x6C */ PGUIMenuTreeItemStyle* m_pDiscMenuStyleNoIcon;
    /* 0x70 */ PGUIMenuTreeItemStyle* m_pListMenuStyle;
    /* 0x74 */ Toshi::TLString m_aoUnk74[12];                  // OnCreate reads them from the locale by the IDs at 0x8420e0
    /* 0xA4 */ PGUITRDisplayContext* m_pDisplayContext;
    /* 0xA8 */ PGUITRTextureFactory* m_pTextureFactory;
    /* 0xAC */ PGUITRFontFactory* m_pFontFactory;
    /* 0xB0 */ AGUITempAudioContext* m_pAudioContext;          // names: caller (OnCreate creates them)
    /* 0xB4 */ AGUITempSoundFactory* m_pSoundFactory;
    /* 0xB8 */ AGUIInputContext* m_pInputContext;
    /* 0xBC */ bool m_bHUDVisible;
    /* 0xBD */ unsigned char m_unkBD[3];
    /* 0xC0 */ int m_iHUDState;
    /* 0xC4 */ float m_fHUDStateTime;                          // names: guess (SetHUDVisible sets both to the current time)
    /* 0xC8 */ float m_fHUDUpdateTime;
    /* 0xCC */ Toshi::TNodeList<AHudElement> m_oHudElements;
    /* 0xDC */ Toshi::TNodeList<AGameDialog> m_oGameDialogs;
    /* 0xEC */ Toshi::TListener<AGUISystem, Toshi::TGUIInterface, Toshi::TGUIInterface::RuntimeError> m_oErrorListener;    // name: caller (the constructor connects OnErrorEvent)
    /* 0x100 */ TPointerMap<const Toshi::TClass*, AGameDialog*> m_oGameDialogCache;      // names: caller (GetCachedGameDialog)
    /* 0x10C */ TPointerMap<AUnitFactoryUnitType*, AGameDialog*> m_oUnitDialogCache;
    /* 0x118 */ Toshi::TListener<AGUISystem, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;    // names: caller (OnCreate connects 0x67de10 and OnFocusChange)
    /* 0x12C */ Toshi::TListener<AGUISystem, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;
    /* 0x140 */ Toshi::TResource* m_unk140;
    /* 0x144 */ Toshi::TSpriteShader* m_pShader;
    /* 0x148 */ ADialogFieldManager* m_pDialogFieldManager;
    /* 0x14C */ Toshi::TPCString m_aMenuCommands[2];
    /* 0x154 */ Toshi::TListener<AGUISystem, AFeatureInfo, AFeatureInfo::FeatureChangeEvent> m_oFeatureListener;
    /* 0x168 */ Toshi::TArray<AGUISystemPair> m_aUnk168;       // the constructor gives both room for 10
    /* 0x178 */ Toshi::TArray<AGUISystemPair> m_aUnk178;
    /* 0x188 */ int m_unk188;
    /* 0x18C */ int m_unk18C;
    /* 0x190 */ Toshi::TScene* m_apScenes[2];
    /* 0x198 */ bool m_bHintLocked;

private:
    /* 0x19C */ AGUIMatLibPicture* m_pMatLibPicture;        // name: caller (OnCreate)
public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    virtual void OnActivate();

public:
    PGUIDialog * GetSkuDialog(char const *);

public:
    bool ActivateMenu(AGUIMenuItem *, int, int);

public:
    void PopDialog();

public:
    void PositionHudElement(AHudElement *, BetweenPosition, int, Toshi::TGUIRectangle const &, Toshi::TGUIRectangle const &);
    void PositionHudElement(AHudElement *, RelativePosition, int, Toshi::TGUIRectangle const &);
    void PositionHudElement(AHudElement *, AbsolutePosition);

public:
    void PushDialog(DialogLocation);
    void AddDialog(Toshi::TGUIWidget *);
    AGUIMenuItem * DeactivateMenu();

public:
    void UpdateHintMessage();

public:
    bool ActivateDialog(AGameDialog *, DialogLocation);

public:
    static bool __stdcall OnErrorEvent(AGUISystem* guiSystem, Toshi::TGUIInterface* guiInterface, Toshi::TGUIInterface::RuntimeError* error);

public:
    void LoadMain();

public:
    void SetupGUIMenus();
};

#endif

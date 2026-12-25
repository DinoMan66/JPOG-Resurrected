// AGameDialog (SimJP.exe): base class of the in-game dialogs.
#ifndef AGAMEDIALOG_H
#define AGAMEDIALOG_H
#include "TObject.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TSystem.h"
#include "ADialogField.h"
#include "AGUISystem.h"

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIButton;

#include "TInputInterface.h"
class AInputMap;
class ADialogField;
class PPropertyValue;
class AAccessorCollection;
#include "AGUICommands.h"
class PGUIDialog;

using Toshi::TClass;
using Toshi::TObject;

class AGameDialog : public Toshi::TObject, public Toshi::TNodeList<AGameDialog>::TNode
{
    friend class AModalDialogState;
    friend class AMission;

    TOSHI_DECLARE_CLASS(AGameDialog)

public:
    // Thrown by a dialog; type 1 when it closes (AMission::OnCloseGameDialog)
    struct DialogEvent
    {
        int m_iType;
    };

    // Virtual slots 3 to 16 in the original order.
public:
    void ForceUpdateFields();
    int GetVoice();
    // In-class inlines: the original never calls them out of line.
    __declspec(dllexport) AGUIGameHUD::HUDComponents GetHUDComponents() const
    {
        return m_eHUDComponents;
    }
    __declspec(dllexport) Toshi::TPCString GetBackgroundPicture() const
    {
        return m_oBackgroundPicture;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AGUISystem::DialogLocation GetLocation() const
    {
        return m_eLocation;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) PGUIDialog* GetGUIDialog() const
    {
        return m_pDialog;
    }

protected:
    bool DeserialiseFields(const PProperties* properties);
    // In-class inline: AHeadOfficeMainDialog's constructor has it in place.
    __declspec(dllexport) void SetBackgroundPicture(const char* name)
    {
        m_oBackgroundPicture = Toshi::TSystem::GetCStringPool()->Get(name);
    }
    void SetIntField(Toshi::TGUIWidget* widget, int value, int parameter);
    void SetMoneyField(Toshi::TGUIWidget* widget, int value, int parameter);
    void SetFloatField(Toshi::TGUIWidget* widget, float value, int parameter);
    void SetStringField(Toshi::TGUIWidget* widget, const Toshi::TWString& value, int parameter);
    void SetSliderField(Toshi::TGUIWidget* widget, float value);
    void SetHUDComponents(AGUIGameHUD::HUDComponents components);
    void SetLocation(AGUISystem::DialogLocation location);
    void SetToggleField(Toshi::TGUIWidget* widget, bool toggled);
    void UpdateVoiceChoice();

private:
    int ChooseVoice();

private:
protected:
    /* 0x10 */ Toshi::TEmitter<AGameDialog, DialogEvent> m_oDialogEmitter;
    /* 0x1C */ Toshi::TNodeList<ADialogField> m_oFields;
    /* 0x2C */ PGUIDialog* m_pDialog;
    /* 0x30 */ int m_iVoice;
    /* 0x34 */ Toshi::TGUIWidget* m_apFlipPanels[2];    // names: string ("FlipPanel_%i")
    /* 0x3C */ int m_iNumFlipPanels;
    /* 0x40 */ Toshi::TListener<AGameDialog, PGUIButton, Toshi::TGUIActionEvent> m_oFlipListener;
    /* 0x54 */ AGUISystem::DialogLocation m_eLocation;
    /* 0x58 */ AGUIGameHUD::HUDComponents m_eHUDComponents;
    /* 0x5C */ Toshi::TPCString m_oBackgroundPicture;
    /* 0x60 */ float m_fLastVoiceTime;          // name: caller (OnActivate)

private:
    void SwitchSide();

protected:
    static bool __stdcall OnFlipAction(AGameDialog*, PGUIButton*, Toshi::TGUIActionEvent*);

public:
    AGameDialog();
    AGameDialog(const char* name, AGUISystem::DialogLocation location, AGUIGameHUD::HUDComponents components);
    virtual ~AGameDialog();

    // virtual functions in the original vtable order
public:
    virtual bool Create();
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool OnUpdate(float deltaTime);
    virtual void OnChangeField(ADialogField& field, const PPropertyValue& value);
    virtual void OnDecrementField(ADialogField& field);
    virtual void OnIncrementField(ADialogField& field);
    virtual void OnCommandField(ADialogField& field);
    virtual void OnToggleField(ADialogField& field);
    virtual void CanModifyField(ADialogField& field, bool& visible, bool& enabled);
protected:
    virtual void GenerateAccessorCollection(AAccessorCollection& collection);
    virtual void UpdateFields();
};

#endif

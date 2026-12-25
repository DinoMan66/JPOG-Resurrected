// The dialog classes of SimJP.exe that the dialogs in Units.dll build on. Units.dll imports their functions, so only
// what it uses is declared; the full classes are in AGameDialog.h, AUnitDialog.h and ADialogClasses.h.
#ifndef SIMJPDIALOGBASES_H
#define SIMJPDIALOGBASES_H
#include "TObject.h"
#include "TNodeList.h"
#include "TManagedPtr.h"
#include "TPString.h"
#include "TLString.h"
#include "TInputInterface.h"
#include "PPropertyValue.h"

#ifndef SIMJP_API
#define SIMJP_API __declspec(dllimport)
#endif

class AAccessorCollection;
class AGameDialog;
class AInputMap;
class AUnit;
class AUnitFactoryUnitType;
class PGUIButton;
class PGUIDialog;
class PProperties;

namespace Toshi
{
class TGUIActionEvent;
class TGUIWidget;
}

class AGUICommands
{
public:
    enum eSimJPCommandEnum { };
};

class AGUISystem
{
public:
    enum DialogLocation { };
};

class AUnitProxy : public Toshi::TObject
{
public:
    virtual void Delete();

    int DecRefCount() { return --m_iRefCount; }     // name: guess

    /* 0x04 */ int m_iRefCount;
    /* 0x08 */ unsigned char m_unk08[0xC];
    /* 0x14 */ AUnit* m_pUnit;
};

class SIMJP_API ADialogField : public Toshi::TObject, public Toshi::TNodeList<ADialogField>::TNode
{
public:
    typedef void (__stdcall *ValueConverter)(const PPropertyValue& value, PPropertyValue& shown);

    virtual bool Deserialise(const char* name, const PProperties* properties);
    virtual void Connect(AGameDialog* dialog);
    virtual void Update(AUnit* unit);
    Toshi::TPCString GetGUIName() const
    {
        return m_oGUIName;
    }

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled) = 0;

    /* 0x10 */ Toshi::TPCString m_oGUIName;
    /* 0x14 */ Toshi::TPCString m_oVarName;
    /* 0x18 */ ValueConverter m_pfnConverter;
    /* 0x1C */ AGameDialog* m_pDialog;
};

class SIMJP_API ADialogLabelField : public ADialogField
{
public:
    ADialogLabelField(const char* name);
    ADialogLabelField(const char* name, Toshi::TLString format);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

    /* 0x20 */ Toshi::TGUIWidget* m_pWidget;
    /* 0x24 */ Toshi::TLString* m_pTexts;
    /* 0x28 */ int m_iNumTexts;
    /* 0x2C */ Toshi::TLString m_oFormat;
};

class SIMJP_API ADialogPictureField : public ADialogField
{
public:
    ADialogPictureField(const char* name);
    void AddPicture(const char* name);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

    /* 0x20 */ unsigned char m_unk20[0x2C];
};

class SIMJP_API ADialogSliderField : public ADialogField
{
public:
    ADialogSliderField(const char* name, float minimum, float maximum, float step, ValueConverter converter);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

    /* 0x20 */ unsigned char m_unk20[0x24];
};

class SIMJP_API AGameDialog : public Toshi::TObject, public Toshi::TNodeList<AGameDialog>::TNode
{
public:
    // virtual functions in the original vtable order
    virtual ~AGameDialog();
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

    /* 0x10 */ unsigned char m_unk10[0xC];
    /* 0x1C */ Toshi::TNodeList<ADialogField> m_oFields;
    /* 0x2C */ PGUIDialog* m_pDialog;
    /* 0x30 */ unsigned char m_unk30[0x34];
};

class SIMJP_API AUnitDialog : public AGameDialog
{
public:
    static Toshi::TClass m_sClass;

    AUnitDialog(const char* name, AGUISystem::DialogLocation location);
    virtual ~AUnitDialog();
    virtual bool Create();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool OnUpdate(float deltaTime);
    virtual void AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual void DetachUnit();

protected:
    AUnit* GetAttachedUnit();
    virtual void GenerateAccessorCollection(AAccessorCollection& collection);
    virtual void UpdateFields();

    /* 0x64 */ AUnitFactoryUnitType* m_pUnitType;
    /* 0x68 */ AUnitProxy* m_pAttachedUnit;
};

class SIMJP_API ADinoInfo
{
public:
    const Toshi::TLString& GetScreenName() const;
};

namespace ALocale
{
SIMJP_API Toshi::TLString __stdcall FormatTags(int textId, const PPropertyValue& value);
}

#endif

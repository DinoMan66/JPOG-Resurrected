// AUnitDialog (SimJP.exe): a dialog about one unit.
#ifndef AUNITDIALOG_H
#define AUNITDIALOG_H
#include "TManagedPtr.h"
#include "AGameDialog.h"
#include "AUnit.h"

class AUnitFactoryUnitType;
class AResearchItem;

using Toshi::TClass;
using Toshi::TObject;

class AUnitDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AUnitDialog)

protected:
    AUnitFactoryUnitType* GetUnitType();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AUnit* GetAttachedUnit()
    {
        return m_pAttachedUnit == 0 ? 0 : m_pAttachedUnit->GetUnit();
    }

protected:
    void GenerateUpgradeFields(Toshi::TNodeList<AResearchItem>& items);
    void UpdateIdentifierField(ADialogField* field, AUnit* unit);
    void SetUnitType(AUnitFactoryUnitType* unitType);

protected:
    /* 0x64 */ AUnitFactoryUnitType* m_pUnitType;
    /* 0x68 */ Toshi::TManagedPtr<AUnitProxy> m_pAttachedUnit;


public:
    virtual bool OnActivate();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);

protected:
    virtual void GenerateAccessorCollection(AAccessorCollection& collection);
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    AUnitDialog();
    virtual bool Create();
    AUnitDialog(AUnitFactoryUnitType* unitType, AGUISystem::DialogLocation location);
    AUnitDialog(const char* name, AGUISystem::DialogLocation location);
    virtual ~AUnitDialog();

    // virtual functions in the original vtable order
public:
    virtual void AttachUnit(Toshi::TManagedPtr<AUnitProxy>);
    virtual void DetachUnit();
};

#endif

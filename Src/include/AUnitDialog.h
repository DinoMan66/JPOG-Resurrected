// AUnitDialog (SimJP.exe): a dialog about one unit.
#ifndef AUNITDIALOG_H
#define AUNITDIALOG_H
#include "TManagedPtr.h"
#include "AGameDialog.h"
#include "AUnit.h"

class AUnitFactoryUnitType;

using Toshi::TClass;
using Toshi::TObject;

class AUnitDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AUnitDialog)

protected:
    AUnitFactoryUnitType* GetUnitType();
    AUnit* GetAttachedUnit();

private:
    /* 0x60 */ unsigned char m_unk60[0x4];
    /* 0x64 */ AUnitFactoryUnitType* m_pUnitType;
    /* 0x68 */ Toshi::TManagedPtr<AUnitProxy> m_pAttachedUnit;

public:
    virtual void DetachUnit();

public:
    virtual bool OnActivate();

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    AUnitDialog(AUnitFactoryUnitType* unitType, AGUISystem::DialogLocation location);
    AUnitDialog(const char* name, AGUISystem::DialogLocation location);
    virtual ~AUnitDialog();
};

#endif

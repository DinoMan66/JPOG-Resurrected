// AUnitInfoState (SimJP.exe): the state that shows unit information.
#ifndef AUNITINFOSTATE_H
#define AUNITINFOSTATE_H
#include "TObject.h"
#include "TInputInterface.h"
#include "ASelectState.h"
class AUnitDialog;

using Toshi::TClass;
using Toshi::TObject;

class AUnitInfoState : public ASelectState
{
    friend class AUnit;

    TOSHI_DECLARE_CLASS(AUnitInfoState)

public:
    AUnitInfoState(Toshi::TManagedPtr<AUnitProxy> unit);
    AUnitInfoState(Toshi::TManagedPtr<AUnitProxy> unit, const Toshi::TClass* dialogClass);
    virtual ~AUnitInfoState();
    __declspec(dllexport) AUnitDialog* GetActiveDialog()
    {
        return m_pActiveDialog;
    }

protected:
    virtual bool ProcessMoreInfo(Toshi::TInputInterface::EventType type);

private:
    /* 0x84 */ AUnitDialog* m_pActiveDialog;
    /* 0x88 */ Toshi::TWString m_unk88;      // the class is 0x90 bytes (the size the unit orders allocate)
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

protected:
    virtual void UpdateSelection();
};

#endif

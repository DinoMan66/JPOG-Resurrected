// ADinoLureComponent (SimJP.exe): the part of a lure that draws dinosaurs.
#ifndef ADINOLURECOMPONENT_H
#define ADINOLURECOMPONENT_H
#include "AAccessorTable.h"
#include "AUnitComponent.h"
#include "TObject.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class ASaveData;
class ABuildingParticles;

class ADinoLureComponent : public AUnitComponent
{
public:

    TOSHI_DECLARE_CLASS(ADinoLureComponent)

protected:
    virtual void PostDeserialiseLink();

private:
    void TurnOffLure();

    /* 0x10 */ int m_iEmitState;
    /* 0x14 */ int m_iGasState;
    /* 0x18 */ bool m_bDispensing;
    /* 0x1C */ unsigned int m_uiLastMonthEmitted;
    /* 0x20 */ unsigned int m_uiEmitYear;
    /* 0x24 */ float m_fDayLastEmitted;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ float m_unk2C;
    /* 0x30 */ ABuildingParticles* m_unk30;
    /* 0x34 */ ABuildingParticles* m_unk34;



public:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

private:
    static AAccessorTable sm_oAccessorTable;

public:
    ADinoLureComponent();
    virtual ~ADinoLureComponent();

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    bool CheckMonth(const unsigned int& month, const unsigned int& lureMonth, const unsigned int& monthLimit, unsigned int& monthsElapsed);

protected:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void OnPostCreate();

protected:
    virtual void Imp_UpdateControl(float);

    // virtual functions in the original vtable order
public:
    virtual void GetEmitState(PPropertyValue& value);
    virtual void CanChangeEmitState(bool& visible, bool& enabled);
    virtual void ModifyEmitState(const PPropertyValue& value);
    virtual void GetGasState(PPropertyValue& value);
    virtual void CanChangeGasState(bool& visible, bool& enabled);
    virtual void ModifyGasState(const PPropertyValue& value);
    virtual void CanChangeDispenseState(bool& visible, bool& enabled);
    virtual void ModifyDispenseState(const PPropertyValue&);
    virtual void GetMonthlyCost(PPropertyValue& value);
    virtual void Command_EmitGas();
    virtual void Command_EmitGasNow();
protected:
    virtual void EmitGas();

private:
    void FindParticleSystem();
};

#endif

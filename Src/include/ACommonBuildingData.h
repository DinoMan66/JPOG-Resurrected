// ACommonBuildingData (SimJP.exe): the settings every building type shares.
#ifndef ACOMMONBUILDINGDATA_H
#define ACOMMONBUILDINGDATA_H
#include "AUnitComponent.h"

class ACommonBuildingData : public AUnitStaticData
{
public:
    static Toshi::TClass m_sClass;

    bool IsDelayedThroughput() const;
    __declspec(dllexport) int GetStaffAnimPlayCower() const
    {
        return m_iStaffAnimPlayCower;
    }
    __declspec(dllexport) int GetStaffAnimPlayNormal() const
    {
        return m_iStaffAnimPlayNormal;
    }
    __declspec(dllexport) int GetStaffAnimNum() const
    {
        return m_iStaffAnimNum;
    }
    __declspec(dllexport) int GetCowerCapacity() const
    {
        return m_iCowerCapacity;
    }
    float GetCrowdingEffect() const;
    int GetMaxHealth() const;
    int GetCapacity() const;

private:
    friend class ACommonBuildingComponent;
    friend class ADemolishState;

    /* 0x04 */ int m_iCapacity;
    /* 0x08 */ int m_iMaxHealth;
    /* 0x0C */ float m_fCrowdingEffect;
    /* 0x10 */ int m_iCowerCapacity;
    /* 0x14 */ int m_iStaffAnimNum;
    /* 0x18 */ int m_iStaffAnimPlayNormal;
    /* 0x1C */ int m_iStaffAnimPlayCower;
    /* 0x20 */ bool m_bDelayedThroughput;

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

public:
    ACommonBuildingData();
    virtual ~ACommonBuildingData();

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* p);

public:
    virtual Toshi::TClass& GetClass() const;
public:
    virtual void Initialise(PProperties const *);
};

#endif

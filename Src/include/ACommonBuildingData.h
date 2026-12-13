// ACommonBuildingData (SimJP.exe): the settings every building type shares.
#ifndef ACOMMONBUILDINGDATA_H
#define ACOMMONBUILDINGDATA_H
#include "AUnitComponent.h"

class ACommonBuildingData : public AUnitStaticData
{
public:
    static Toshi::TClass m_sClass;

    bool IsDelayedThroughput() const;
    int GetStaffAnimPlayCower() const;
    int GetStaffAnimPlayNormal() const;
    int GetStaffAnimNum() const;
    int GetCowerCapacity() const;
    float GetCrowdingEffect() const;
    int GetMaxHealth() const;
    int GetCapacity() const;

private:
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
};

#endif

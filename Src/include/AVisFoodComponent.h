// AVisFoodComponent (SimJP.exe): the part of a food shop that serves visitors.
#ifndef AVISFOODCOMPONENT_H
#define AVISFOODCOMPONENT_H
#include "AVisitorInterface.h"
#include "AVisComponent.h"
#include "AUnitComponent.h"
#include "TObject.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class AVisFoodData;

class ASaveData;
class AVisFoodComponent : public AVisComponent
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AVisFoodComponent)

public:
    AVisFoodComponent();

protected:
    static bool sm_bInitialisedBonusNames;
    static Toshi::TLString sm_aBonusNames[4];

public:

public:
    int GetCurrentFoodType() const;

private:
    /* 0x24 */ int m_iCurrentFoodType;
    /* 0x28 */ int m_iBonusState;

public:
    void CanModifyBonusType(bool& visible, bool& enabled);

public:
    void GetBonusChoiceIndex(PPropertyValue& value);
    void GetMainChoiceIndex(PPropertyValue& value);
    void GetBonusTypeScreenName(PPropertyValue& value);

protected:
    virtual const Toshi::TClass* GetStaticDataClass();

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;

public:
    virtual float GetServiceQuality() const;
    float GetCurrentFoodQuality() const;
    int GetCurrentFoodCost() const;
    float GetCurrentFoodDelay() const;
    const Toshi::TLString& GetCurrentFoodName() const;
    const AVisFoodData* GetFoodData() const;

public:
    AVisFoodData* GetFoodData();

public:
    virtual ~AVisFoodComponent();

public:
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;

public:
    void GetFoodTypeScreenName(PPropertyValue&);
    void UpdateFoodType();
    void CanModifyFoodType(bool&, bool&);
    void ModifyFoodType(const PPropertyValue&);
    void ModifyBonusType(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual float GetPathExitDelay(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);

private:
    static const ANamedAnimation sm_oVisitorServeAnim;
};

#endif

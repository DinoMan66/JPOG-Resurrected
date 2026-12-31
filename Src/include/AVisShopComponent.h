// AVisShopComponent (SimJP.exe): the part of a shop that serves visitors.
#ifndef AVISSHOPCOMPONENT_H
#define AVISSHOPCOMPONENT_H
#include "AVisComponent.h"
#include "AUnitComponent.h"
#include "AVisitorInterface.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class AVisFoodData;

class ASaveData;

class AVisShopComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisShopComponent)

public:
    AVisShopComponent();

public:
    virtual AVisitorInterface::VisitorAttractionTypes GetVisitorAttractionType(int index);
    virtual int GetNumAttractionTypes() const;
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;

private:
    static bool sm_bInitialisedBonusNames;
    static Toshi::TLString sm_aBonusNames[4];
    /* 0x24 */ int m_iCurrentSouvenirType;
    /* 0x28 */ int m_iBonusState;
    /* 0x2C */ bool m_bUpgradeUmbrellas;

public:
    void CanModifyBonusType(bool& visible, bool& enabled);

public:
    void GetBonusChoiceIndex(PPropertyValue& value);
    void GetMainChoiceIndex(PPropertyValue& value);
    void GetBonusTypeScreenName(PPropertyValue& value);
    void SetUpgradeUmbrellas(const PPropertyValue& value);

protected:
    virtual const Toshi::TClass* GetStaticDataClass();

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

public:
    virtual AAccessorTable* GetAccessorTable();

private:
    static AAccessorTable sm_oAccessorTable;

public:
    virtual float GetServiceQuality() const;

public:
    virtual ~AVisShopComponent();

public:
protected:
    AVisFoodData* GetFoodData();
public:

public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

public:
    void GetSouvenirTypeScreenName(PPropertyValue&);
    void CanModifySouvenirType(bool&, bool&);
    void ModifySouvenirType(const PPropertyValue&);
    void ModifyBonusType(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual float GetPathExitDelay(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);
};

#endif

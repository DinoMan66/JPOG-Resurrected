// AVisComponent (SimJP.exe): an attraction that visitors use and pay for.
#ifndef AVISCOMPONENT_H
#define AVISCOMPONENT_H
#include "AUnitComponent.h"
#include "AUnitBuilding.h"
#include "AVisitorInterface.h"

class AEnclosureAnalyser;
class AHQualities;

extern unsigned char g_8b6ea0[];
class AAccessorTable;
extern AAccessorTable g_8b6f10;

#include "AVisData.h"

class PPropertyValue;

class ASaveData;
class AVisComponent : public AUnitComponent
{
public:
    virtual bool Serialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AVisComponent)

protected:
    static AAccessorTable* StaticGetAccessorTable();
    AUnitBuilding* GetOwnerBuilding() const;
    virtual const Toshi::TClass* GetStaticDataClass();
public:
    int GetAttractionNameIndex();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const AVisData* GetVisData() const
    {
        return reinterpret_cast<const AVisData*>(GetUnitStaticData());
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AVisData* GetVisData()
    {
        return reinterpret_cast<AVisData*>(GetUnitStaticData());
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetVisitorFee() const
    {
        return m_iVisitorFee;
    }
    virtual AAccessorTable* GetAccessorTable();
    void CanModifyAttractionName(bool& canIncrease, bool& canDecrease);
    ACommonBuildingComponent* GetCommonBuildingComponent();
    virtual int GetCapacity() const;
    virtual int GetPopulation() const;

public:
    // Virtual slots 32 to 41, in the original order.
    virtual bool DoesSatisfyPrimaryDrive() const;
    virtual float GetVisitorNeedManual() const;
private:
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const = 0;
public:
    virtual int GetBaseExpectedFee() const;
    virtual float GetServiceQuality() const;
    virtual const AHQualities* GetDinoHabitatQualities() const;
    virtual bool DoAcceptVisitor(AVisitorInterface& visitor);
    virtual int GetNumAttractionTypes() const;
    virtual AVisitorInterface::VisitorAttractionTypes GetVisitorAttractionType(int index);
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
protected:

    /* 0x10 */ int m_iCapacity;
    /* 0x14 */ int m_iPopulation;
    /* 0x18 */ int m_iVisitorCost;
    /* 0x1C */ int m_iVisitorFee;
    /* 0x20 */ int m_iAttractionName;

public:
    void GetAttractionName(PPropertyValue& value);
    void GetVisitorPopulation(PPropertyValue& value);
    void GetVisitorCapacity(PPropertyValue& value);
    void GetPerUseFee(PPropertyValue& value);
    void GetPerUseCost(PPropertyValue& value);

public:
    void ModifyPerUseFee(const PPropertyValue& value);


public:
    virtual bool Deserialise(ASaveData& data);

public:
    AVisComponent();
    virtual ~AVisComponent();

public:
    void CanModifyPerUseFee(bool&, bool&);
    void ModifyAttractionName(const PPropertyValue&);
    void EnterCamera(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

protected:
    virtual void Imp_UpdateControl(float);

protected:
    void ChargeFee(AVisitorInterface &);

protected:
    void AddVisitorDirtiness();
};

#endif

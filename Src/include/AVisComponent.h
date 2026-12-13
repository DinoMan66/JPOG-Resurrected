// AVisComponent (SimJP.exe): an attraction that visitors use and pay for.
#ifndef AVISCOMPONENT_H
#define AVISCOMPONENT_H
#include "AUnitComponent.h"
#include "AUnitBuilding.h"
#include "AVisitorInterface.h"

class AEnclosureAnalyser;
class AHQualities;

extern unsigned char g_8b6ea0[];
extern unsigned char g_8b6f10[];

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
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
    const AVisData* GetVisData() const;
    AVisData* GetVisData();
    int GetVisitorFee() const;
    virtual AAccessorTable* GetAccessorTable();
    void CanModifyAttractionName(bool& canIncrease, bool& canDecrease);
    ACommonBuildingComponent* GetCommonBuildingComponent();
    virtual int GetCapacity() const;
    virtual int GetPopulation() const;
    virtual AVisitorInterface::VisitorAttractionTypes GetVisitorAttractionType(int index);
    virtual int GetNumAttractionTypes() const;
    virtual bool DoAcceptVisitor(AVisitorInterface& visitor);
    virtual const AHQualities* GetDinoHabitatQualities() const;
    virtual float GetServiceQuality() const;
    virtual int GetBaseExpectedFee() const;
    virtual bool DoesSatisfyPrimaryDrive() const;

private:
    virtual AVisitorInterface::VisitorAttractionTypes vf34();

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
    virtual float GetVisitorNeedManual() const;

public:
    virtual bool Deserialise(ASaveData& data);

public:
    AVisComponent();
    virtual ~AVisComponent();
};

#endif

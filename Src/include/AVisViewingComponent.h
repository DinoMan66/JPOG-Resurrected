// AVisViewingComponent (SimJP.exe): the part of a viewing platform that visitors watch from.
#ifndef AVISVIEWINGCOMPONENT_H
#define AVISVIEWINGCOMPONENT_H
#include "AVisComponent.h"
#include "AVisitorInterface.h"
#include "AEnclosureAnalyser.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

extern float g_8c4b3c;  // passed to VisitorAcceptsBuildingAttraction
extern float g_8c5324;  // the perception range is multiplied by it with the binoculars upgrade

class AVisViewingComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisViewingComponent)

public:
    AVisViewingComponent();
    virtual ~AVisViewingComponent();
    float GetDinoQuality(AQualities::QualityTypes type) const;

public:
    virtual const AHQualities* GetDinoHabitatQualities() const;
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;

private:
    /* 0x24 */ float m_fPerceptionRange;         // name: string "PerceptionRange"
    /* 0x28 */ float m_fDuration;
    /* 0x2C */ AEnclosureAnalyser m_oEnclosureAnalyser;

public:
    void GetLastDinoEvent(PPropertyValue& value);
    void GetDuration(PPropertyValue& value);
    void SetDuration(const PPropertyValue& value);

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;
    static const int sm_aStatusLabels[];

private:
    /* 0xBC */ Toshi::TManagedPtr<AUnitProxy>* m_aoUsers;  // name: caller (AddUserToList), room for 32
    /* 0xC0 */ int m_iNumUsers;                  // name: string "UnitsInAnalyser"

public:
    void CanModifyDuration(bool&, bool&);
    void ModifyDuration(const PPropertyValue&);
    void GetViolentExperience(PPropertyValue&);
    void GetNonviolentExperience(PPropertyValue&);
    void GetEnvironmentExperience(PPropertyValue&);
    void GetExperienceScore(PPropertyValue&);
    void SetUpgradeBinoculars(const PPropertyValue&);
    void GetGUIBuildingStatus(PPropertyValue&);
    void CanModifyBuildingStatus(bool&, bool&);
    void ModifyBuildingStatus(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual int GetPathCodeForName(Toshi::TPCString const &);

public:
    virtual float GetPathExitDelay(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual AUnitComponent::AUserAestheticState GetUserAestheticState(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);

protected:
    virtual void Imp_UpdateControl(float);

public:
    virtual float GetServiceQuality() const;

protected:
    int FindUserInList(AUnit const &) const;

protected:
    void RemoveUserFromList(int);
    void RemoveUserFromList(AUnit &);
    void AddUserToList(AUnit &);
};

#endif

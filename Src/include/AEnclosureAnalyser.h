// AEnclosureAnalyser (SimJP.exe): how a dinosaur judges its enclosure.
#ifndef AENCLOSUREANALYSER_H
#define AENCLOSUREANALYSER_H
#include "TVector.h"
#include "AUnitManager.h"
#include "AActionValues.h"
#include "TLString.h"
#include "AUnit.h"

class AHQualities : public AQualities
{
private:
    /* 0x14 */ float m_unk14[3];
    /* 0x20 */ int m_iSpecialisedQuality;

public:
    int GetSpecialisedQuality() const;
    void SetSpecialisedQuality(int quality);
    void SetVisibleDinosaurs(unsigned int flags);

public:
    AHQualities();
    virtual ~AHQualities();

public:
    void SetHabitatFinalLevel(AQualities::QualityTypes type, float level);
};

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class AEnclosureAnalyser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AEnclosureAnalyser)

public:
    bool Serialise(ASaveData& data);
    const unsigned int GetPerceivedDinosaurs() const;
    const AHQualities& GetCurrentQualities() const;
    float GetPerceptionRadius();
    int GetTotalNumDinosaursDetected();
    bool DetectedAnyDinosaurs();
    void SetPerceptionDirection(const Toshi::TVector3& direction);
    void SetPerceptionRadius(float radius);
    int GetClassIndividualCountSingle(int dinoClass);
    void GetClassIndividualCount(int* const counts);

private:
    virtual bool Create();
    AUnit& GetOwner() const;

private:
    /* 0x04 */ AHQualities m_oQualities;
    /* 0x28 */ AUnitProxy* m_pOwnerProxy;
    /* 0x2C */ float m_fPerceptionRadius;
    /* 0x30 */ unsigned char m_aucClassCounts[4];
    /* 0x34 */ float m_fPerceptionRefreshTime;
    /* 0x38 */ float m_fLocalTerrainScore;
    /* 0x3C */ float m_fMinQualityValue;
    /* 0x40 */ int m_iNameModifier;
    /* 0x44 */ unsigned char m_ucFlags;
    /* 0x45 */ unsigned char m_unk45[3];
    /* 0x48 */ int m_aiDinoEraCounts[2];
    /* 0x50 */ Toshi::TVector3 m_oPerceptionDirection;

public:
    enum Flags
    {
        FLAG_ONLY_DETECT_ACTIVE_DINOS = 2
    };

private:
    void SetFlag(AEnclosureAnalyser::Flags flag, bool enable);
    bool GetFlag(AEnclosureAnalyser::Flags flag) const;

public:
    Toshi::TLString GetLastDinosaurEvent();

private:
    float GetVisibility(const AUnitManager::AUnitActionEvent& event) const;

public:
    void SetOnlyDetectActiveDinos(bool enable);
};

#endif

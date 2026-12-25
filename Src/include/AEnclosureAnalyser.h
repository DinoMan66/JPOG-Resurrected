// AEnclosureAnalyser (SimJP.exe): how a dinosaur judges its enclosure.
#ifndef AENCLOSUREANALYSER_H
#define AENCLOSUREANALYSER_H
#include "TManagedPtr.h"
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
    __declspec(dllexport) int GetSpecialisedQuality() const
    {
        return m_iSpecialisedQuality;
    }
    void SetSpecialisedQuality(int quality);
    __declspec(dllexport) void SetVisibleDinosaurs(unsigned int flags)
    {
        m_uiDinoSeenMask = flags;
    }

public:
    AHQualities();
    // In-class inline: AEnclosureAnalyser's destructor has it pasted in.
    __declspec(dllexport) virtual ~AHQualities()
    {
    }

public:
    void SetHabitatFinalLevel(AQualities::QualityTypes type, float level);

public:
    void Smooth(float, float);
};

class ASaveData;
class AVisitorInterface;

using Toshi::TClass;
using Toshi::TObject;

class AEnclosureAnalyser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AEnclosureAnalyser)

public:
    AEnclosureAnalyser();
    virtual ~AEnclosureAnalyser();

public:
    bool Serialise(ASaveData& data);
    __declspec(dllexport) const unsigned int GetPerceivedDinosaurs() const
    {
        return m_oQualities.GetDinoSeenMask();
    }
    __declspec(dllexport) const AHQualities& GetCurrentQualities() const
    {
        return m_oQualities;
    }
    __declspec(dllexport) float GetPerceptionRadius()
    {
        return m_fPerceptionRadius;
    }
    int GetTotalNumDinosaursDetected();
    bool DetectedAnyDinosaurs();
    void SetPerceptionDirection(const Toshi::TVector3& direction);
    __declspec(dllexport) void SetPerceptionRadius(float radius)
    {
        m_fPerceptionRadius = radius;
    }
    int GetClassIndividualCountSingle(int dinoClass);
    void GetClassIndividualCount(int* const counts);

private:
    virtual bool Create();
    AUnit& GetOwner() const;

public:
    bool Create(AUnit& unit, float perceptionRadius, float refreshTime);
    void SetOwner(AUnit* owner);

private:

private:
    /* 0x04 */ AHQualities m_oQualities;
    /* 0x28 */ Toshi::TManagedPtr<AUnitProxy> m_oOwnerProxy;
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
    __declspec(dllexport) bool GetFlag(AEnclosureAnalyser::Flags flag) const
    {
        return (m_ucFlags & flag) != 0;
    }

public:
    Toshi::TLString GetLastDinosaurEvent();

private:
    float GetVisibility(const AUnitManager::AUnitActionEvent& event) const;

public:
    __declspec(dllexport) void SetOnlyDetectActiveDinos(bool enable)
    {
        SetFlag(FLAG_ONLY_DETECT_ACTIVE_DINOS, enable);
    }

private:
    /* 0x5C */ int m_unk5C;
    /* 0x60 */ float m_unk60;
    /* 0x64 */ Toshi::TLString m_oLastEventText;                 // names: caller (GetLastDinosaurEvent fills the text with the tags)
    /* 0x68 */ Toshi::TLString m_aEventTags[3];
    /* 0x74 */ int m_iNumEventTexts;
    /* 0x78 */ float m_unk78;
    /* 0x7C */ Toshi::TListener<AEnclosureAnalyser, AUnitManager, AUnitManager::AUnitActionEvent> m_oActionListener;

public:
    void FixQualities(bool);
    bool OnUpdate(float);
    void UpdateVisitorExperience(AVisitorInterface &, float) const;

public:
    bool Deserialise(ASaveData &);

public:
    static bool __stdcall OnAUnitActionEvent(AEnclosureAnalyser *, AUnitManager *, AUnitManager::AUnitActionEvent *);

public:
    void GetClassSpeciesCount(int *const);
    int GetTotalWorthDinosaursDetected();
    void FindPerceivedUnits(AProxUnit *&, unsigned int &);

private:
    static int __stdcall GetBestDinoScore(unsigned int);

private:
    float GetEventUnitSize(const AUnitManager::AUnitActionEvent&) const;

private:
    bool IsValidDirection(const Toshi::TVector3&) const;
};

#endif

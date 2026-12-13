// AFlock (SimJP.exe): a herd of dinosaurs that move together.
#ifndef AFLOCK_H
#define AFLOCK_H
#include "AUnit.h"
#include "TNodeList.h"

class AFlockUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFlock : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFlock)

public:
    bool AddUnitInternal(unsigned int uid);
    enum FLOCK_MODES { };

    ~AFlock();
    const AUnit* GetAlphaUnit();
    void ClearFlockTarget();
    void SetFlockTarget(unsigned int uid);
    AUnit* GetFlockTarget();
    bool GetFlockNeed(unsigned char need) const;
    void SetSeparationRange(float range);
    void SetCohesionRange(float range);
    void SetFlockMode(FLOCK_MODES mode);
    void RenderDebugData();
    Toshi::TNodeList<AFlockUnit>& GetFlockUnits();
    int GetNeedCount() const;
    const Toshi::TVector3& GetAlignmentDir();
    __declspec(dllexport) const Toshi::TVector3& GetCentreMass()
    {
        return m_oCentreMass;
    }
    bool IsFlockFull() const;
    int GetFlockSize() const;
    FLOCK_MODES GetFlockMode() const;
    int GetMaxFlockSize() const;
    float GetFlockRadius() const;
    float GetSeparationRange() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ float m_fCohesionRange;
    /* 0x14 */ float m_fSeparationRange;
    /* 0x18 */ float m_fFlockRadius;
    /* 0x1C */ int m_iMaxFlockSize;
    /* 0x20 */ FLOCK_MODES m_eMode;
    /* 0x24 */ Toshi::TVector3 m_oCentreMass;
    /* 0x30 */ Toshi::TVector3 m_oAlignmentDir;
    /* 0x3C */ Toshi::TManagedPtr<AUnitProxy> m_pTargetProxy;
    /* 0x40 */ unsigned char m_ucNeeds;
    /* 0x44 */ int m_iNeedCount;
    /* 0x48 */ Toshi::TNodeList<AFlockUnit> m_oFlockUnits;
public:
    bool Create(AFlock::FLOCK_MODES mode, float cohesionRange, float separationRange, float range, int size);

public:
    float GetCohesionRange() const;
};

#endif

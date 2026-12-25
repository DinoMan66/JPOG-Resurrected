// AFlock (SimJP.exe): a herd of dinosaurs that move together.
#ifndef AFLOCK_H
#define AFLOCK_H
#include "AUnit.h"
#include "TNodeList.h"

// A dinosaur of a flock (no vtable; the first one of the list is the alpha).
class AFlockUnit : public Toshi::TNodeList<AFlockUnit>::TNode
{
public:
    AFlockUnit(unsigned int uid);
    ~AFlockUnit() {}

    // name: guess; returned by value, the original counts the reference around each use
    Toshi::TManagedPtr<AUnitProxy> GetProxy() const
    {
        return m_oProxy;
    }

private:
    /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;
};

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

// A flock is a node of the flock manager's list.
class AFlock : public Toshi::TNodeList<AFlock>::TNode, public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFlock)

public:
    AFlock();

public:
    bool AddUnitInternal(unsigned int uid);
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    enum FLOCK_MODES { };

    ~AFlock();
    const AUnit* GetAlphaUnit();
    void ClearFlockTarget();
    void SetFlockTarget(unsigned int uid);
    void SetFlockNeed(unsigned char need, bool set);
    AUnit* GetFlockTarget();
    bool GetFlockNeed(unsigned char need) const;
    void SetSeparationRange(float range);
    void SetCohesionRange(float range);
    void SetFlockMode(FLOCK_MODES mode);
    void RenderDebugData();
    void CalcFlockGroupParams();
    Toshi::TNodeList<AFlockUnit>& GetFlockUnits();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetNeedCount() const
    {
        return m_iNeedCount;
    }
    const Toshi::TVector3& GetAlignmentDir();
    __declspec(dllexport) const Toshi::TVector3& GetCentreMass()
    {
        return m_oCentreMass;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsFlockFull() const
    {
        return m_oFlockUnits.Count() >= m_iMaxFlockSize;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetFlockSize() const
    {
        return m_oFlockUnits.Count();
    }
    FLOCK_MODES GetFlockMode() const;
    int GetMaxFlockSize() const;
    float GetFlockRadius() const;
    float GetSeparationRange() const;

private:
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

public:
    bool SetAlpha(unsigned int);

protected:
    AFlockUnit * FindUnit(unsigned int);

public:
    void SetMaxFlockSize(int);
    bool RemoveUnitInternal(unsigned int);
    bool AddFlock(AFlock *);

protected:
    bool SetAlphaColoring(AFlockUnit *, bool);
};

#endif

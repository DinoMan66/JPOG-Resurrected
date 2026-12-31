// ADinoPerception (SimJP.exe): what a dinosaur perceives.
#ifndef ADINOPERCEPTION_H
#define ADINOPERCEPTION_H
#include "APerception.h"
#include "TNodeList.h"
#include "TVector.h"

class ADinoPerception : public APerception
{
    TOSHI_DECLARE_CLASS(ADinoPerception)

public:
    struct APUnitAnalysisCacheData : public Toshi::TNodeList<APUnitAnalysisCacheData>::TNode
    {
        // name: guess (the constructor of ADinoPerception clears two of them this way)
        void Reset()
        {
            m_uiUID = 0;
            m_iType = 5;
            m_bActive = false;
            m_fRating = 0.0f;
            m_fTime = 0.0f;
            m_fInvalidate = 0.0f;
        }

        /* 0x0C */ unsigned int m_uiUID;    // name: string "ID"
        /* 0x10 */ float m_fRating;         // name: guess (GetHighestAvailability); saved as "DistSq"
        /* 0x14 */ int m_iType;             // name: string "Type"
        /* 0x18 */ bool m_bActive;          // name: caller (DeactivateUnitCache)
        /* 0x1C */ float m_fMag;            // name: string "Mag"
        /* 0x20 */ float m_fTime;           // name: string "Time"
        /* 0x24 */ float m_fInvalidate;     // name: string "Invalidate"
    };

    // The units a dinosaur has noticed. The class has no exported name; its functions are called by address.
    class UnitCache                         // name: caller (DeactivateUnitCache takes its list)
    {
    public:
        friend class ADinoPerception;

        UnitCache();
        ~UnitCache();

        APUnitAnalysisCacheData* f669c10(int list, const AUnit& unit, UnitFilter filter);
        APUnitAnalysisCacheData* f66a0e0(const AUnit& unit, UnitFilter filter);
        APUnitAnalysisCacheData* f669eb0(int list, const AUnit& unit, UnitFilter filter, const Toshi::TVector3* offset);
        void f66a530(const AUnit& unit, const AUnit& other, float time, float duration, int unk);
        bool f66a6f0(const AUnit& unit, const AUnit& other);
        int f66a750(const AUnit& unit, UnitFilter filter);
        float f66a810(const AUnit& unit);
        void f66aae0(ASaveData& data);
        void f66ad80(ASaveData& data);
        void f66b0f0();
        int f66b100(int list) const;

    private:
        /* 0x000 */ APUnitAnalysisCacheData m_aPool[25];
        /* 0x3E8 */ Toshi::TNodeList<APUnitAnalysisCacheData> m_oUnits;
        /* 0x3F8 */ Toshi::TNodeList<APUnitAnalysisCacheData> m_unk3F8;
        /* 0x408 */ bool m_bRefresh;
        /* 0x40C */ unsigned char m_unk40C[4];
        /* 0x410 */ int m_aCounts[5];
    };

    ADinoPerception();
    virtual ~ADinoPerception();

    virtual void ForceRefresh();
    virtual float GetDanger(AvailabilityType type, const AUnit& unit, AUnit** other);
    virtual float GetTerritoryRating(const AUnit& unit) const;
    virtual float GetHighestAvailability(AvailabilityType type, const AUnit& unit);
    virtual unsigned int GetHighestUnitUID(AvailabilityType type, const AUnit& unit);
    virtual unsigned int GetHighestUnitUID(AvailabilityType type, const AUnit& unit, UnitFilter filter);
    virtual unsigned int GetHighestUnitUID(const AUnit& unit, UnitFilter filter);
    virtual unsigned int GetHighestUnitUID_PosOffset(AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset);
    virtual int GetAvailabilityCount(AvailabilityType type);
    virtual bool GetHighestAvailabilityPos(AvailabilityType type, const AUnit& unit, Toshi::TVector3& position);
    virtual bool GetClosestWaterHeight(const AUnit& unit, Toshi::TVector3& position, float range);
    virtual float GetSpeciesCrowding(const AUnit& unit);
    virtual void AddUnitToPerception(const AUnit& unit, const AUnit& other, bool visible);
    virtual void ExcludeUnitTemporary(const AUnit& unit, const AUnit& other);
    virtual int GetUnitCount(const AUnit& unit, UnitFilter filter);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void PrintDebugData();

protected:
    const APUnitAnalysisCacheData* GetHighestUnit(AvailabilityType type, const AUnit& unit, UnitFilter filter, const Toshi::TVector3* offset);
    const APUnitAnalysisCacheData* GetClosestLure(const AUnit& unit, UnitFilter filter);
    const APUnitAnalysisCacheData* GetClosestWater(const AUnit& unit, UnitFilter filter, float* range);
    bool IsDetectable(const AUnit& unit, const AUnit& other);

private:
public:
    static void __stdcall DeactivateUnitCache(const Toshi::TNodeList<APUnitAnalysisCacheData>& cache);

private:
    static bool __stdcall DefaultCmpFn(const AUnit& unit, const AUnit& other, const AUnit* target, bool& found);

    /* 0x004 */ UnitCache m_oUnitCache;
    /* 0x428 */ APUnitAnalysisCacheData m_oLure;        // name: caller (GetClosestLure)
    /* 0x450 */ APUnitAnalysisCacheData m_oWater;       // name: caller (GetClosestWater)
    /* 0x478 */ Toshi::TVector3 m_oWaterPosition;       // name: caller (GetClosestWaterHeight)
    /* 0x484 */ float m_unk484;
};

#endif

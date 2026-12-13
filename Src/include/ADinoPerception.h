// ADinoPerception (SimJP.exe): what a dinosaur perceives.
#ifndef ADINOPERCEPTION_H
#define ADINOPERCEPTION_H
#include "TObject.h"

#include "APerception.h"
#include "TVector.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADinoPerception : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinoPerception)

public:
    virtual void ExcludeUnitTemporary(const AUnit& unit, const AUnit& other);

private:
    static bool __stdcall DefaultCmpFn(const AUnit& unit, const AUnit& other, const AUnit* target, bool& found);

public:
    virtual float GetTerritoryRating(const AUnit& unit) const;

public:
    virtual void ForceRefresh();

private:
    /* 0x04 */ unsigned char m_unk04[0x408];
    /* 0x40C */ bool m_bRefresh;

public:
    struct APUnitAnalysisCacheData
    {
        /* 0x00 */ unsigned char m_unk00[0xC];
        /* 0x0C */ unsigned int m_uiUID;
    };
    virtual unsigned int GetHighestUnitUID(APerception::AvailabilityType type, const AUnit& unit, bool (__stdcall *filter)(const AUnit&, const AUnit&, const AUnit*, bool&));
    virtual unsigned int GetHighestUnitUID(APerception::AvailabilityType type, const AUnit& unit);
    virtual unsigned int GetHighestUnitUID_PosOffset(APerception::AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset);

protected:
    const APUnitAnalysisCacheData* GetHighestUnit(APerception::AvailabilityType type, const AUnit& unit, bool (__stdcall *filter)(const AUnit&, const AUnit&, const AUnit*, bool&), const Toshi::TVector3* offset);
};

#endif

// AParkEventUnit (SimJP.exe): a park event about one unit.
#ifndef APARKEVENTUNIT_H
#define APARKEVENTUNIT_H
#include "AParkEvent.h"
#include "TManagedPtr.h"
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AParkEventUnit : public AParkEvent
{
    TOSHI_DECLARE_CLASS(AParkEventUnit)

public:
    virtual ~AParkEventUnit();

public:
    __declspec(dllexport) AParkEventUnit()
    {
        m_eActionType = static_cast<ActionType>(1);
    }
    __declspec(dllexport) AParkEventUnit(AParkEventInfo* info, const Toshi::TLString& message, float triggerTime,
                                         const PPropertyValue* params, int count, Toshi::TManagedPtr<AUnitProxy> unit)
        : AParkEvent(info, message, triggerTime, params, count), m_oUnit(unit)
    {
        m_eActionType = static_cast<ActionType>(1);
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const Toshi::TManagedPtr<AUnitProxy>& GetUnit() const
    {
        return m_oUnit;
    }
    virtual bool CanDoAction(AParkEvent::ActionType& type);

private:
    /* 0x30 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void DoAction();
};

#endif

// AParkEventLocation (SimJP.exe): a park event at a place.
#ifndef APARKEVENTLOCATION_H
#define APARKEVENTLOCATION_H
#include "AParkEvent.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AParkEventLocation : public AParkEvent
{
    TOSHI_DECLARE_CLASS(AParkEventLocation)

public:
    virtual ~AParkEventLocation();

public:
    __declspec(dllexport) AParkEventLocation()
    {
        m_eActionType = static_cast<ActionType>(1);
    }
    __declspec(dllexport) AParkEventLocation(AParkEventInfo* info, const Toshi::TLString& message, float triggerTime,
                                             const PPropertyValue* params, int count, Toshi::TVector3 position)
        : AParkEvent(info, message, triggerTime, params, count), m_oPosition(position)
    {
        m_eActionType = static_cast<ActionType>(1);
    }
    virtual bool CanDoAction(AParkEvent::ActionType& type);

private:
    /* 0x30 */ Toshi::TVector3 m_oPosition; // name: type of the last parameter of the other constructor
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void DoAction(void);
};

#endif

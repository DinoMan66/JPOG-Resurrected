// AParkEvent (SimJP.exe): something that happens in the park and waits in the event list for the player.
#ifndef APARKEVENT_H
#define APARKEVENT_H
#include "TNodeList.h"
#include "TObject.h"
#include "TLString.h"

using Toshi::TClass;
using Toshi::TObject;

class AParkEventInfo;
class ASaveData;
class PPropertyValue;

class AParkEvent : public Toshi::TObject, public Toshi::TNodeList<AParkEvent>::TNode
{
public:
    enum ActionType { };

    static Toshi::TClass m_sClass;

    AParkEvent();
    AParkEvent(AParkEventInfo* info, const Toshi::TLString& message, float triggerTime, const PPropertyValue* params, int count);
    virtual ~AParkEvent();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual bool CanDoAction(ActionType& type);
    virtual void DoAction();
    virtual int vf7();
    virtual void vf8();
    virtual bool CanShareFolder(const AParkEvent* event) const;    // name: caller (AParkEventSystem::FindMatchingFolder)

    const PPropertyValue& GetParam(int index) const;               // name: caller (AParkEventSystem::ApplyFilter)

    /* 0x10 */ AParkEventInfo* m_pInfo;
    /* 0x14 */ Toshi::TLString m_oMessage;                         // name: string "Message"
    /* 0x18 */ float m_fTriggerTime;                               // name: string "TriggerTime"
    /* 0x1C */ PPropertyValue* m_pParams;                          // name: string "Param"
    /* 0x20 */ int m_iNumParams;                                   // name: string "ParamCount"
    /* 0x24 */ bool m_bRead;                                       // name: string "Read"

protected:
    /* 0x28 */ ActionType m_eActionType;                           // name: string "ActionType"

private:
    /* 0x2C */ unsigned int m_uiMovieEnum;                         // name: string "MovieEnum"
};

#endif

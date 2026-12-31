// ATrigger (SimJP.exe): a trigger that resets after a delay.
#ifndef ATRIGGER_H
#define ATRIGGER_H

#include "TCString.h"
#include "TNodeList.h"
#include "TObject.h"

class ASaveData;
class __declspec(dllexport) ATriggerEvent
{
};

class __declspec(dllexport) ATrigger : public Toshi::TNodeList<ATrigger>::TNode, public Toshi::TObject
{
    friend class ATriggerManager;

public:
    ATrigger();
    explicit ATrigger(const Toshi::TCString& name);
    virtual ~ATrigger();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    virtual bool IsConditionMet(float deltaTime) = 0;

public:
    bool IsTriggered();
    void ResetTrigger();
    void SetNeverReset(bool neverReset);
    void SetResetDelay(const float& delay);

private:
    /* 0x10 */ int m_iTriggerID;
    /* 0x14 */ unsigned char m_ucFlags;
    /* 0x18 */ float m_fResetDelay;
    /* 0x1C */ float m_fTimeUntilReset;
    /* 0x20 */ bool m_bTriggered;
    /* 0x21 */ bool m_bNeverReset;
    /* 0x24 */ Toshi::TEmitter<ATrigger, ATriggerEvent> m_oEventEmitter;
    /* 0x30 */ Toshi::TCString m_sTriggerName;
};

#endif

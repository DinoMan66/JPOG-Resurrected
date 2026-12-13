// ATrigger (SimJP.exe): a trigger that resets after a delay.
#ifndef ATRIGGER_H
#define ATRIGGER_H

#include "TCString.h"

class ASaveData;

class ATrigger
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    bool IsTriggered();
    void ResetTrigger();
    void SetNeverReset(bool neverReset);
    void SetResetDelay(const float& delay);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ int m_iTriggerID;
    /* 0x14 */ unsigned char m_ucFlags;
    /* 0x15 */ unsigned char m_unk15[3];
    /* 0x18 */ float m_fResetDelay;
    /* 0x1C */ float m_fTimeUntilReset;
    /* 0x20 */ bool m_bTriggered;
    /* 0x21 */ bool m_bNeverReset;
    /* 0x22 */ unsigned char m_unk22[0xE];
    /* 0x30 */ Toshi::TCString m_sTriggerName;
};

#endif

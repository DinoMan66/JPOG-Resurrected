// ASafariLayingState (SimJP.exe): the state in which the player lays the safari route.
#ifndef ASAFARILAYINGSTATE_H
#define ASAFARILAYINGSTATE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ASafariLayingState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariLayingState)

private:
    void RemoveFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
    void AllocateDecals();

private:
    /* 0x04 */ unsigned char m_unk04[0x60];
    /* 0x64 */ unsigned char m_ucFlags;

private:
    bool IsFlag(unsigned char flag);

private:
    class AWallUnitNode* GetWall(unsigned int x, unsigned int y);
};

#endif

// AParkEventLocation (SimJP.exe): a park event at a place.
#ifndef APARKEVENTLOCATION_H
#define APARKEVENTLOCATION_H
#include "TObject.h"

namespace AParkEvent
{
enum ActionType { };
}

using Toshi::TClass;
using Toshi::TObject;

class AParkEventLocation : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkEventLocation)

public:
    virtual bool CanDoAction(AParkEvent::ActionType& type);

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ AParkEvent::ActionType m_eActionType;
};

#endif

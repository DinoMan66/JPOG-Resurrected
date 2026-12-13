// ARoadAddonInteraction (SimJP.exe): the steering interaction with a road add-on.
#ifndef AROADADDONINTERACTION_H
#define AROADADDONINTERACTION_H
#include "TObject.h"

class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class ARoadAddonInteraction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadAddonInteraction)

public:
    virtual bool IsFinished(ASteer* steer);

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ int m_iState;
};

#endif

// ADissolveState (SimJP.exe): the state that fades the screen between two others.
#ifndef ADISSOLVESTATE_H
#define ADISSOLVESTATE_H
#include "TObject.h"
#include "TInputInterface.h"
class AInputMap;

namespace Toshi
{
class TInputDevice;
}
class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class ADissolveState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADissolveState)

public:
    class ADissolveEvent
    {
    };

    virtual bool ParentAllowed(ARootState& parent);
    Toshi::TEmitter<ADissolveState, ADissolveEvent>& GetDissolveEventEmitter();
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);

private:
    /* 0x04 */ unsigned char m_unk04[0x59];
    /* 0x5D */ bool m_bControllerLost;
    /* 0x5E */ unsigned char m_unk5E[0x1E];
    /* 0x7C */ Toshi::TEmitter<ADissolveState, ADissolveEvent> m_oDissolveEventEmitter;

public:
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap);
};

#endif

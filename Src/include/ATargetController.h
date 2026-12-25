// ATargetController (SimJP.exe): the chooser of targets.
#ifndef ATARGETCONTROLLER_H
#define ATARGETCONTROLLER_H
#include "TObject.h"
#include "TTask.h"

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;


class ATarget;

// Chooses where an ATarget points. A controller's RequestTargetPosition is called by the target on every update.
class ATargetController : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ATargetController)

public:
    ATargetController();
    virtual ~ATargetController();

    virtual void RequestTargetPosition(ATarget& target) const = 0;
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
};

#endif

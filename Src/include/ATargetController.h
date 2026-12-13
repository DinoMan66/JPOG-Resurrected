// ATargetController (SimJP.exe): the chooser of targets.
#ifndef ATARGETCONTROLLER_H
#define ATARGETCONTROLLER_H
#include "TObject.h"

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;


class ATargetController : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATargetController)

public:
    virtual bool Deserialise(ASaveData& data);

public:
    ATargetController();
    virtual ~ATargetController();

public:
    virtual bool Serialise(ASaveData& data);
};

#endif

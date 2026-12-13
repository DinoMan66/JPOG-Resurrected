// AUnitBehaviourMgr (SimJP.exe): the manager of the unit behaviours.
#ifndef AUNITBEHAVIOURMGR_H
#define AUNITBEHAVIOURMGR_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitBehaviourMgr : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitBehaviourMgr)

public:
    void Create();
};

#endif

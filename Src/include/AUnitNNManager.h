// AUnitNNManager (SimJP.exe): the manager of the unit neural networks.
#ifndef AUNITNNMANAGER_H
#define AUNITNNMANAGER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitNNManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitNNManager)

public:
    void Create();
};

#endif

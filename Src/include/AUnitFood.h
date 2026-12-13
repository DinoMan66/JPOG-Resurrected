// AUnitFood (SimJP.exe): food placed in the park.
#ifndef AUNITFOOD_H
#define AUNITFOOD_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitFood : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitFood)

public:
    virtual int GetNumTraits() const;

protected:
    static void InsertOrders();

protected:
    virtual Toshi::TClass& GetSteerClass() const;
};

#endif

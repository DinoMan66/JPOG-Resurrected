// AUnitTypeList (SimJP.exe): a list of unit types.
#ifndef AUNITTYPELIST_H
#define AUNITTYPELIST_H
#include "TArray.h"
#include "TNodeList.h"
#include "TNodeWrapper.h"
#include "TObject.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AUnitTypeList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTypeList)

public:
    typedef Toshi::TNodeList< Toshi::TConstNodeWrapper<Toshi::TClass> > ClassList;

    AUnitTypeList();
    virtual ~AUnitTypeList();

    ClassList::Iterator Find(const Toshi::TClass& unitClass);

private:
    /* 0x04 */ ClassList m_oTypes; // name: guess

public:
    void AddUnitType(const class AUnit& unit);
    void AddUnitType(const Toshi::TClass& unitClass);
};

#endif

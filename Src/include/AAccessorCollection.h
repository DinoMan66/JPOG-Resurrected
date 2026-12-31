// AAccessorCollection (SimJP.exe): a collection of accessor tables.
#ifndef AACCESSORCOLLECTION_H
#define AACCESSORCOLLECTION_H

class AAccessorTable;
class ABaseAccessor;
class PPropertyValue;

#include "TObject.h"
#include "TPString.h"

class __declspec(dllexport) AAccessorCollection
{
public:
    bool AccessGet(const Toshi::TPCString& name, PPropertyValue& value);
    bool AccessSet(const Toshi::TPCString& name, const PPropertyValue& value);
    bool AccessCanModify(const Toshi::TPCString& name, bool& visible, bool& enabled);
    bool AccessModify(const Toshi::TPCString& name, const PPropertyValue& value);
    void AddTable(AAccessorTable* table, Toshi::TObject* object);

    AAccessorCollection();
    void Clear();

private:
    bool FindAccessor(const Toshi::TPCString& name, ABaseAccessor*& accessor, Toshi::TObject*& object);

    class __declspec(dllexport) AAccessorTableRef
    {
    public:
        /* 0x00 */ AAccessorTable* m_pTable;
        /* 0x04 */ Toshi::TObject* m_pObject;
    };

    /* 0x00 */ int m_iCount;
    /* 0x04 */ AAccessorTableRef m_aEntries[10];

public:
    ~AAccessorCollection();
};

#endif

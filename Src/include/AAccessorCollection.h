// AAccessorCollection (SimJP.exe): a collection of accessor tables.
#ifndef AACCESSORCOLLECTION_H
#define AACCESSORCOLLECTION_H

class AAccessorTable;

#include "TObject.h"

class AAccessorCollection
{
public:
    void AddTable(AAccessorTable* table, Toshi::TObject* object);

    AAccessorCollection();
    void Clear();

private:
    struct Entry
    {
        /* 0x00 */ AAccessorTable* m_pTable;
        /* 0x04 */ Toshi::TObject* m_pObject;
    };

    /* 0x00 */ int m_iCount;
    /* 0x04 */ Entry m_aEntries[1];

public:
    ~AAccessorCollection();
};

#endif

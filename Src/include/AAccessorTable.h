// AAccessorTable (SimJP.exe): the list of properties a class exposes to menus and scripts.
#ifndef AACCESSORTABLE_H
#define AACCESSORTABLE_H
#include "ABaseAccessor.h"
#include "TNewDelete.h"
#include "TSortedArray.h"

class AAccessorTable
{

public:
    ~AAccessorTable();
public:
    // Orders the accessors by name
    struct Comparator
    {
        static int Compare(ABaseAccessor* first, ABaseAccessor* second)
        {
            return first->GetName().Compare(second->GetName());
        }
    };

    /* 0x00 */ Toshi::TSortedArray<ABaseAccessor*, Comparator> m_oAccessors;
    AAccessorTable();
    bool IsEmpty();
    // Copies the accessors of the base class's table (none for a class at the top) before the class adds its own.
    void Initialise(AAccessorTable* baseTable);
    void AddAccessor(ABaseAccessor* accessor);
    __declspec(dllexport) void AddAccessor(const char* name, AAccessor::GetFunction get, AAccessor::SetFunction set = 0,
                     AAccessor::CanModifyFunction canModify = 0, AAccessor::SetFunction modify = 0)
    {
        AddAccessor(new AAccessor(name, get, set, canModify, modify));
    }

public:
    ABaseAccessor * FindAccessor(Toshi::TPCString const &);
};

#endif

// ALoadSaveState: the list of the saved games found.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ALoadSaveState.h"
#include "TNewDelete.h"

ALoadSaveState::ASaveHeader* ALoadSaveState::FindSaveHeader(const Toshi::TLString& name)
{
    ASaveHeader* found = 0;
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it.IsValid(); ++it)
    {
        Toshi::TLString headerName = (*it)->GetName();
        if (headerName == name)
        {
            found = *it;
            break;
        }
    }
    return found;
}

bool ALoadSaveState::DeleteSaveHeader(const Toshi::TLString& name)
{
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it.IsValid(); ++it)
    {
        Toshi::TLString headerName = (*it)->GetName();
        if (headerName == name)
        {
            ASaveHeader* header = *it;
            s_oSaveHeaders.RemoveAt(it.m_index);
            delete header;
            return true;
        }
    }
    return false;
}

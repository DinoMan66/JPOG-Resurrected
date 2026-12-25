// APhotoAlbum: adding a photograph that a mission asks for.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "APhotoAlbum.h"
#include "TSystem.h"
#include "TNewDelete.h"

bool APhotoAlbum::AddPhotoObjective(const Toshi::TCString& name, const int& count)
{
    APhotoObjective* objective = new APhotoObjective;
    objective->m_iCount = count;
    objective->m_oName = Toshi::TSystem::GetCStringPool()->Get(name);
    m_oObjectives.InsertTail(objective);
    return true;
}

bool APhotoAlbum::AddPhotoObjective(const Toshi::TCString& name, const Toshi::TCString& state, const int& count)
{
    APhotoObjective* objective = new APhotoObjective;
    objective->m_iCount = count;
    objective->m_oName = Toshi::TSystem::GetCStringPool()->Get(name);
    objective->m_oState = Toshi::TSystem::GetCStringPool()->Get(state);
    objective->m_bHasState = true;
    m_oObjectives.InsertTail(objective);
    return true;
}

// APhotoAlbum: the photographs that a mission asks for.
#include "APhotoAlbum.h"

bool APhotoAlbum::HasMetRequirements()
{
    bool met = true;
    for (Toshi::TNodeList<APhotoObjective>::Iterator it = m_oObjectives.Begin(); it != Toshi::TNodeList<APhotoObjective>::Iterator(m_oObjectives.End()); ++it)
    {
        const Toshi::TCString& name = it->m_oName.GetCString();
        const Toshi::TCString& state = it->m_oState.GetCString();
        int count;
        if (it->m_bHasState)
        {
            if (!HasTakenPhotoOfDinosaurType(name, state, count))
            {
                met = false;
            }
            else if (count < it->m_iCount)
            {
                met = false;
            }
        }
        else if (!HasTakenPhotoOfDinosaurType(name, count, 0, -1))
        {
            met = false;
        }
        else if (count < it->m_iCount)
        {
            met = false;
        }
        if (!met)
        {
            return false;
        }
    }
    return met;
}

bool APhotoAlbum::RemovePhotoObjective(const Toshi::TCString& name)
{
    Toshi::TNodeList<APhotoObjective>::Iterator it = m_oObjectives.Begin();
    APhotoObjective* found = 0;
    while (it != Toshi::TNodeList<APhotoObjective>::Iterator(m_oObjectives.End()))
    {
        if (it->m_oName.GetCString().CompareNoCase(name, -1) == 0)
        {
            found = it.operator->();
        }
        ++it;
        if (found)
        {
            m_oObjectives.Remove(found);
            delete found;
            found = 0;
        }
    }
    return true;
}

bool APhotoAlbum::RemovePhotoObjective(const Toshi::TCString& name, const Toshi::TCString& state)
{
    Toshi::TNodeList<APhotoObjective>::Iterator it = m_oObjectives.Begin();
    APhotoObjective* found = 0;
    while (it != Toshi::TNodeList<APhotoObjective>::Iterator(m_oObjectives.End()))
    {
        if (it->m_oName.GetCString().CompareNoCase(name, -1) == 0 && it->m_oState.GetCString().CompareNoCase(state, -1) == 0)
        {
            found = it.operator->();
        }
        ++it;
        if (found)
        {
            m_oObjectives.Remove(found);
            delete found;
            found = 0;
        }
    }
    return true;
}

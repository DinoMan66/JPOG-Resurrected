// APhotoAlbum: taking, scoring and deleting photographs.
#include "APhotoAlbum.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "APhotoAnalyser.h"
#include "TNewDelete.h"

bool APhotoAlbum::Create()
{
    m_oStatisticsListener.Connect(&AParkManager::GetParkStats()->GetEventEmitter(), this, OnQuarterlyUpdate, 0);
    return true;
}

bool APhotoAlbum::CreateNewPhoto(int& index)
{
    APhoto* photo = new APhoto();
    m_oPhotos.InsertTail(photo);
    m_iCurrentPhoto = m_oPhotos.Count();
    index = m_iCurrentPhoto;
    photo->f5bf330(m_oPhotos.Count());
    return true;
}

bool APhotoAlbum::HasTakenPhotoOfDinosaurType(const Toshi::TCString& type, int& count, int first, int last)
{
    count = 0;
    if (m_oPhotos.IsEmpty())
    {
        return false;
    }
    bool taken = false;
    int found = 0;
    int i = 0;
    for (Toshi::TNodeList<APhoto>::Iterator it = m_oPhotos.Begin(); it != m_oPhotos.End(); ++it, i++)
    {
        if (i < first)
        {
            continue;
        }
        if (last != -1 && i > last)
        {
            continue;
        }
        if (it->f5beae0(type, found) == true)
        {
            taken = true;
            count += found;
        }
    }
    return taken;
}

bool APhotoAlbum::HasTakenPhotoOfDinosaurType(const Toshi::TCString& type, const Toshi::TCString& state, int& count)
{
    count = 0;
    if (m_oPhotos.IsEmpty())
    {
        return false;
    }
    bool taken = false;
    int found = 0;
    for (Toshi::TNodeList<APhoto>::Iterator it = m_oPhotos.Begin(); it != Toshi::TNodeList<APhoto>::Iterator(m_oPhotos.End()); ++it)
    {
        if (it->f5bebb0(type, state, found))
        {
            taken = true;
            count += found;
        }
    }
    return taken;
}

bool APhotoAlbum::HasTakenPhotoOfDinosaur(DinoImageState state, int& count)
{
    count = 0;
    if (m_oPhotos.IsEmpty())
    {
        return false;
    }
    bool taken = false;
    int found = 0;
    for (Toshi::TNodeList<APhoto>::Iterator it = m_oPhotos.Begin(); it != Toshi::TNodeList<APhoto>::Iterator(m_oPhotos.End()); ++it)
    {
        if (it->f5bed40(state, found) == true)
        {
            taken = true;
            count += found;
        }
    }
    return taken;
}

bool APhotoAlbum::ScheduleDeletePhoto(const int& index)
{
    if (index <= 0 || index > m_oPhotos.Count())
    {
        return true;
    }
    APhoto* photo = GetPhotoFromIndex(index);
    m_oPhotos.Remove(photo);
    m_iCurrentPhoto = m_oPhotos.Count();
    m_oDeletedPhotos.InsertTail(photo);
    m_ucFlags |= 2;
    return true;
}

void APhotoAlbum::SetPhotoScore(const float& score, const int& index)
{
    GetPhotoFromIndex(index)->f5bf3b0(score);
    m_ucFlags |= 2;
}

void APhotoAlbum::RunScheduledDeletions()
{
    if (!m_oDeletedPhotos.IsEmpty())
    {
        m_oDeletedPhotos.DeleteAll();
    }
}

void APhotoAlbum::AddDinosaurToCurrentPhoto(const Toshi::TCString& type, const Toshi::TCString& name, DinoImageState state)
{
    m_oPhotos.Tail()->f5be960(type, name, state);
}

void APhotoAlbum::SetPhotoPrice(const int& index, const int& price)
{
    GetPhotoFromIndex(index)->f5bf380(price);
    m_ucFlags |= 2;
}

APhotoAlbum::APhoto* APhotoAlbum::GetCurrentPhoto()
{
    if (m_oPhotos.IsEmpty() == true)
    {
        return 0;
    }
    return m_oPhotos.Tail();
}

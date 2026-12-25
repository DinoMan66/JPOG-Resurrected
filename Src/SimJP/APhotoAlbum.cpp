// APhotoAlbum: the photographs taken in the park and their scores.
#include "APhotoAlbum.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "AParkStatistics.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APhotoAlbum)







void APhotoAlbum::ResetPenalty()
{
    m_fPenalty = 0.0f;
    m_ucFlags |= 2;
}



void APhotoAlbum::AdjustPenalty(const float& amount, bool subtract)
{
    if (subtract)
    {
        m_fPenalty += -amount;
    }
    else
    {
        m_fPenalty += amount;
    }
    m_ucFlags |= 2;
}

void APhotoAlbum::FreeCachedPhotoTextures()
{
    if ((m_ucFlags & 1) == 0)
    {
        m_ucFlags |= 1;
    }
}

void APhotoAlbum::CacheAllPhotosTextures()
{
    if ((m_ucFlags & 1) != 0)
    {
        m_ucFlags &= ~1;
    }
}

bool APhotoAlbum::IsPhotoMarkedAsSaveable(const int& index)
{
    return GetPhotoFromIndex(index)->m_bSaveable;
}

void APhotoAlbum::SetSaveable(const int& index, bool saveable)
{
    GetPhotoFromIndex(index)->m_bSaveable = saveable;
}

void APhotoAlbum::SetObjectiveScore(const int& score)
{
    m_iObjectiveScore = score;
}

int APhotoAlbum::PhotoCount()
{
    return m_oPhotos.Count();
}

bool __stdcall APhotoAlbum::OnQuarterlyUpdate(APhotoAlbum* album, AParkStatistics* statistics, AParkStatistics::ParkStatisticsEvent* event)
{
    if (event->m_iType == 0)
    {
        album->CheckPhotoReward();
    }
    return true;
}

void APhotoAlbum::ResetAlbum(bool reset)
{
    if (!reset)
    {
        while (!m_oPhotos.IsEmpty())
        {
            m_oDeletedPhotos.InsertTail(m_oPhotos.RemoveTail());
        }
    }
    else
    {
        m_oPhotos.DeleteAll();
    }
}

bool APhotoAlbum::Serialise(ASaveData& data)
{
    data.StartSubSection("RewardScores");
    Toshi::TArray<int>::Iterator it = m_aiRewardScores.Begin();
    data.PutValue("NumElements", m_aiRewardScores.Count());
    for (; it.IsValid(); ++it)
    {
        data.PutValue("Score", *it);
    }
    data.EndSubSection("RewardScores");
    return true;
}

void APhotoAlbum::AddPlayerRewardScore(const int& score)
{
    m_aiRewardScores.Add(score);
}

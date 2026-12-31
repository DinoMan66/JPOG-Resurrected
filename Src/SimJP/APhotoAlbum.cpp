// APhotoAlbum: the photographs taken in the park and their scores.
#include "APhotoAlbum.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "AParkStatistics.h"
#include "APhotoAnalyser.h"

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

APhotoAlbum::~APhotoAlbum()
{
    if (m_pAnalyser)
    {
        delete m_pAnalyser;
    }
    FreeCachedPhotoTextures();
    RunScheduledDeletions();
    m_oPhotos.DeleteAll();
    m_oObjectives.DeleteAll();
}

// The photographs themselves are gone after loading: what an older version of the file holds is read and dropped.
bool APhotoAlbum::Deserialise(ASaveData& data)
{
    m_oPhotos.DeleteAll();
    m_aiRewardScores.RemoveAll();
    m_ucFlags |= 1;
    unsigned int minorVersion = data.GetClassVersionMinor(m_sClass);
    unsigned int majorVersion = data.GetClassVersionMajor(m_sClass);
    if (majorVersion <= 1)
    {
        int photosStored;
        data.GetValue("m_iPhotosStored", photosStored);
        if (minorVersion < 1)
        {
            APhoto* photo = new APhoto;
            for (int i = 0; i < m_iCurrentPhoto; i++)
            {
                data.f5c0340(photo);
            }
            delete photo;
        }
        if (minorVersion >= 1)
        {
            Toshi::TNodeList<APhoto> photos;
            data.f5c0060(photos);
            photos.DeleteAll();
        }
        if (minorVersion >= 2)
        {
            float penaltyScore;
            data.GetValue("m_fPenaltyScore", penaltyScore);
        }
        if (minorVersion >= 3)
        {
            unsigned int flags;
            data.GetValue("Flags", flags);
            Toshi::TNodeList<APhotoObjective> objectives;
            data.f5bfd80(objectives);
            objectives.DeleteAll();
        }
    }
    if (majorVersion > 1)
    {
        data.StartSubSection("RewardScores");
        int count;
        data.GetValue("NumElements", count);
        for (int i = 0; i < count; i++)
        {
            int score;
            data.GetValue("Score", score);
            m_aiRewardScores.Add(score);
        }
        data.EndSubSection("RewardScores");
    }
    m_ucFlags |= 3;
    return true;
}

// APhotoAlbum: the photographs taken in the park and their scores.
#include "APhotoAlbum.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APhotoAlbum)

void APhotoAlbum::SetEnablePhotoAlbumDialog(bool enable)
{
    m_bDialogEnabled = enable;
}

bool APhotoAlbum::IsPhotoAlbumDialogEnabled()
{
    return m_bDialogEnabled;
}

bool APhotoAlbum::TexturesAreCached()
{
    return (m_ucFlags & 1) == 0;
}

APhotoAnalyser* APhotoAlbum::GetPhotoAnalyser()
{
    return m_pAnalyser;
}

const int& APhotoAlbum::GetObjectiveScore()
{
    return m_iObjectiveScore;
}

const float& APhotoAlbum::GetPenalty()
{
    return m_fPenalty;
}

void APhotoAlbum::ResetPenalty()
{
    m_fPenalty = 0.0f;
    m_ucFlags |= 2;
}

void APhotoAlbum::SetMaxPhotoCount(const int& count)
{
    m_iMaxPhotoCount = count;
}

int APhotoAlbum::MaxPhotoCount()
{
    return m_iMaxPhotoCount;
}

void APhotoAlbum::AdjustPenalty(const float& amount, bool subtract)
{
    if (!subtract)
    {
        m_fPenalty += amount;
    }
    else
    {
        m_fPenalty += -amount;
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
    return m_iPhotoCount;
}

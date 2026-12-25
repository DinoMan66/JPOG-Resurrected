// APhotoAlbum: finding a photograph by its number.
#include "APhotoAlbum.h"
#include "APhotoAnalyser.h"

// Index numbers start at 1.
APhotoAlbum::APhoto* APhotoAlbum::GetPhotoFromIndex(const int& index)
{
    int i = 0;
    int count = index - 1;
    APhoto* photo = m_oPhotos.Head();
    while (i != count)
    {
        i++;
        if (photo)
            photo = photo->Next();
    }
    return photo;
}

void APhotoAlbum::AnalyseTakenPhoto(const Toshi::TVector2& position, const Toshi::TVector2& size, const float& zoom)
{
    float score = 0.0f;
    score = m_pAnalyser->DeterminePhotoScore(position, size, zoom);
    int index = m_oPhotos.Count();
    SetPhotoScore(score, index);
    m_ucFlags |= 2;
}

short APhotoAlbum::GetPhotoTextureID(const int& index, bool unused)
{
    if (index > m_oPhotos.Count() || index == -1)
    {
        return m_sEmptyTexture;
    }
    if (GetPhotoFromIndex(index)->f5bf350())
    {
        return GetPhotoFromIndex(index)->f5bf340();
    }
    return m_sEmptyTexture;
}

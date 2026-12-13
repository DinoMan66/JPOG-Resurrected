// APhotoAlbum: finding a photograph by its number.
#include "APhotoAlbum.h"

// Index numbers start at 1.
APhotoAlbum::APhoto* APhotoAlbum::GetPhotoFromIndex(const int& index)
{
    int count = index - 1;
    APhoto* photo = m_pFirstPhoto;
    for (int i = 0; i != count; i++)
    {
        if (photo)
            photo = photo->m_pNext;
    }
    return photo;
}

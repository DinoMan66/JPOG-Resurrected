// APhotoAlbum: score and price of one photograph.
#include "APhotoAlbum.h"

float APhotoAlbum::GetPhotoScore(const int& index)
{
    return GetPhotoFromIndex(index)->f5bf3a0();
}

float APhotoAlbum::GetPhotoCost(const int& index)
{
    return (float)GetPhotoFromIndex(index)->f5bf390();
}

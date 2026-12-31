// PGUITRTextureFactory: creation and loading of textures (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TFile.h"

using Toshi::TCString;
using Toshi::TFile;
using Toshi::TPCString;
using Toshi::TTextureResource;

// Makes room for 200 textures
void PGUITRTextureFactory::Create(PGUITRDisplayContext* context)
{
    m_pDisplayContext = context;
    m_oTextures.SetCount(200);
    m_oTextures.SetCount(0);
}

// The file lies in the texture root folder
TTextureResource* PGUITRTextureFactory::LoadTTexture(const TPCString& name, int& width, int& height)
{
    TCString path;
    path = m_oTextureRoot + "/";
    path = path + name;
    TFile* file = TFile::Create(path, TFile::FileMode_Read);
    if (file == 0)
    {
        return 0;
    }
    int size = file->GetSize();
    unsigned char* data = new unsigned char[size];
    file->Read(data, size);
    TFile::Destroy(file);
    TTextureResource* texture = ReadPPM(data, size, width, height);
    delete[] data;
    return texture;
}

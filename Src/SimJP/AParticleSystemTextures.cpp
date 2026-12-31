// AParticleSystem: loading the picture of a material.
#include "AParticleSystem.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "APPMHandler.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TFile.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSysShader.h"
#include "TTextureFactory.h"

extern AApplication g_oTheApp;

// 32 bit textures come from the .ppm files, smaller ones from the .dds files
void AParticleSystem::LoadTexture(Toshi::TSysMaterial*& material, Toshi::TTextureResource*& texture, const char* name)
{
    Toshi::TSysShader* shader = static_cast<Toshi::TSysShader*>(
        g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8)));
    material = shader->CreateMaterial(0);
    material->Create(0);
    Toshi::TCString path;
    path.Format("%s.ppm", name);
    Toshi::TTextureFactory* factory = static_cast<Toshi::TTextureFactory*>(
        g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
    APPMHandler picture;
    bool use32Bit = Toshi::TRenderInterface::GetRenderer()->Supports32BitTextures();
    int screenDepth;
    g_oTheApp.GetRootTask()->GetOptions()->GetOption("ScreenDepth", screenDepth);
    if (screenDepth == 16)
    {
        use32Bit = false;
    }
    AOptionLogic optionLogic;
    AOptionLogic::LMH textureQuality;
    optionLogic.GetOption(static_cast<AOptionLogic::OPTION>(1), textureQuality);
    if (textureQuality != AOptionLogic::LMH_HIGH)
    {
        use32Bit = false;
    }
    if (use32Bit == true)
    {
        picture.f4765b0(path, 2, 0);
        unsigned int width = picture.GetWidth();
        unsigned int height = picture.GetHeight();
        texture = factory->CreateTextureFromMemory(picture.GetPixels(), picture.f4770a0(), 32, width, height);
    }
    else
    {
        Toshi::TCString ddsPath;
        ddsPath.Format("%s.dds", name);
        Toshi::TFile* file = Toshi::TFile::Create(ddsPath, 1);
        if (file)
        {
            char* data = new char[file->GetSize()];
            file->Read(data, file->GetSize());
            texture = factory->CreateTextureFromMemory(data, file->GetSize(), 0, 0, 0);
            delete[] data;
            Toshi::TFile::Destroy(file);
        }
        else
        {
            texture = Toshi::TRenderInterface::GetRenderer()->GetInvalidTexture();
        }
    }
    material->SetNumTextures(1);
    material->SetTexture(0, texture);
}

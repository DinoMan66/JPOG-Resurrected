// AGameController: loading the textures of the paths, with a material for each.
#include "AGameController.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "APPMHandler.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TFile.h"
#include "TLightingNode.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSysShader.h"
#include "TTextureFactory.h"
#include <stdio.h>

extern AApplication g_oTheApp;

extern const char* g_83d520[];          // the names of the textures

// 32 bit textures come from the .ppm files, smaller ones from the .dds files
void AGameController::LoadTextures()
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Toshi::TTextureFactory* factory =
        static_cast<Toshi::TTextureFactory*>(renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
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
    int i;
    for (i = 0; i < 17; i++)
    {
        char path[128];
        if (use32Bit == true)
        {
            sprintf(path, "Data/Terrain/Textures/%s.ppm", g_83d520[i]);
            picture.f4765b0(path, 2, 0);
            g_8c4880[i] = factory->CreateTextureFromMemory(picture.GetPixels(), picture.GetWidth() * 4 * picture.GetHeight(), 32, picture.GetWidth(), picture.GetHeight());
        }
        else
        {
            sprintf(path, "Data/Terrain/Textures/%s.dds", g_83d520[i]);
            Toshi::TFile* file = Toshi::TFile::Create(Toshi::TCString(path), 1);
            if (file)
            {
                char* data = new char[file->GetSize()];
                file->Read(data, file->GetSize());
                g_8c4880[i] = factory->CreateTextureFromMemory(data, file->GetSize(), 0, 0, 0);
                delete[] data;
                Toshi::TFile::Destroy(file);
            }
            else
            {
                g_8c4880[i] = Toshi::TRenderInterface::GetRenderer()->GetInvalidTexture();
            }
        }
    }

    Toshi::TSysShader* shader = static_cast<Toshi::TSysShader*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8)));
    for (i = 0; i < 17; i++)
    {
        Toshi::TSysMaterial* material = shader->CreateMaterial(0);
        material->Create(1);
        material->SetTexture(0, g_8c4880[i]);
        m_apMaterials[i] = material;
    }
    Toshi::TSysMaterial* invalidMaterial = shader->CreateMaterial(0);
    invalidMaterial->Create(1);
    invalidMaterial->SetTexture(0, g_8c4880[0]);
    Toshi::TVector4 colour = m_apSceneGroups[4]->GetAmbientColour();
    colour.w = 1.0f;
    invalidMaterial->SetColour(colour);
    m_pInvalidRoadMat = invalidMaterial;
}

// ARootTask: loading a material library with its key frames. Apart from the functions it calls out of line.
#include "ARootTask.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "PGUIRenderer.h"
#include "TCString.h"
#include "TFile.h"
#include "TMaterialLibrary.h"
#include "TRenderInterface.h"
#include <stdio.h>

extern AApplication g_oTheApp;

extern const char* g_83d688;            // for every library 1 when it has textures of its own

// A library can come in versions for the model quality ("_lo", "_md", "_hi") and for 16 bit textures ("16"). When there is
// no file for both, one of them is dropped, and then the other.
void ARootTask::LoadMaterialLibrary(int library)
{
    Toshi::TMaterialLibraryManager* manager = Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager();
    Toshi::TCString quality("");
    Toshi::TCString depth("");
    AOptionLogic optionLogic;
    int screenDepth;
    g_oTheApp.GetRootTask()->GetOptions()->GetOption("ScreenDepth", screenDepth);
    AOptionLogic::LMH textureQuality;
    optionLogic.GetOption(static_cast<AOptionLogic::OPTION>(1), textureQuality);
    bool use16Bit = !Toshi::TRenderInterface::GetRenderer()->Supports32BitTextures() || screenDepth == 16 || textureQuality != AOptionLogic::LMH_HIGH;
    if (++m_aMaterialLibraries[library].m_iRefCount == 1)
    {
        m_pAnimationSystem->LoadKeyFrameLibrary(library);
        if (g_83d688[library] == 1)
        {
            AOptions* options = g_oTheApp.GetRootTask()->GetOptions();
            int modelQuality = 0;
            if (options->GetOption("ModelQuality", modelQuality) == true)
            {
                if (modelQuality == 0)
                {
                    quality = Toshi::TCString("_lo");
                }
                else if (modelQuality == 1)
                {
                    quality = Toshi::TCString("_md");
                }
                else if (modelQuality == 2)
                {
                    quality = Toshi::TCString("_hi");
                }
            }
            if (use16Bit == true)
            {
                depth = "16";
            }
            else
            {
                depth = "";
            }

            char path[128];
            if (use16Bit == true)
            {
                sprintf(path, "data/matlibs/%s%s%s.tml", sm_aszMaterialLibraryNames[library], quality.GetString(0), depth.GetString(0));
                Toshi::TFile* file = Toshi::TFile::Create(Toshi::TCString(path), 1);
                if (file)
                {
                    Toshi::TFile::Destroy(file);
                }
                else
                {
                    sprintf(path, "data/matlibs/%s%s.tml", sm_aszMaterialLibraryNames[library], depth.GetString(0));
                    file = Toshi::TFile::Create(Toshi::TCString(path), 1);
                    if (file)
                    {
                        Toshi::TFile::Destroy(file);
                        quality = "";
                    }
                    else
                    {
                        depth = "";
                        sprintf(path, "data/matlibs/%s%s.tml", sm_aszMaterialLibraryNames[library], quality.GetString(0));
                        file = Toshi::TFile::Create(Toshi::TCString(path), 1);
                        if (file)
                        {
                            Toshi::TFile::Destroy(file);
                        }
                        else
                        {
                            quality = "";
                        }
                    }
                }
            }
            else
            {
                sprintf(path, "data/matlibs/%s%s.tml", sm_aszMaterialLibraryNames[library], quality.GetString(0));
                Toshi::TFile* file = Toshi::TFile::Create(Toshi::TCString(path), 1);
                if (file)
                {
                    Toshi::TFile::Destroy(file);
                }
                else
                {
                    quality = "";
                    depth = "";
                }
            }
            sprintf(path, "data/matlibs/%s%s%s.tml", sm_aszMaterialLibraryNames[library], quality.GetString(0), depth.GetString(0));
            m_aMaterialLibraries[library].m_uiLibrary = manager->LoadMaterialLibrary(path);
            if (library >= 0 && library <= 6)
            {
                m_pGUISystem->GetTextureFactory()->ResolveMaterials();
            }
        }
    }
}

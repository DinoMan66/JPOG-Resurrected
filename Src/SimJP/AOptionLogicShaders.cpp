// AOptionLogic: the shaders that the graphics options change.
#include "AOptionLogic.h"
#include "TNodeTree.h"
#include "TRenderInterface.h"
#include "TTerrainShader.h"

// Creates the shaders of the terrain and the grass when there is no park yet
void AOptionLogic::GetShaders(Toshi::TTerrainShader*& terrainShader, Toshi::TGrassShader*& grassShader, Toshi::TSkinShader*& skinShader)
{
    Toshi::TRenderInterface* renderer = Toshi::TRenderInterface::GetRenderer();
    terrainShader = static_cast<Toshi::TTerrainShader*>(renderer->FindOrphanedResource("SHTERRAIN", 0));
    grassShader = static_cast<Toshi::TGrassShader*>(renderer->FindOrphanedResource("SHGRASS", 0));
    skinShader = reinterpret_cast<Toshi::TSkinShader*>(renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(9)));
    if (!terrainShader)
    {
        Toshi::TResource* parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(7));
        terrainShader = static_cast<Toshi::TTerrainShader*>(renderer->CreateResource(Toshi::TClass::Find("TTerrainShaderHAL", 0), "SHTERRAIN", parent));
        terrainShader->Create();
    }
    if (!grassShader)
    {
        Toshi::TResource* parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(7));
        grassShader = static_cast<Toshi::TGrassShader*>(renderer->CreateResource(Toshi::TClass::Find("TGrassShaderHAL", 0), "SHGRASS", parent));
        grassShader->Create(0);
        // the system shader stays the first one, so that it is drawn before the grass
        Toshi::TResource* systemShader = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8));
        parent = systemShader->Parent();
        renderer->GetResourceTree()->Remove(*systemShader, false);
        renderer->GetResourceTree()->Insert(parent, systemShader);
    }
}

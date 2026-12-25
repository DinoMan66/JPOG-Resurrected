// TRenderInterface: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TRenderContext.h"
#include "TCString.h"
#include "TSystem.h"
#include "TFile.h"
#include "TScene.h"
#include "TVertexFactoryResourceInterface.h"
#include "TIndexFactoryResourceInterface.h"
#include <string.h>

namespace Toshi {

void TRenderInterface::DeleteResourceAtomic(TResource* resource)        // 0xc120
{
    if (resource)
    {
        if (resource->m_pChild)
            DeleteResourceRecurse(resource->m_pChild);
        if (resource->IsCreated() == true)
            resource->OnDestroy();
        m_Resources.Remove(*resource, false);
        if (resource->m_iFlags & TResource::FLAG_INPLACE)
            resource->~TResource();
        else
            delete resource;
    }
}

bool TRenderInterface::CreateSystemResources()                          // 0xbce0
{
    TCString("  Adding base resources\n").Print();

    m_SystemResources[0] = CreateResource(&TNullResource::m_sClass, "VFactories", 0);

    TVertexFactoryFormat sysFormat;
    m_SystemResources[1] = CreateResource(TClass::Find("TVertexFactoryResource", 0), "VFSYSVNDUV1",
                                          m_SystemResources[0]);
    sysFormat.m_uiNumStreams = 1;
    sysFormat.m_aStreamFormats[0].m_uiVertexSize = 24;
    sysFormat.m_aStreamFormats[0].m_uiUnk = 0;
    ((TVertexFactoryResourceInterface*)m_SystemResources[1])->Create(&sysFormat, 11000, 0);

    TVertexFactoryFormat skinFormat;
    m_SystemResources[2] = CreateResource(TClass::Find("TVertexFactoryResource", 0), "VFSKIN",
                                          m_SystemResources[0]);
    skinFormat.m_uiNumStreams = 1;
    skinFormat.m_aStreamFormats[0].m_uiVertexSize = 40;
    skinFormat.m_aStreamFormats[0].m_uiUnk = 0;
    ((TVertexFactoryResourceInterface*)m_SystemResources[2])->Create(&skinFormat, 11000, 0);

    m_SystemResources[7] = CreateResource(&TNullResource::m_sClass, "Shaders", 0);
    m_SystemResources[8] = CreateResource(TClass::Find("TSysShaderHAL", 0), "SHSYS", m_SystemResources[7]);
    m_SystemResources[8]->Create();
    m_SystemResources[9] = CreateResource(TClass::Find("TSkinShaderHAL", 0), "SHSKIN", m_SystemResources[7]);
    m_SystemResources[9]->Create();
    m_SystemResources[11] = CreateResource(TClass::Find("TLineShaderHAL", 0), "SHLINE", m_SystemResources[7]);
    m_SystemResources[11]->Create();

    m_SystemResources[5] = CreateResource(&TNullResource::m_sClass, "IFactories", 0);
    m_SystemResources[6] = CreateResource(TClass::Find("TIndexFactoryResource", 0), "IFSYS",
                                          m_SystemResources[5]);
    ((TIndexFactoryResourceInterface*)m_SystemResources[6])->Create(11000, 0);

    m_SystemResources[12] = CreateResource(&TNullResource::m_sClass, "Storage", 0);
    m_SystemResources[13] = CreateResource(&TNullResource::m_sClass, "Meshes", m_SystemResources[12]);
    m_SystemResources[14] = CreateResource(&TNullResource::m_sClass, "Textures", m_SystemResources[12]);
    m_SystemResources[15] = CreateResource(&TNullResource::m_sClass, "Sounds", m_SystemResources[12]);
    m_SystemResources[16] = CreateResource(&TNullResource::m_sClass, "GFXFiles", m_SystemResources[12]);
    m_SystemResources[17] = CreateResource(&TScene::m_sClass, "Scene", 0);
    m_SystemResources[17]->Create();
    m_SystemResources[18] = CreateResource(TClass::Find("TTextureFactoryHAL", 0), "TextureFactory", 0);
    m_SystemResources[18]->Create();

    // the material library manager's default shaders (+0x14..+0x20)
    m_MaterialLibraryManager.SetShader(0, (TShader*)m_SystemResources[9]);
    m_MaterialLibraryManager.SetShader(1, (TShader*)m_SystemResources[10]);
    m_MaterialLibraryManager.SetShader(2, (TShader*)m_SystemResources[10]);
    m_MaterialLibraryManager.SetShader(3, (TShader*)m_SystemResources[8]);
    return true;
}

} // namespace Toshi

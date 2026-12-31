// The texture factory's functions that make and look up textures (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TMaterialLibrary.h"
#include "TNewDelete.h"
#include "TSpriteShader.h"

// A nameless texture with a material of its own
short PGUITRTextureFactory::GetTextureID(Toshi::TTextureResource* texture)
{
    Toshi::TSpriteMaterial* material = m_pDisplayContext->GetShader()->CreateMaterial(0);
    material->Create();
    int width = texture->GetWidth();
    int height = texture->GetHeight();
    material->SetTexture(texture);
    short id = AllocateTextureID();
    m_oTextures[id] = new Texture(Toshi::TPCString(), this, material, width, height);
    return id;
}

// Looks the material up in the material libraries by its name
void PGUITRTextureFactory::Texture::Validate()
{
    if (!m_name.IsEmpty()) {     // TPCString::IsEmpty: a missing name counts as empty without the shared empty string
        static const TClass* s_pMaterialClass = TClass::Find("TSpriteMaterialHAL", 0);
        Toshi::TMaterial* material = Toshi::TRenderInterface::GetRenderer()->GetMaterialLibraryManager()->GetMaterial(m_name->GetString(0));
        if (material == 0 || !material->IsA(*s_pMaterialClass)) {
            m_pMaterial = 0;
            return;
        }
        m_pMaterial = static_cast<Toshi::TSpriteMaterial*>(material);
        m_iWidth = m_pMaterial->GetTexture()->GetWidth();
        m_iHeight = m_pMaterial->GetTexture()->GetHeight();
    }
}

void PGUITRTextureFactory::TextureSet::Invalidate()
{
    for (Iterator it = Begin(); it != Iterator(End()); ++it) {
        it->GetObject()->Invalidate();
    }
}

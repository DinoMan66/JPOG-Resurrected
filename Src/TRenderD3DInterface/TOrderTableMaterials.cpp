// TOrderTable: registers materials and renders what is queued for them (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TOrderTable.h"
#include "TRenderInterface.h"
#include "TShader.h"

extern "C" __declspec(dllimport) bool __stdcall TRenderInterface_GetFlushShaderSorted();

namespace Toshi {

// A material that is registered already keeps its entry; without a free entry there is none
TRegMaterial* TOrderTable::RegisterMaterial(TMaterial* material)
{
    if (material->GetRegMaterial() != 0) {
        return material->GetRegMaterial();
    }
    TRegMaterial* regMaterial = 0;
    if (!m_oFreeMaterials.IsEmpty()) {
        regMaterial = m_oFreeMaterials.RemoveHead();
        m_oRegisteredMaterials.InsertTail(regMaterial);
        regMaterial->SetFlags(1);
        regMaterial->SetMaterial(material);
        material->SetRegMaterial(regMaterial);
    }
    return regMaterial;
}

void TOrderTable::DeregisterMaterial(TRegMaterial* regMaterial)
{
    if (regMaterial->m_uiFlags & 1) {
        TMaterial* material = regMaterial->m_pMaterial;
        regMaterial->GetList()->Remove(regMaterial);
        m_oFreeMaterials.InsertHead(regMaterial);
        regMaterial->SetFlags(0);
        regMaterial->SetMaterial(0);
        material->SetRegMaterial(0);
    }
}

void TOrderTable::Render()
{
    if (!TRenderInterface_GetFlushShaderSorted()) {
        for (TRegMaterial* unsortedMaterial = m_pUsedMaterials; unsortedMaterial != 0; unsortedMaterial = unsortedMaterial->m_pNexUsedMaterial) {
            unsortedMaterial->Render();
        }
        m_pUsedMaterials = 0;
    } else {
        for (TRegMaterial* regMaterial = m_pUsedMaterialsSorted; regMaterial != 0; regMaterial = regMaterial->m_pNexUsedMaterial) {
            regMaterial->Render();
        }
        m_uiNumRenderPackets = 0;
        m_pUsedMaterialsSorted = 0;
    }
}

} // namespace Toshi

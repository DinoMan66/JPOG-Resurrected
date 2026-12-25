// ABuildPreviewPopup: the popup shown while a building is being placed. Base classes are not declared yet, so the
// leading padding also covers their members.
#include "ABuildPreviewPopup.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABuildPreviewPopup)

Toshi::TGUIWidget* ABuildPreviewPopup::GetFootprint()
{
    return m_pFootprint;
}

Toshi::TGUIWidget* ABuildPreviewPopup::GetHelpLabel()
{
    return m_pHelpLabel;
}

Toshi::TGUIWidget* ABuildPreviewPopup::GetCountLabel()
{
    return m_pCountLabel;
}

Toshi::TGUIWidget* ABuildPreviewPopup::GetCostLabel()
{
    return m_pCostLabel;
}

Toshi::TGUIWidget* ABuildPreviewPopup::GetNameLabel()
{
    return m_pNameLabel;
}

bool ABuildPreviewPopup::OnDeactivate()
{
    return AGameDialog::OnDeactivate();
}

bool ABuildPreviewPopup::OnActivate()
{
    return AGameDialog::OnActivate();
}

bool ABuildPreviewPopup::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

AGUIRenderModel* ABuildPreviewPopup::GetPreviewRenderer()
{
    return m_pPreviewRenderer;
}

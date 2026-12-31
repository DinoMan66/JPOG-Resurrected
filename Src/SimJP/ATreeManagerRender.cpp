// ATreeManager: drawing the trees of one square.
#include "ATreeManager.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "TGFXFileInstanceObject.h"
#include "TLightingNode.h"
#include "TRenderContext.h"
#include "TRenderInterface.h"
#include "TTransformObject.h"
#include "TViewport.h"

extern AApplication g_oTheApp;

// All trees of a kind share one model, which is moved from tree to tree. A tree in the colour for invalid places
// is drawn with the lights of a scene group of its own.
void ATreeManager::RenderTreeList(Toshi::TQList<ATreeNode>& trees)
{
    Toshi::TLightingNode* invalidLight = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(4);
    for (Toshi::TQList<ATreeNode>::Iterator it = trees.Begin(); it != trees.End(); ++it)
    {
        TreeModel* model = m_ppTreeModels[it->m_ucTree & 0x7F];
        Toshi::TTransformObject* transform = model->m_pUnk00->m_pInstance->GetTransformObject();
        transform->SetQuat(it->m_oRotation);
        transform->SetTranslate(it->m_oPosition);
        transform->SetScale(1.0f, 1.0f, it->m_fUnk24);
        if (it->m_ucTree & 0x80)
        {
            Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
            Toshi::TRenderContext* context = g_oTheApp.GetRootTask()->GetARenderer()->GetViewport()->GetRenderContext();
            Toshi::TMatrix44 lightDirection = renderer->GetLightDirectionMatrix();
            Toshi::TMatrix44 lightColour = renderer->GetLightColourMatrix();
            Toshi::TVector4 ambientColour = context->GetAmbientColour();
            renderer->SetLightDirectionMatrix(invalidLight->GetLightDirectionMatrix());
            renderer->SetLightColourMatrix(invalidLight->GetLightColourMatrix());
            context->SetAmbientColour(invalidLight->GetAmbientColour());
            model->m_pUnk00->m_pInstance->GetTransformObject()->Render(*m_pScene);
            renderer->SetLightDirectionMatrix(lightDirection);
            renderer->SetLightColourMatrix(lightColour);
            context->SetAmbientColour(ambientColour);
        }
        else
        {
            model->m_pUnk00->m_pInstance->GetTransformObject()->Render(*m_pScene);
        }
    }
}

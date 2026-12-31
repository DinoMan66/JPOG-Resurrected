// AAttachmentObject: loads the object's model and attaches it to the owner.
#include "AAttachmentObject.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "ARootTask.h"
#include "TFile.h"
#include "TJPShadowFudgeNode.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AAttachmentObject::AttachObject(bool visible)
{
    if (m_pObject)
    {
        delete m_pObject;
        m_pObject = 0;
    }
    Toshi::TCString fileName(Toshi::TFile::ConcatPath("Data/Models/", m_pType->m_oModel.GetCString()));
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();
    m_pObject = AAnimatableObject::LoadAnimatableObject(fileName, static_cast<AFadeDist::Type>(5), gameController->GetShadowingSceneGraphGroup(0), false);
    if (m_pType->m_iMaterial)
    {
        m_pObject->SetSingleMaterial(m_pType->m_iMaterial);
    }

    AAnimatableObject* owner = GetOwnerAnimObject();
    ALocator* locator = owner->GetLocatorSet()->GetLocator(m_oName.GetCString());
    if (locator)
    {
        m_pObject->AttachToUnit(owner, locator, 0);
    }
    m_pObject->SetAutoBlend(false);
    if (!visible)
    {
        m_pObject->PlayAnim(m_pType->m_pAnimations[m_iShowAnimation].m_oObjectAnim, false, false);
    }
    else
    {
        const ANamedAnimation& animation = m_pType->m_pAnimations[m_iShowAnimation].m_oObjectAnim;
        if (animation.IsStartAnimation())
        {
            m_pObject->StopAllUserAnimationsInstant(false);
            m_pObject->PlayAnim(animation.GetLoopAnimFromStartName(), true, false);
        }
    }
}

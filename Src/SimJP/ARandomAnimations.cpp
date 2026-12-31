// ARandomAnimations (SimJP.exe)
#include "ARandomAnimations.h"
#include "AAnimatableObject.h"
#include "AAnimatableObjectType.h"
#include "AAnimationState.h"
#include "TNewDelete.h"

void __stdcall ARandomAnimations::InitialiseStatic()
{
}

void __stdcall ARandomAnimations::DeinitialiseStatic()
{
}

Toshi::TObject* __stdcall ARandomAnimations::CreateObject()
{
    return 0;
}

Toshi::TObject* __stdcall ARandomAnimations::CreateObjectInPlace(void* memory)
{
    return 0;
}

Toshi::TClass& ARandomAnimations::GetClass() const
{
    return m_sClass;
}

void ARandomAnimations::Clear()
{
    m_oFreeNodes.Append(m_oNodes);
}

void ARandomAnimations::AddAnimation(const Toshi::TCString& name, OBJECT_ANIM_STATES state, float minTime, float maxTime)
{
    AAnimationState* animationState = m_rObject.m_pObjectType->GetState(state);
    if (animationState)
    {
        unsigned int animation = animationState->GetAnimationID(name);
        for (Toshi::TNodeList<ARANode>::Iterator it = m_oNodes.Begin(); it != Toshi::TNodeList<ARANode>::Iterator(m_oNodes.End()); ++it)
        {
            if (it->IsEqual(animation, state))
            {
                it->SetValues(minTime, maxTime);
                return;
            }
        }
        ARANode* node;
        if (m_oFreeNodes.IsEmpty() == true)
        {
            node = new ARANode(animation, state, minTime, maxTime);
        }
        else
        {
            node = m_oFreeNodes.RemoveHead();
            node->SetNew(animation, state, minTime, maxTime);
        }
        m_oNodes.InsertTail(node);
    }
}

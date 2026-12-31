// AAnimatableObject: the step of the animations of one frame.
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AAnimationState.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

// Starts what is new in the list, takes out what has ended and plays what comes after it. Returns how many animations it has seen.
int AAnimatableObject::PlayAnims(AVisibleUnit* unit, Toshi::TNodeList<AAnimationRef>& animations, int maxAnimations)
{
    AAnimationSystem* system = g_oTheApp.GetRootTask()->GetAnimationSystem();
    int numAnimations = 0;
    Toshi::TNodeList<AAnimationRef>::Iterator it = animations.Begin();
    while (numAnimations < maxAnimations)
    {
        if (it == animations.End())
        {
            break;
        }
        bool finished;
        if (it->m_uiFlags & 0x10)
        {
            finished = !system->IsAnimationPlaying(*it.Get(), m_pModelInstance);
            if (it->m_fLoop < 0.0f && !finished)
            {
                it->m_fSpeed = 1.0f;
                if (it->m_pState->HasEnd())
                {
                    it->m_fLoop = 1.0f;
                }
                else
                {
                    system->ModifyAnimationParams(*it.Get(), m_pModelInstance);
                    system->StopAnimation(*it.Get(), m_pModelInstance);
                }
            }
            system->ModifyAnimationParams(*it.Get(), m_pModelInstance);
        }
        else if (it->m_pState->WillBlend(static_cast<OBJECT_MOVEMENT_STATES>(m_unk50), static_cast<OBJECT_POSTURE_STATES>(m_unk54),
                                         static_cast<OBJECT_DAMAGE_STATES>(m_unk58)) == true)
        {
            if (!(it->m_uiFlags & AAnimationRef::FLAG_STARTED))
            {
                if (it->m_pState->NeedIdleLock())
                {
                    if (m_pModelInstance->m_uiFlags & 0x08)
                    {
                        system->AddAnimationControlled(*it.Get(), m_pModelInstance);
                        system->ModifyAnimationParams(*it.Get(), m_pModelInstance);
                        m_pModelInstance->m_uiFlags &= ~0x08;
                        m_pModelInstance->m_uiFlags |= 0x10;
                        StopAnimState(static_cast<OBJECT_ANIM_STATES>(4));
                        StopAnimState(static_cast<OBJECT_ANIM_STATES>(2));
                        StopAnimState(static_cast<OBJECT_ANIM_STATES>(1));
                        StopAnimState(static_cast<OBJECT_ANIM_STATES>(3));
                    }
                }
                else
                {
                    system->AddAnimationControlled(*it.Get(), m_pModelInstance);
                    system->ModifyAnimationParams(*it.Get(), m_pModelInstance);
                }
                // Added, but the animation system did not start it
                finished = (it->m_uiFlags & (AAnimationRef::FLAG_STARTED | AAnimationRef::FLAG_ADDED)) == AAnimationRef::FLAG_ADDED;
            }
            else
            {
                finished = !system->IsAnimationPlaying(*it.Get(), m_pModelInstance);
                if (!finished)
                {
                    system->ModifyAnimationParams(*it.Get(), m_pModelInstance);
                }
            }
        }
        else
        {
            finished = false;
        }
        if (unit && it->m_pBreakpoints)
        {
            UpdateBreakpoints(*unit, *it.Get());
        }
        if (finished == true)
        {
            bool added = true;
            AAnimationRef* animation = it.Get();
            ++it;
            if (!(animation->m_uiFlags & AAnimationRef::FLAG_ADDED))
            {
                added = false;
            }
            system->RemoveAnimation(*animation, m_pModelInstance);
            if (animation->m_uiFlags & AAnimationRef::FLAG_LOOPING)
            {
                AddNotification(animation->m_pState->GetStateID());
            }
            if (animation->m_pState->NeedIdleLock())
            {
                m_pModelInstance->m_uiFlags |= 0x08;
                m_pModelInstance->m_uiFlags &= ~0x10;
            }
            if (animation->m_uiFlags & 0x80)
            {
                SetNoTransformAttachedUnit();
            }
            if (animation->m_unk2C)
            {
                animation->m_fBlendOut = 0.0f;
                PlayAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(animation->m_pState->GetStateID()), animation->m_unk2C,
                    AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
                    AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                    AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, (animation->m_uiFlags & 0x100) ? true : false);
            }
            else if (!(animation->m_uiFlags & 0x40))
            {
                if (animation->m_pState->IsStart(animation->m_uiAnimationID))
                {
                    if (added)
                    {
                        unsigned int next = animation->m_pState->GetNextAnimation(animation->m_uiAnimationID);
                        if (next)
                        {
                            if ((animation->m_uiFlags & 0x10) && !animation->m_pState->HasMultipleEnds())
                            {
                                next = animation->m_pState->GetNextAnimation(next);
                                if (next)
                                {
                                    animation->m_fBlendOut = 0.0f;
                                    PlayAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(animation->m_pState->GetStateID()), next,
                                        AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
                                        AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                                        AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
                                }
                            }
                            else if (!animation->m_pState->HasLoop())
                            {
                                animation->m_fBlendOut = 0.0f;
                                PlayAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(animation->m_pState->GetStateID()), next,
                                    AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
                                    AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                                    AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
                            }
                            else
                            {
                                animation->m_fBlendOut = 0.0f;
                                PlayAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(animation->m_pState->GetStateID()), next,
                                    AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, -1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
                                    AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, 0.0f,
                                    AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
                            }
                        }
                    }
                }
                else if (animation->m_pState->IsLoop(animation->m_uiAnimationID))
                {
                    if (!animation->m_pState->HasMultipleEnds())
                    {
                        unsigned int next = animation->m_pState->GetNextAnimation(animation->m_uiAnimationID);
                        if (next)
                        {
                            PlayAnimExplicitInstant(static_cast<OBJECT_ANIM_STATES>(animation->m_pState->GetStateID()), next,
                                AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
                                AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                                AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END, false);
                        }
                    }
                }
            }
            if (animation->m_pMoveNode)
            {
                m_oMoveNodes.Remove(animation->m_pMoveNode);
                m_oFreeMoveNodes.InsertTail(animation->m_pMoveNode);
                m_pMoveNode = 0;
            }
            animations.Remove(animation);
            m_oFreeAnimations.InsertTail(animation);
        }
        else
        {
            ++it;
        }
        numAnimations++;
    }
    return numAnimations;
}

// AAnimatableObjectType: a kind of animatable object and its animation states.
#include "AAnimatableObjectType.h"
#include "TNewDelete.h"
#include "AAnimationState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAnimatableObjectType)

const AAnimationState* AAnimatableObjectType::GetState(OBJECT_ANIM_STATES state) const
{
    return m_apStates[state];
}

AAnimationState* AAnimatableObjectType::GetState(OBJECT_ANIM_STATES state)
{
    if (state >= 50)
        return NULL;
    return const_cast<AAnimationState*>(m_apStates[state]);
}

AAnimatableObjectType::AAnimatableObjectType()
{
    for (int i = 0; i < NUM_STATES; i++)
    {
        m_apStates[i] = 0;
    }
}

OBJECT_ANIM_STATES __stdcall AAnimatableObjectType::FindState(Toshi::TCString& name)
{
    int separator = name.Find('_', 0);
    if (separator >= 0)
    {
        int start = separator + 1;
        if (name.Length() - start > 0)
        {
            int state;
            for (state = 0; state < NUM_STATES; state++)
            {
                if (name.CompareNoCase(ms_apStateNames[state], separator) == 0)
                {
                    break;
                }
            }
            Toshi::TCString animationName(name.GetString(start));
            name = animationName;
            return static_cast<OBJECT_ANIM_STATES>(state);
        }
    }
    return static_cast<OBJECT_ANIM_STATES>(NUM_STATES);
}

bool AAnimatableObjectType::AddAnimation(const Toshi::TCString& name, unsigned int animationID)
{
    int separator = name.Find('_', 0);
    if (separator < 0)
    {
        return false;
    }
    int start = separator + 1;
    int length = name.Length() - start;
    if (length <= 0)
    {
        return false;
    }
    for (int state = 0; state < NUM_STATES; state++)
    {
        if (name.CompareNoCase(ms_apStateNames[state], separator) == 0)
        {
            if (!m_apStates[state])
            {
                m_apStates[state] = new AAnimationState;
                m_apStates[state]->Create(state);
            }
            Toshi::TCString shortName;
            shortName.Copy(name.GetString(0) + separator + 1, length);
            m_apStates[state]->AddAnimation(shortName, animationID);
            return true;
        }
    }
    return false;
}

void AAnimatableObjectType::DumpStates() const
{
    for (int i = 0; i < NUM_STATES; i++)
    {
        if (m_apStates[i])
        {
            Toshi::TWString().Format(L"State %i:\n", i).Print();
            m_apStates[i]->DumpAnimations();
        }
        else
        {
            Toshi::TWString().Format(L"State %i = TNULL\n", i).Print();
        }
    }
}

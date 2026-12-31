// AAnimationState: adding an animation. Apart from the class's other functions (TU-split rule, MATCHING_NOTES).
#include "TNewDelete.h"
#include "AAnimationState.h"

// What follows the first underscore of the name tells what the animation is for: st, lp and ed are the start, the loop and
// the end of a movement, a single character is one of several bodies
void AAnimationState::AddAnimation(const Toshi::TCString& name, unsigned int animationID)
{
    Toshi::TCString suffix("");
    Toshi::TCString animationName;
    int suffixLength;
    int underscore = name.Find('_', 0);
    if (underscore == 0)
    {
        suffixLength = name.Length() - 1;
        suffix.Copy(name.GetString(0) + 1, suffixLength);
        animationName = "0";
        animationName += name;
    }
    else if (underscore > 0)
    {
        suffixLength = name.Length() - underscore - 1;
        suffix.Copy(name.GetString(0) + underscore + 1, suffixLength);
        animationName = static_cast<const char*>(name);
    }
    else
    {
        suffixLength = name.Length();
        suffix = static_cast<const char*>(name);
        animationName = static_cast<const char*>(name);
    }
    if (GetAnimationID(animationName) != 0)
    {
        return;
    }
    AAnimationStateEntry* entry = new AAnimationStateEntry(name);
    entry->m_uiAnimationID = animationID;
    if (suffixLength > 1)
    {
        if (suffix.CompareNoCase("st", -1) == 0)
        {
            entry->SetFlag(FLAG_START, true);
            SetFlag(FLAG_START, true);
        }
        else if (suffix.CompareNoCase("lp", -1) == 0)
        {
            entry->SetFlag(FLAG_LOOP, true);
            SetFlag(FLAG_LOOP, true);
            m_unk18++;
        }
        else if (suffix.CompareNoCase("ed", -1) == 0)
        {
            entry->SetFlag(FLAG_END, true);
            if (HasEnd() == true)
            {
                SetFlag(FLAG_MULTIPLE_ENDS, true);
            }
            SetFlag(FLAG_END, true);
        }
        else
        {
            m_unk18++;
        }
    }
    else
    {
        m_unk18++;
    }
    m_oAnimations.InsertTail(entry);
}

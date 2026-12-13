// APrimComposite: a primitive made of other primitives.
#include "APrimComposite.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APrimComposite)

int APrimComposite::GetChildCount() const
{
    return m_iChildCount;
}

const APrimComposite::Child& APrimComposite::GetChild(int index) const
{
    return m_pChildren[index];
}

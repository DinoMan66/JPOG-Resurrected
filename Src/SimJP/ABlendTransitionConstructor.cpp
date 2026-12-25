// ACameraMove::BlendTransition (SimJP.exe): constructor, and the class derived from it whose
// CreateObject repeats it inline.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

BlendTransition::BlendTransition() : m_pFrom(0), m_pTo(0), m_fStart(0.0f), m_fLength(0.0f)
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(BlendOutTransition)

}

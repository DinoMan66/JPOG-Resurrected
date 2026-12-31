// TGUIStyleState::Clone (it calls the copy constructor out of line, TU-split rule).
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIStyleState.h"

namespace Toshi {

TGUIStyleState* TGUIStyleState::Clone() const
{
    return new TGUIStyleState(*this);
}

} // namespace Toshi

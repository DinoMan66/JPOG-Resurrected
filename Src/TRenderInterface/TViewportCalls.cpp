// TViewport: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TViewport.h"
#include "TScene.h"
#include "TRenderInterface.h"
#include "TRenderContext.h"

namespace Toshi {

TViewport::~TViewport()                                                 // 0x12250
{
    DeleteHandlers();
    if (m_pRenderContext)
    {
        delete m_pRenderContext;
        m_pRenderContext = 0;
    }
}

} // namespace Toshi

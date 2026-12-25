// PGUITRViewportHandler: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TNewDelete.h"

using Toshi::TClass;
using Toshi::TObject;
using Toshi::TPCString;

Toshi::TRenderInterface* PGUITRViewportHandler::GetRenderer()
{
    if (GetViewport())
        return GetViewport()->GetRenderer();
    return 0;
}

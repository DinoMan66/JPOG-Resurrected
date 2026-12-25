// ALoadSaveStateWin (SimJP.exe): selects the text save format.
#include "AStateClasses.h"

extern bool g_84e940;

void __stdcall ALoadSaveStateWin::SaveAsText(bool saveAsText)
{
    g_84e940 = saveAsText;
}

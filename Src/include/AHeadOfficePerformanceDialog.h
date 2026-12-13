// AHeadOfficePerformanceDialog (SimJP.exe): the head office performance page.
#ifndef AHEADOFFICEPERFORMANCEDIALOG_H
#define AHEADOFFICEPERFORMANCEDIALOG_H
#include "TObject.h"

namespace Toshi
{
class TGUIFocusChangeEvent;
}

namespace Toshi
{
class TGUIScreen;
}

using Toshi::TClass;
using Toshi::TObject;

class AHeadOfficePerformanceDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AHeadOfficePerformanceDialog)

protected:
    void SetPanel(int panel);
    virtual void UpdateFields();

protected:
    static bool __stdcall OnFocusChange(AHeadOfficePerformanceDialog*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);
};

#endif

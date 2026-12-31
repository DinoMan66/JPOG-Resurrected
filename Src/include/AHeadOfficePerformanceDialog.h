// AHeadOfficePerformanceDialog (SimJP.exe): the head office performance page.
#ifndef AHEADOFFICEPERFORMANCEDIALOG_H
#define AHEADOFFICEPERFORMANCEDIALOG_H
#include "TObject.h"
#include "AFullScreenDialog.h"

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

class AHeadOfficePerformanceDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AHeadOfficePerformanceDialog)

public:
    AHeadOfficePerformanceDialog();
    virtual ~AHeadOfficePerformanceDialog();
    void RefreshReport();

protected:
    void SetPanel(int panel);
    void UpdateSummaryType();
    virtual void UpdateFields();

protected:
    static bool __stdcall OnFocusChange(AHeadOfficePerformanceDialog*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

private:
    /* 0x68 */ Toshi::TGUIWidget* m_pPagePanel;               // name: string "PagePanel"
    /* 0x6C */ Toshi::TGUIWidget* m_unk6C;
    /* 0x70 */ Toshi::TGUIWidget* m_pReportHeading;     // name: caller (RefreshReport)
    /* 0x74 */ int m_iShownQuarter;                     // name: caller (OnUpdate)
    /* 0x78 */ Toshi::TListener<AHeadOfficePerformanceDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float);
};

#endif

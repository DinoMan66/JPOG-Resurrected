// AFullScreenDialog (SimJP.exe): a dialog that covers the whole screen.
#ifndef AFULLSCREENDIALOG_H
#define AFULLSCREENDIALOG_H
#include "AGameDialog.h"

class AFullScreenDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AFullScreenDialog)

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    AFullScreenDialog(const char* name);
    virtual ~AFullScreenDialog();

protected:
    /* 0x64 */ bool m_bVibrationWasActive;     // name: caller (OnActivate)
};

#endif

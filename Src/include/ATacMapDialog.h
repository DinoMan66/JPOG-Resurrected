// ATacMapDialog (SimJP.exe): the park map dialog.
#ifndef ATACMAPDIALOG_H
#define ATACMAPDIALOG_H
#include "ADialogClasses.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATacMapDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(ATacMapDialog)

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    ATacMapDialog();
    virtual ~ATacMapDialog();

protected:
    virtual void UpdateFields();

private:
};

#endif

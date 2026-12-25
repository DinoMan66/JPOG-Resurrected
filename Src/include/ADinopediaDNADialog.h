// ADinopediaDNADialog (SimJP.exe): a dinopedia page.
#ifndef ADINOPEDIADNADIALOG_H
#define ADINOPEDIADNADIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaDNADialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaDNADialog)

public:
    ADinopediaDNADialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual ~ADinopediaDNADialog();
public:
    virtual void UpdatePage();
};

#endif

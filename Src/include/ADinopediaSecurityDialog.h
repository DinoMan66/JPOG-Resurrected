// ADinopediaSecurityDialog (SimJP.exe): the dinopedia security page.
#ifndef ADINOPEDIASECURITYDIALOG_H
#define ADINOPEDIASECURITYDIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaSecurityDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSecurityDialog)

public:
    ADinopediaSecurityDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaSecurityDialog();
public:
    virtual void UpdatePage();
};

#endif

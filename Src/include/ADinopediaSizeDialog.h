// ADinopediaSizeDialog (SimJP.exe): the dinopedia size page.
#ifndef ADINOPEDIASIZEDIALOG_H
#define ADINOPEDIASIZEDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaSizeDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSizeDialog)

public:
    ADinopediaSizeDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual bool OnDeactivate();

public:
    virtual ~ADinopediaSizeDialog();
public:
    virtual bool OnActivate();
};

#endif

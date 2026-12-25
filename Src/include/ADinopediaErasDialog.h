// ADinopediaErasDialog (SimJP.exe): the dinopedia eras page.
#ifndef ADINOPEDIAERASDIALOG_H
#define ADINOPEDIAERASDIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaErasDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaErasDialog)

public:
    ADinopediaErasDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaErasDialog();
public:
    virtual void UpdatePage();
};

#endif

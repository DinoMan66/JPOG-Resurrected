// ADinopediaCompanionsDialog (SimJP.exe): the dinopedia companions page.
#ifndef ADINOPEDIACOMPANIONSDIALOG_H
#define ADINOPEDIACOMPANIONSDIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaCompanionsDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaCompanionsDialog)

public:
    ADinopediaCompanionsDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaCompanionsDialog();
public:
    virtual void UpdatePage();
};

#endif

// ADinopediaVisitorDialog (SimJP.exe): the dinopedia visitor page.
#ifndef ADINOPEDIAVISITORDIALOG_H
#define ADINOPEDIAVISITORDIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaVisitorDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaVisitorDialog)

public:
    ADinopediaVisitorDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaVisitorDialog();
public:
    virtual void UpdatePage();
};

#endif

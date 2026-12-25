// ADinopediaDietDialog (SimJP.exe): the dinopedia diet page.
#ifndef ADINOPEDIADIETDIALOG_H
#define ADINOPEDIADIETDIALOG_H
#include "ADinopediaTextDialog.h"
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaDietDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaDietDialog)

public:
    ADinopediaDietDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaDietDialog();
public:
    virtual void UpdatePage();
};

#endif

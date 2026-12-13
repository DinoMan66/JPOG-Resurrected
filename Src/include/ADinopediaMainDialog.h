// ADinopediaMainDialog (SimJP.exe): the first page of the dinopedia.
#ifndef ADINOPEDIAMAINDIALOG_H
#define ADINOPEDIAMAINDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaMainDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaMainDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
};

#endif

// ADinopediaTextDialog (SimJP.exe): a dinopedia page of text.
#ifndef ADINOPEDIATEXTDIALOG_H
#define ADINOPEDIATEXTDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaTextDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaTextDialog)

public:
    virtual void HandleDown();
    virtual void HandleUp();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaTextDialog();
};

#endif

// ADinopediaPopularityDialog (SimJP.exe): the dinopedia popularity page.
#ifndef ADINOPEDIAPOPULARITYDIALOG_H
#define ADINOPEDIAPOPULARITYDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaPopularityDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaPopularityDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
    virtual void HandleDown();
    virtual void HandleUp();
};

#endif

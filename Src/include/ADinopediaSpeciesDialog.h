// ADinopediaSpeciesDialog (SimJP.exe): a dinopedia page.
#ifndef ADINOPEDIASPECIESDIALOG_H
#define ADINOPEDIASPECIESDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaSpeciesDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSpeciesDialog)

public:
    ADinopediaSpeciesDialog();
    virtual ~ADinopediaSpeciesDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
    virtual bool OnUpdate(float deltaTime);

public:
    virtual bool OnDeactivate();

private:
    /* 0x74 */ Toshi::TGUIWidget* m_pIcon;                      // name: string "Icon1"
public:
    virtual bool OnActivate();
};

#endif

// ADinopediaMainDialog (SimJP.exe): the first page of the dinopedia.
#ifndef ADINOPEDIAMAINDIALOG_H
#define ADINOPEDIAMAINDIALOG_H
#include "ADinopediaDialog.h"

class PGUIPushButton;

namespace Toshi
{
class TGUIActionEvent;
}

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaMainDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaMainDialog)

public:
    ADinopediaMainDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

    virtual ~ADinopediaMainDialog();
    static bool __stdcall OnBasicsAction(ADinopediaMainDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnSpeciesAction(ADinopediaMainDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnDiseaseAction(ADinopediaMainDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnManagementAction(ADinopediaMainDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    /* 0x74 */ Toshi::TListener<ADinopediaMainDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oBasicsListener;
    /* 0x88 */ Toshi::TListener<ADinopediaMainDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oSpeciesListener;
    /* 0x9C */ Toshi::TListener<ADinopediaMainDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oDiseaseListener;
    /* 0xB0 */ Toshi::TListener<ADinopediaMainDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oManagementListener;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

#endif

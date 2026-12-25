// ADinopediaTextDialog (SimJP.exe): a dinopedia page of text.
#ifndef ADINOPEDIATEXTDIALOG_H
#define ADINOPEDIATEXTDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class PGUIPushButton;
namespace Toshi
{
class TGUIActionEvent;
class TGUITextureSection;
}

class ADinopediaTextDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaTextDialog)

public:
    ADinopediaTextDialog();
    ADinopediaTextDialog(const char* name);

public:
    virtual void HandleDown();
    virtual void HandleUp();
    static bool __stdcall OnScrollDown(ADinopediaTextDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnScrollUp(ADinopediaTextDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaTextDialog();

protected:
    /* 0x74 */ Toshi::TListener<ADinopediaTextDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollUpListener;
    /* 0x88 */ Toshi::TListener<ADinopediaTextDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollDownListener;
    /* 0x9C */ Toshi::TGUIWidget* m_pHeading;                   // names: string (the names of the widgets)
    /* 0xA0 */ Toshi::TGUIWidget* m_pTextHeading;
    /* 0xA4 */ Toshi::TGUIWidget* m_pText;
    /* 0xA8 */ Toshi::TGUIWidget* m_apIcons[2];
    /* 0xB0 */ Toshi::TGUIWidget* m_pScrollUp;
    /* 0xB4 */ Toshi::TGUIWidget* m_pScrollDown;
    /* 0xB8 */ Toshi::TGUITextureSection* m_apPictures[2];
    /* 0xC0 */ int m_iPage;
    /* 0xC4 */ int m_iNumPages;

public:
    virtual void NextPage();

public:
    virtual void PrevPage();

public:
    virtual void UpdatePage();
};

#endif

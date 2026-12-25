// ADinopediaPopularityDialog (SimJP.exe): the dinopedia popularity page.
#ifndef ADINOPEDIAPOPULARITYDIALOG_H
#define ADINOPEDIAPOPULARITYDIALOG_H
#include "ADinopediaDialog.h"

using Toshi::TClass;
using Toshi::TObject;

class PGUIPushButton;
namespace Toshi { class TGUIActionEvent; }

class ADinopediaPopularityDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaPopularityDialog)

public:
    virtual ~ADinopediaPopularityDialog();

public:
    ADinopediaPopularityDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
    virtual void HandleDown();
    virtual void HandleUp();
    static bool __stdcall OnScrollDown(ADinopediaPopularityDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnScrollUp(ADinopediaPopularityDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    /* 0x74 */ Toshi::TListener<ADinopediaPopularityDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollUpListener;
    /* 0x88 */ Toshi::TListener<ADinopediaPopularityDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollDownListener;
    /* 0x9C */ Toshi::TGUIWidget* m_unk9C;
    /* 0xA0 */ Toshi::TGUIWidget* m_unkA0;
    /* 0xA4 */ Toshi::TGUIWidget* m_unkA4;
    /* 0xA8 */ Toshi::TGUIWidget* m_unkA8;
    /* 0xAC */ Toshi::TGUIWidget* m_unkAC;
    /* 0xB0 */ int m_unkB0;
    /* 0xB4 */ int m_unkB4;
    /* 0xB8 */ int m_unkB8;
    /* 0xBC */ int m_unkBC;
    /* 0xC0 */ Toshi::TGUIWidget* m_unkC0;
    /* 0xC4 */ Toshi::TGUIWidget* m_unkC4;
    /* 0xC8 */ Toshi::TGUIWidget* m_unkC8;
    /* 0xCC */ Toshi::TGUIWidget* m_unkCC;
    /* 0xD0 */ Toshi::TGUIWidget* m_unkD0;
    /* 0xD4 */ Toshi::TGUIWidget* m_unkD4;
    /* 0xD8 */ Toshi::TGUIWidget* m_unkD8;
    /* 0xDC */ Toshi::TGUIWidget* m_unkDC;
    /* 0xE0 */ Toshi::TGUIWidget* m_unkE0;
    /* 0xE4 */ Toshi::TGUIWidget* m_unkE4;
    /* 0xE8 */ Toshi::TGUIWidget* m_unkE8;
    /* 0xEC */ Toshi::TGUIWidget* m_unkEC;
    /* 0xF0 */ unsigned char m_unkF0[0x4];
    /* 0xF4 */ Toshi::TGUIWidget* m_unkF4;
    /* 0xF8 */ Toshi::TGUIWidget* m_unkF8;
    /* 0xFC */ Toshi::TGUIWidget* m_unkFC;
    /* 0x100 */ Toshi::TGUIWidget* m_unk100;
    /* 0x104 */ Toshi::TGUIWidget* m_unk104;
    /* 0x108 */ Toshi::TGUITextureSection* m_apRotationTextures[25];     // name: caller (OnActivate indexes them with s_aRotationLoop)
    /* 0x16C */ int m_iPage;          // names: caller (NextPage, PrevPage)
    /* 0x170 */ int m_iNumPages;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void NextPage();

public:
    virtual void PrevPage();

public:
    virtual void UpdatePage();

private:
    static float s_fRoationCount;
    static int s_iCurCarn;
    static int s_iCurHerb;

public:
    static const int s_aRotationLoop[][2][7];
};

#endif

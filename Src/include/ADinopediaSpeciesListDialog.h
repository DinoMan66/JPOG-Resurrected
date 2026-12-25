// ADinopediaSpeciesListDialog (SimJP.exe): the dinopedia page that lists the species.
#ifndef ADINOPEDIASPECIESLISTDIALOG_H
#define ADINOPEDIASPECIESLISTDIALOG_H
#include "ADinopediaDialog.h"
#include "PGUIItemData.h"
class PGUIPushButton;
class PGUIListBox;
namespace Toshi { class PGUIItemChangeEvent; }

namespace Toshi
{
class TClass;
}

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
    class TGUITextureSection;
}

class ADinopediaSpeciesListDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSpeciesListDialog)

public:
    ADinopediaSpeciesListDialog();

public:
    struct ADinoNotes
    {
        unsigned char m_unk00[0x2C];
    };


    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
    static void SetCurrentNotes(int species);
    static void UnloadNotes();
    static void __stdcall LoadNotes();
    static const ADinoNotes& GetCurrentNotes();
    static Toshi::TGUITextureSection* GetCurrentTexture();

private:
    // An entry of the list; the class is not exported. name: guess
    class ItemListData : public PGUIItemData
    {
    public:
        /* 0x18 */ int m_iSlot;             // name: caller (OnRowChange compares it with s_iCurSlot)
    };

    static int s_iCurNotes;
    static int s_iCurPos;
    static int s_iCurType;
    static int s_iCurSlot;
    static const int s_aDinoTypes[][10];
    static int s_iLoadCount;
    static int __stdcall LoadDinoNotes(const char* fileName);
    static ADinoNotes s_aDinoNotes[];
    static Toshi::TGUITextureSection* s_aDinoTextures[];

public:
    virtual Toshi::TClass const& GetNextDialog() const;

private:
    /* 0x74 */ unsigned char m_unk74[0x28];
    /* 0x9C */ ADinopediaSpeciesListDialog* m_unk9C;
    /* 0xA0 */ unsigned char m_unkA0[0x4];
    /* 0xA4 */ ADinopediaSpeciesListDialog* m_unkA4;
    /* 0xA8 */ int m_unkA8;
    /* 0xAC */ unsigned char m_unkAC[0x28];
    enum
    {
        NUM_ENTRIES = 4                                     // name: caller (OnScrollLeft)
    };

    static int s_iCurHighlight;

    /* 0xD4 */ PGUIButton* m_apDinoButtons[NUM_ENTRIES];    // names: caller (OnDinoSelect)
    /* 0xE4 */ Toshi::TGUIWidget* m_apDinoWidgets[NUM_ENTRIES];
    /* 0xF4 */ Toshi::TGUIWidget* m_apEntries[NUM_ENTRIES];    // name: caller (OnScrollLeft highlights one of them)
    /* 0x104 */ int m_unk104;
    /* 0x108 */ int m_unk108;
    /* 0x10C */ int m_unk10C;
    /* 0x110 */ int m_unk110;
    /* 0x114 */ int m_unk114;
    /* 0x118 */ int m_unk118;
    /* 0x11C */ int m_unk11C;
    /* 0x120 */ Toshi::TGUIWidget* m_pScrollLeft;        // names: caller (HandleLeft and HandleRight show and hide them)
    /* 0x124 */ Toshi::TGUIWidget* m_pScrollRight;
    /* 0x128 */ bool m_bUnk128;                             // the pictures and not the list have the focus
    /* 0x129 */ unsigned char m_unk129[0x3]; // not recovered yet
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual void HandleUp();

public:
    virtual void HandleDown();

public:
    virtual void HandleLeft();

public:
    virtual void HandleRight();

public:
    static bool __stdcall OnScrollLeft(ADinopediaSpeciesListDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnScrollRight(ADinopediaSpeciesListDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);

public:
    static bool __stdcall OnMoreAction(ADinopediaSpeciesListDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

public:
    static bool __stdcall OnRowChange(ADinopediaSpeciesListDialog* dialog, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event);

private:
public:
    static bool __stdcall OnDinoSelect(ADinopediaSpeciesListDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);
private:
    void UpdateDinos(bool);
};

#endif

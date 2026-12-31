// ADinopediaSpeciesListDialog (SimJP.exe): the dinopedia page that lists the species.
#ifndef ADINOPEDIASPECIESLISTDIALOG_H
#define ADINOPEDIASPECIESLISTDIALOG_H
#include "ADinopediaDialog.h"
#include "PGUIItemData.h"
#include "TListenerList.h"
class PGUIButton;
class PGUIPushButton;
class PGUIListBox;
namespace Toshi { class PGUIItemChangeEvent; class TGUIActionEvent; }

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
    friend class ADinopediaSpeciesDialog;       // shows the notes
    friend class ADinopediaState;       // its constructor sets the notes to show

    TOSHI_DECLARE_CLASS(ADinopediaSpeciesListDialog)

public:
    ADinopediaSpeciesListDialog();
    virtual ~ADinopediaSpeciesListDialog();

public:
    // What the dinopedia shows for a species; the names are those of the properties in the file (LoadDinoNotes)
    struct ADinoNotes
    {
        ADinoNotes() : m_cPopularity(0), m_cLength(0) {}

        /* 0x00 */ char m_cPopularity;
        /* 0x01 */ char m_cLength;
        /* 0x04 */ Toshi::TPCString m_oName;
        /* 0x08 */ Toshi::TLString m_oEra;
        /* 0x0C */ Toshi::TLString m_oDiet;
        /* 0x10 */ Toshi::TLString m_oDigs1;
        /* 0x14 */ Toshi::TLString m_oDigs2;
        /* 0x18 */ Toshi::TLString m_oRarity;
        /* 0x1C */ Toshi::TLString m_oPrey;
        /* 0x20 */ Toshi::TLString m_oSecurity;
        /* 0x24 */ Toshi::TLString m_oFacts;
        /* 0x28 */ Toshi::TLString m_oMeaning;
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
        ItemListData(const PPropertyValue& value, int slot) : PGUIItemData(value, 5), m_iSlot(slot) {}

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
    // names: caller (OnActivate)
    /* 0x74 */ Toshi::TListener<ADinopediaSpeciesListDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollLeftListener;
    /* 0x88 */ Toshi::TListener<ADinopediaSpeciesListDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oScrollRightListener;
    /* 0x9C */ Toshi::TListenerList<ADinopediaSpeciesListDialog, PGUIButton, Toshi::TGUIActionEvent> m_oDinoListeners;
    /* 0xAC */ Toshi::TListener<ADinopediaSpeciesListDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oMoreListener;
    /* 0xC0 */ Toshi::TListener<ADinopediaSpeciesListDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oRowChangeListener;
    enum
    {
        NUM_ENTRIES = 4                                     // name: caller (OnScrollLeft)
    };

    static int s_iCurHighlight;

    /* 0xD4 */ PGUIButton* m_apDinoButtons[NUM_ENTRIES];    // names: caller (OnDinoSelect)
    /* 0xE4 */ Toshi::TGUIWidget* m_apDinoWidgets[NUM_ENTRIES];
    /* 0xF4 */ Toshi::TGUIWidget* m_apEntries[NUM_ENTRIES];    // name: caller (OnScrollLeft highlights one of them)
    // names: strings (the constructor looks the widgets up by name)
    /* 0x104 */ Toshi::TGUIWidget* m_pDinoName;
    /* 0x108 */ Toshi::TGUIWidget* m_pDinoPop;
    /* 0x10C */ Toshi::TGUIWidget* m_pDinoDNA;
    /* 0x110 */ Toshi::TGUIWidget* m_pDigs1;
    /* 0x114 */ Toshi::TGUIWidget* m_pDigs2;
    /* 0x118 */ PGUIListBox* m_pListBox;                 // name: caller (OnActivate)
    /* 0x11C */ Toshi::TGUIWidget* m_pDinoPanel;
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

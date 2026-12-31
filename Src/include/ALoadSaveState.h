// ALoadSaveState (SimJP.exe): the load and save screen.
#ifndef ALOADSAVESTATE_H
#define ALOADSAVESTATE_H
#include "ARootState.h"
#include "TLString.h"
#include "TObject.h"
#include "TSortedArray.h"

namespace Toshi
{
class TLString;
}

class PGUIDialog;
class PGUIListBox;
class PGUISliderBar;
namespace Toshi
{
class TGUIWidget;
}

using Toshi::TClass;
using Toshi::TObject;

class PGUIItemData;

class ALoadSaveState : public ARootState
{
    TOSHI_DECLARE_CLASS(ALoadSaveState)

public:
    virtual ~ALoadSaveState();

public:
    ALoadSaveState();
    ALoadSaveState(unsigned int mode);
    static ALoadSaveState* __stdcall CreateState(unsigned int mode);
    virtual void OnActivate();
    virtual void OnDeactivate();

protected:
    virtual void DisplayPopup(Toshi::TLString& title, Toshi::TLString text, AGUICommands::eSimJPCommandEnum command1,
                              AGUICommands::eSimJPCommandEnum command2, AGUICommands::eSimJPCommandEnum command3,
                              AGUICommands::eSimJPCommandEnum command4, bool unk1, bool unk2);
    virtual void RemovePopup(bool unk);
    virtual int RefreshGameList();
    virtual void UpdateInfoPanel(const Toshi::TLString& text);
    virtual void FillGameList();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void ClearMode(unsigned int mode)
    {
        m_uiMode &= ~mode;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetMode(unsigned int mode)
    {
        m_uiMode |= mode;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetMode()
    {
        return m_uiMode;
    }

private:
protected:
    // One save file in the list
    struct ASaveHeader
    {
        Toshi::TLString GetName() const { return m_oName; }     // name: guess

        ASaveHeader()
            : m_unk00(false), m_unk01(false), m_pItem(0), m_unk10(0), m_iGameYear(0), m_iGameMonth(0), m_iPlayerMoney(0), m_unk20(0),
              m_fParkRating(0.0f), m_unk28(0), m_uiDate(0)
        {
        }

        /* 0x00 */ bool m_unk00;
        /* 0x01 */ bool m_unk01;
        /* 0x04 */ Toshi::TLString m_oName;             // name: caller (UpdateHeaderInfo)
        /* 0x08 */ Toshi::TLString m_oSaveType;         // name: caller (UpdateHeaderInfo)
        /* 0x0C */ PGUIItemData* m_pItem;               // name: caller (ALoadSaveStateWin::DeleteGame removes it from the list)
        /* 0x10 */ int m_unk10;
        /* 0x14 */ int m_iGameYear;                     // name: caller (UpdateHeaderInfo)
        /* 0x18 */ int m_iGameMonth;                    // name: caller (UpdateHeaderInfo)
        /* 0x1C */ int m_iPlayerMoney;                  // name: caller (UpdateHeaderInfo)
        /* 0x20 */ int m_unk20;
        /* 0x24 */ float m_fParkRating;                 // name: caller (UpdateHeaderInfo)
        /* 0x28 */ int m_unk28;                         // FillGameList hands it to the list item
        /* 0x2C */ int m_unk2C;
        /* 0x30 */ unsigned __int64 m_uiDate;           // name: caller (RefreshGameList stores the date of the file)
    };
    // The newest save game comes first
    struct ASaveSortFunctor
    {
        static int Compare(ASaveHeader* const& a, ASaveHeader* const& b)
        {
            if (a->m_uiDate < b->m_uiDate)
            {
                return 1;
            }
            if (a->m_uiDate > b->m_uiDate)
            {
                return -1;
            }
            return 0;
        }
    };

    ASaveHeader* FindSaveHeader(const Toshi::TLString& name);
    bool DeleteSaveHeader(const Toshi::TLString& name);

    static Toshi::TSortedArray<ASaveHeader*, ASaveSortFunctor> s_oSaveHeaders;
    static PGUISliderBar* s_pProgress;
    static float s_fProgress;
    static float s_fLastUpdate;
    static int s_iSaveSize;

    /* 0x48 */ PGUIDialog* m_pDialog;                   // name: caller (OnInsertion)
    /* 0x4C */ AGameDialog* m_pProgressDialog;        // name: caller (RemovePopup)
    /* 0x50 */ PGUIListBox* m_pGameList;                // name: caller (OnRemoval)
    /* 0x54 */ Toshi::TGUIWidget* m_pSelectButton;      // name: guess
    /* 0x58 */ Toshi::TGUIWidget* m_pSizeLabel;         // name: guess (cleared by ~ALoadSaveStateWin)
    /* 0x5C */ Toshi::TGUIWidget* m_pTimeLabel;         // name: guess
    /* 0x60 */ Toshi::TGUIWidget* m_unk60;
    /* 0x64 */ Toshi::TGUIWidget* m_unk64;
    /* 0x68 */ Toshi::TGUIWidget* m_pLabel68;
    /* 0x6C */ Toshi::TGUIWidget* m_pLabel6C;
    /* 0x70 */ Toshi::TLString m_oText;
    /* 0x74 */ int m_unk74;
    /* 0x78 */ int m_unk78;
    /* 0x7C */ int m_unk7C;
    /* 0x80 */ float m_unk80;
    /* 0x84 */ float m_unk84;
    /* 0x88 */ unsigned int m_uiMode;

public:
    static void __stdcall StartProgress(float size);
    static void __stdcall UpdateProgress(float amount);
    static void __stdcall FinishProgress();
    virtual void OnRemoval();
public:
    virtual void OnInsertion();

protected:
    Toshi::TWString CreateSaveName();
};

#endif

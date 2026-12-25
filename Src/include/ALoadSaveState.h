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

class ALoadSaveState : public ARootState
{
    TOSHI_DECLARE_CLASS(ALoadSaveState)

public:
    virtual ~ALoadSaveState();

public:
    ALoadSaveState();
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

        /* 0x00 */ int m_unk00;
        /* 0x04 */ Toshi::TLString m_oName;             // name: caller (UpdateHeaderInfo)
        /* 0x08 */ Toshi::TLString m_oSaveType;         // name: caller (UpdateHeaderInfo)
        /* 0x0C */ int m_unk0C[2];
        /* 0x14 */ int m_iGameYear;                     // name: caller (UpdateHeaderInfo)
        /* 0x18 */ int m_iGameMonth;                    // name: caller (UpdateHeaderInfo)
        /* 0x1C */ int m_iPlayerMoney;                  // name: caller (UpdateHeaderInfo)
        /* 0x20 */ int m_unk20;
        /* 0x24 */ float m_fParkRating;                 // name: caller (UpdateHeaderInfo)
    };
    struct ASaveSortFunctor;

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
    /* 0x60 */ unsigned char m_unk60[0x8];
    /* 0x68 */ Toshi::TGUIWidget* m_pLabel68;
    /* 0x6C */ Toshi::TGUIWidget* m_pLabel6C;
    /* 0x70 */ Toshi::TLString m_oText;
    /* 0x74 */ unsigned char m_unk74[0x14];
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

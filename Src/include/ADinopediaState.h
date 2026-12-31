// ADinopediaState (SimJP.exe): the state that shows the dinopedia.
#ifndef ADINOPEDIASTATE_H
#define ADINOPEDIASTATE_H
#include "AModalDialogState.h"
#include "TMap.h"
#include "TPString.h"
#include "TObject.h"

class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(ADinopediaState)

public:
    ADinopediaState();
    ADinopediaState(const Toshi::TClass* dialogClass);
    ADinopediaState(const Toshi::TClass* dialogClass, const Toshi::TLString& page);

public:
    virtual bool ParentAllowed(ARootState& parent);
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~ADinopediaState();

private:
    void SetHUDCommands(int type);
    void CreateContextPages();

    // A page of the dinopedia and the text that names it (34 entries).  member names: guess
    struct AContextData
    {
        int m_iTextID;
        int m_iPage;
    };

    static Toshi::TMap<Toshi::TPWString, int, Toshi::TComparator<Toshi::TPWString> > s_oContextPages;
    static AContextData s_aContextData[];

    /* 0x4C */ int m_iPage;                      // name: caller (OnActivate turns so many pages)
    /* 0x50 */ bool m_unk50;
    /* 0x51 */ unsigned char m_unk51[3];
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();
};

#endif

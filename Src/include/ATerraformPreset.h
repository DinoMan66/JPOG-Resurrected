// ATerraformPreset (SimJP.exe): a ready made terrain shape.
#ifndef ATERRAFORMPRESET_H
#define ATERRAFORMPRESET_H
#include "AScrollingState.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATerraformPreset : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ATerraformPreset)

public:
    virtual ~ATerraformPreset();
    virtual void Render();

public:
    virtual void OnDeactivate();
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

private:
    /* 0x60 */ unsigned char m_unk60[0x4C];
    /* 0xAC */ int m_iCost;                 // names: caller (PayForTerraForm); negative while the site is not allowed
    /* 0xB0 */ float m_fHintTime;
    /* 0xB4 */ Toshi::TGUIWidget* m_unkB4;  // type: guess (four objects, only deleted with the state)
    /* 0xB8 */ Toshi::TGUIWidget* m_unkB8;
    /* 0xBC */ Toshi::TGUIWidget* m_unkBC;
    /* 0xC0 */ Toshi::TGUIWidget* m_unkC0;
    /* 0xC4 */ float m_unkC4;
    /* 0xC8 */ float m_unkC8;

private:
    bool PayForTerraForm();
};

#endif

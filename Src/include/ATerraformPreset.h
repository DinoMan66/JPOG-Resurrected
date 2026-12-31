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
    // names: caller (AGameMenuState::DoMenuCommand)
    enum TERRAFORM_TYPE
    {
        TERRAFORM_LAKE,
        TERRAFORM_MOUNTAIN,
        TERRAFORM_HILL,
        TERRAFORM_FLATTEN
    };

    ATerraformPreset(TERRAFORM_TYPE type);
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
    /* 0x60 */ unsigned char m_unk60[0x14];
    /* 0x74 */ Toshi::TVector3 m_oStartPoint;      // names: caller (GetEndPoint keeps the end away from it)
    /* 0x80 */ Toshi::TVector3 m_oEndPoint;
    /* 0x8C */ unsigned char m_unk8C[0x20];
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

private:
    void GetEndPoint();
};

#endif

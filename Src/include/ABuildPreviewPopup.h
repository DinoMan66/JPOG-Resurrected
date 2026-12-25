// ABuildPreviewPopup (SimJP.exe): the popup shown while a building is being placed. Base classes are not declared yet, so the
// leading padding also covers their members.
#ifndef ABUILDPREVIEWPOPUP_H
#define ABUILDPREVIEWPOPUP_H
#include "AGameDialog.h"
#include "TObject.h"

namespace Toshi
{
class TGUIWidget;
}

using Toshi::TClass;
using Toshi::TObject;

class ABuildPreviewPopup : public AGameDialog
{
    TOSHI_DECLARE_CLASS(ABuildPreviewPopup)

public:
    virtual ~ABuildPreviewPopup();

public:
    ABuildPreviewPopup();
    ABuildPreviewPopup(const char* name);
    void Initialise();

public:
    Toshi::TGUIWidget* GetFootprint();
    Toshi::TGUIWidget* GetHelpLabel();
    Toshi::TGUIWidget* GetCountLabel();
    Toshi::TGUIWidget* GetCostLabel();
    Toshi::TGUIWidget* GetNameLabel();

private:
    /* 0x64 */ unsigned char m_unk64[0x4];
    /* 0x68 */ Toshi::TGUIWidget* m_pNameLabel;
    /* 0x6C */ Toshi::TGUIWidget* m_pCostLabel;
    /* 0x70 */ Toshi::TGUIWidget* m_pCountLabel;
    /* 0x74 */ Toshi::TGUIWidget* m_pHelpLabel;
    /* 0x78 */ Toshi::TGUIWidget* m_pFootprint;
    /* 0x7C */ unsigned char m_unk7C[0x4];
    /* 0x80 */ class AGUIRenderModel* m_pPreviewRenderer;

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    AGUIRenderModel* GetPreviewRenderer();
};

#endif

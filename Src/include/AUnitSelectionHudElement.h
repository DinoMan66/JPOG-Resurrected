// AUnitSelectionHudElement (SimJP.exe): the heads-up display of the selected unit.
#ifndef AUNITSELECTIONHUDELEMENT_H
#define AUNITSELECTIONHUDELEMENT_H
#include "AHudElement.h"
#include "AUnitSelection.h"
#include "TObject.h"
#include "TViewport.h"

#include "TGUIRectangle.h"

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TGUIDisplayContext;
class TGUIFont;
class TGUIScreen;
class TGUIScreenPaintEvent;
class TGUITextureSection;
}

class __declspec(dllexport) AUnitSelectionHudElement : public AHudElement
{
    TOSHI_DECLARE_CLASS(AUnitSelectionHudElement)

public:
    // A unit with a mark around it.
    class SelectedItem
    {
    public:
        SelectedItem& operator=(const SelectedItem& other)
        {
            if (this != &other)
            {
                m_iType = other.m_iType;
                m_oUnit = other.m_oUnit;
                m_oColour = other.m_oColour;
                m_sText = static_cast<const char*>(other.m_sText);
            }
            return *this;
        }

        /* 0x00 */ int m_iType;                         // 1: a box (OnGuiPaint)
        /* 0x04 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
        /* 0x08 */ Toshi::TGUIColour m_oColour;
        /* 0x0C */ Toshi::TCString m_sText;
    };

    AUnitSelectionHudElement();
    virtual ~AUnitSelectionHudElement();
    void ResetSelection();
    SelectedItem* AddBoxSelectionUnit(const Toshi::TManagedPtr<AUnitProxy>& unit, const Toshi::TGUIColour& colour, const Toshi::TCString& text = m_scoEmpty);
    void DrawSelectionBoxItem(const SelectedItem& item, Toshi::TGUIDisplayContext& context);
    static bool __stdcall OnUnitSelection(AUnitSelectionHudElement* element, AUnitSelection* selection, AUnitSelection::UnitSelectionEvent* event);

public:
    virtual void SetSize(int width, int height);
    virtual void SetPosition(int x, int y);
    virtual int GetHeight() const;
    virtual int GetWidth() const;

public:
    virtual void GetPosition(int& x, int& y) const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;

protected:
private:
    static bool __stdcall OnWorldRender(AUnitSelectionHudElement* element, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);
protected:
    virtual bool OnWorldRender(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);

public:
    /* 0x14 */ Toshi::TArray<SelectedItem> m_oSelectedItems;
    /* 0x24 */ Toshi::TGUITextureSection* m_apCorners[4];       // top left, top right, bottom left, bottom right
    /* 0x34 */ Toshi::TGUIFont* m_pFont;
    /* 0x38 */ Toshi::TListener<AUnitSelectionHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent> m_oUnitSelectionListener;
    Toshi::TListener<AUnitSelectionHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& GetUnitSelectionListener()
    {
        return m_oUnitSelectionListener;
    }

private:
    static bool __stdcall OnGuiPaintHandler(AUnitSelectionHudElement* element, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);

    static const Toshi::TCString m_scoEmpty;

    /* 0x4C */ Toshi::TListener<AUnitSelectionHudElement, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;
    /* 0x60 */ Toshi::TListener<AUnitSelectionHudElement, Toshi::TViewport, Toshi::TViewport::RenderEvent> m_oRenderListener;

protected:
    virtual bool OnGuiPaint(Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);
    virtual void OnChangeVisibility(bool visible);

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

public:
    virtual bool Init();
};

#endif

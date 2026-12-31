// Toshi::TGUIComponentCache (TGuiInterface.dll): what the components of a style have worked out for one widget: the
// bounding box they were laid out for and, per component, a block of data that only the component understands.
#ifndef TGUICOMPONENTCACHE_H
#define TGUICOMPONENTCACHE_H
#include "TGUIWidget.h"
#include "TGUIAPI.h"
#include "TDList.h"
#include "TGUIRectangle.h"

namespace Toshi {

class TGUIComponent;

class TGUI_API TGUIComponentCache
{
public:
    TGUIComponentCache();
    TGUIComponentCache(const TGUIComponentCache& other);
    ~TGUIComponentCache();
    TGUIComponentCache& operator=(const TGUIComponentCache& other);

    const TGUIRectangle& GetBBox() const;
    TGUIRectangle& ModifyBBox(const TGUIComponent* component);
    void SetBBox(const TGUIRectangle& box, const TGUIComponent* component);

    void* GetData(const TGUIComponent* component) const;
    void SetData(const TGUIComponent* component, void* data);
    void Invalidate();

    // The box itself, for changes that need the component's data worked out again.  name: guess
    TGUIRectangle& ModifyBBox()
    {
        Invalidate();
        return m_oBBox;
    }

protected:
    class Data : public TDList<Data>::TNode
    {
    public:
        Data() : m_pComponent(0), m_pData(0) {}

        /* 0x08 */ const TGUIComponent* m_pComponent;
        /* 0x0C */ void* m_pData;
    };

    Data* FindData(const TGUIComponent* component) const;

private:
    friend class TGUIStyle;      // Paint and HitTest shrink a copy of the box
    friend class TGUITextComponent;     // Paint passes the box on
    friend class TGUIWidget;     // TGUIWidget::SetComponentBBox and GetComponentBBox use the box directly

    TGUIRectangle m_oBBox;      // +0x00
    TDList<Data> m_oData;       // +0x10
};

inline const TGUIRectangle& TGUIWidget::GetComponentBBox(int component) const
{
    return m_pComponentCaches[component].m_oBBox;
}

} // namespace Toshi
#endif

// AGUIRenderObject (SimJP.exe): a widget that renders a 3D scene.
#ifndef AGUIRENDEROBJECT_H
#define AGUIRENDEROBJECT_H
#include "AGUIWidgetDecls.h"
#include "TObject.h"

namespace Toshi
{
class TScene;
class TViewport;
class TCameraObject;
class TLightingNode;
}

using Toshi::TClass;
using Toshi::TObject;

class AGUIRenderObject : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUIRenderObject)

public:
    bool IsViewportVisible() const;
    Toshi::TLightingNode* GetLight(int index);
    Toshi::TCameraObject& GetCamera();
    Toshi::TViewport* GetViewport();
    Toshi::TScene* GetScene();
    void SetViewportVisible(bool visible);

private:
    /* 0x04 */ unsigned char m_unk04[0x80];
    /* 0x84 */ bool m_bPacked;
    /* 0x85 */ unsigned char m_unk85[0x13];
    /* 0x98 */ Toshi::TScene* m_pScene;
    /* 0x9C */ Toshi::TViewport* m_pViewport;
    /* 0xA0 */ Toshi::TCameraObject* m_pCamera;
    /* 0xA4 */ unsigned char m_unkA4[0xC];
    /* 0xB0 */ Toshi::TLightingNode** m_ppLights;
    /* 0xB4 */ unsigned char m_unkB4[0x4];
    /* 0xB8 */ bool m_bViewportVisible;

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual void Pack();
};

#endif

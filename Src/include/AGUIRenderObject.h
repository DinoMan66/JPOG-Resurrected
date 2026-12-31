// AGUIRenderObject (SimJP.exe): a widget that renders a 3D scene.
#ifndef AGUIRENDEROBJECT_H
#define AGUIRENDEROBJECT_H
#include "TPriList.h"
#include "TArray.h"
#include "TGUIWidget.h"

namespace Toshi
{
class TScene;
class TViewport;
class TCameraObject;
class TLightingNode;
class TTransformObject;
class TGUIRectangle;
class TVector3;
class TQuaternion;
class TCString;
}

class AAnimatableObject;

using Toshi::TClass;
using Toshi::TObject;

class AGUIRenderObject : public Toshi::TGUIWidget, public Toshi::TPriList<AGUIRenderObject>::TNode
{
    TOSHI_DECLARE_CLASS(AGUIRenderObject)

public:
    AGUIRenderObject();
    virtual ~AGUIRenderObject();
    void SetViewRectangle(const Toshi::TGUIRectangle& rectangle);
    AAnimatableObject* InsertAnimatable(int index, const char* name, const Toshi::TVector3& position, const Toshi::TQuaternion& facing, const char* animation, const Toshi::TCString* skin);
    AAnimatableObject* InsertAnimatable(const char* name, const Toshi::TVector3& position, const Toshi::TQuaternion& facing, const char* animation, const Toshi::TCString* skin);
    void Clear();
    int AddLight(const Toshi::TVector3& colour);
    int AddLight(const Toshi::TVector3& colour, const Toshi::TVector3& direction);
    void ForceModelUpdate();

protected:
    AGUIRenderObject(const AGUIRenderObject& other);

public:
    virtual AGUIRenderObject* Clone() const;

public:
    __declspec(dllexport) bool IsViewportVisible() const
    {
        return m_bViewportVisible;
    }
    __declspec(dllexport) Toshi::TLightingNode* GetLight(int index)
    {
        return m_apLights[index];
    }
    __declspec(dllexport) Toshi::TCameraObject& GetCamera()
    {
        return *m_pCamera;
    }
    __declspec(dllexport) Toshi::TViewport* GetViewport()
    {
        return m_pViewport;
    }
    __declspec(dllexport) Toshi::TScene* GetScene()
    {
        return m_pScene;
    }
    void SetViewportVisible(bool visible);

private:
    /* 0x98 */ Toshi::TScene* m_pScene;
    /* 0x9C */ Toshi::TViewport* m_pViewport;

protected:
    /* 0xA0 */ Toshi::TCameraObject* m_pCamera;

private:
    /* 0xA4 */ Toshi::TArray<Toshi::TLightingNode*> m_apLights;

protected:
    /* 0xB4 */ Toshi::TTransformObject* m_pTransform;  // name: caller (AGUIRenderModel::SetModelAngle)

private:
    /* 0xB8 */ bool m_bViewportVisible;

public:
    __declspec(dllexport) static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo()
    {
        return ms_widget_info;
    }

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual void Pack();
    virtual void Layout(short width, short height);

private:
    /* 0xBC */ Toshi::TArray<AAnimatableObject*> m_oAnimatables;  // name: caller (OnUpdate, ForceModelUpdate)
public:
    virtual bool OnPaint(Toshi::TGUIDisplayContext *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnRender(float);
};

#endif

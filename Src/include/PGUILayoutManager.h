// Toshi::PGUILayoutManager (PGUICore.dll): common base of PGUICore's layout managers that adds padding, fill and
// same-size flags to TGUILayoutManager. Only the property accessors are written so far.
#ifndef PGUILAYOUTMANAGER_H
#define PGUILAYOUTMANAGER_H
#include "PGUIAPI.h"
#include "TGUILayoutManager.h"

class PPropertyValue;

namespace Toshi {

class PGUI_API PGUILayoutManager : public TGUILayoutManager
{
public:
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    bool GetForceSameHeight() const { return m_bForceSameHeight; }
    bool GetForceSameWidth() const { return m_bForceSameWidth; }
    bool GetFillHorizontal() const { return m_bFillHorizontal; }
    bool GetFillVertical() const { return m_bFillVertical; }
    int GetPadY() const { return m_sPadY; }
    int GetPadX() const { return m_sPadX; }
    void SetForceSameHeight(bool force);
    void SetForceSameWidth(bool force);
    void SetPad(int padX, int padY);
    void SetPadY(int padY);
    void SetPadX(int padX);

    bool Val_fillvertical_property(const PPropertyValue& value);
    PPropertyValue Get_fillvertical_property() const;
    void Set_fillvertical_property(const PPropertyValue& value);
    bool Val_fillhorizontal_property(const PPropertyValue& value);
    PPropertyValue Get_fillhorizontal_property() const;
    void Set_fillhorizontal_property(const PPropertyValue& value);
    bool Val_sameheight_property(const PPropertyValue& value);
    PPropertyValue Get_sameheight_property() const;
    void Set_sameheight_property(const PPropertyValue& value);
    bool Val_samewidth_property(const PPropertyValue& value);
    PPropertyValue Get_samewidth_property() const;
    void Set_samewidth_property(const PPropertyValue& value);
    bool Val_pady_property(const PPropertyValue& value);
    PPropertyValue Get_pady_property() const;
    void Set_pady_property(const PPropertyValue& value);
    bool Val_padx_property(const PPropertyValue& value);
    PPropertyValue Get_padx_property() const;
    void Set_padx_property(const PPropertyValue& value);

public:
    PGUILayoutManager();
    virtual ~PGUILayoutManager();

protected:
    PGUILayoutManager(const PGUILayoutManager& other);

    virtual const TArray<TGUIPropertySpec*>* GetPropertyInfoSet() const;        // slot 11
    virtual const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;     // slot 12

protected:
    static TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static TArray<TGUIPropertySpec*>* ms_oPropertySet;

private:
    // PGUILayoutManager is abstract, so its factory functions create nothing
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);

    static TGUILayoutInfo* ms_layout_info;

    short m_sPadX;                      // +0x0C
    short m_sPadY;                      // +0x0E
    bool m_bForceSameWidth;                  // +0x10
    bool m_bForceSameHeight;                 // +0x11
    bool m_bFillHorizontal;             // +0x12
    bool m_bFillVertical;               // +0x13
};

} // namespace Toshi

#endif

// PGUIItemData / PGUIMenuTreeItem / PGUIMenuTreeItemStyle (PGUICore.dll): the data behind the menu widgets.
// An item has a set of state flags (bit 0 and bit 2 together mean it can be selected) and a list of
// parameter values; a menu tree item adds a style, a parent and a list of child items.
// Only the accessors are written so far; the bytes before the known members are unknown.
#ifndef PGUIITEMDATA_H
#define PGUIITEMDATA_H
#include "PGUIAPI.h"
#include "PGUIPropertyValueFactory.h"
#ifdef PGUIITEMDATA_VALUE_CTOR_INLINED
#include "PPropertyValue.h"
#include "TNewDelete.h"
#endif
#include "TNodeList.h"
#include "TObject.h"

class PPropertyValue;
class PGUIMenuTreeItemStyle;

namespace Toshi {
class TGUIStyle;
class TGUIWidget;
}

class PGUI_API PGUIItemData : public Toshi::TNodeList<PGUIItemData>::TNode
{
public:
    virtual ~PGUIItemData();                    // slot 0
    virtual PGUIItemData* Clone() const;        // slot 1

#if defined(PGUICORE_EXPORTS) && !defined(PGUIITEMDATA_CTOR_INLINED)
    PGUIItemData(int parameterCount, unsigned int state);
#else
    // inline in SimJP, which does not import the constructor, and in PGUIMenuTreeItemConstructors.cpp
    PGUIItemData(int parameterCount, unsigned int state)
    {
        m_pParameterValues = PGUIPropertyValueFactory::GetSingleton()->AllocateValueArray(parameterCount);
        m_uState = state;
    }
#endif
#ifdef PGUIITEMDATA_VALUE_CTOR_INLINED
    // inline in SimJP, which does not import the constructor
    PGUIItemData(const PPropertyValue& value, unsigned int state)
    {
        m_pParameterValues = new PPropertyValue[1];
        m_uState = state;
        m_pParameterValues[0] = value;
    }
#else
    PGUIItemData(const PPropertyValue& value, unsigned int state);
#endif

    // An item can be selected when bit 0 and bit 2 of its state are both set
    bool CanSelect() const { return (m_uState & 5) == 5; }
    // Replaces the bits in the mask by the same bits of the value
    void SetState(unsigned int mask, unsigned int value) { m_uState = (m_uState & ~mask) | (mask & value); }
    void SetState(unsigned int mask, bool set);
    void RemoveState(unsigned int mask) { m_uState &= ~mask; }
    void AddState(unsigned int mask) { m_uState |= mask; }
    void SetState(unsigned int state) { m_uState = state; }
    unsigned int GetState() { return m_uState; }
#ifdef PGUICORE_EXPORTS
    PPropertyValue* GetParameterValues();
#else
    // inline here: SimJP reads the member and does not import the function
    PPropertyValue* GetParameterValues() { return m_pParameterValues; }
#endif
    void UpdateWidget(Toshi::TGUIWidget* widget);

protected:
    PGUIItemData(const PGUIItemData& other)
    {
        m_pParameterValues = other.m_pParameterValues;
        m_uState = other.m_uState;
    }

protected:
    PPropertyValue* m_pParameterValues;         // +0x10

private:
    unsigned int m_uState;                      // +0x14
};

class PGUI_API PGUIMenuTreeItem : public PGUIItemData
{
public:
    PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, int parameterCount, unsigned int state);
    PGUIMenuTreeItem(PGUIMenuTreeItemStyle* style, const Toshi::TLString& label);
    virtual ~PGUIMenuTreeItem();                // slot 0
    virtual PGUIMenuTreeItem* Clone() const;    // slot 1

#if defined(PGUICORE_EXPORTS) && !defined(PGUIMENUTREEITEM_GETSTYLE_INLINED)
    PGUIMenuTreeItemStyle* GetStyle() const;
#else
    // inline here: SimJP reads the member and does not import the function, and so do the two UpdateMenu functions
    // (their files define PGUIMENUTREEITEM_GETSTYLE_INLINED)
    PGUIMenuTreeItemStyle* GetStyle() const { return m_pStyle; }
#endif
    PGUIMenuTreeItem* GetParent() const
    {
        return m_pParent;
    }
    void SetStyle(PGUIMenuTreeItemStyle* style);
    void SetParent(PGUIMenuTreeItem* parent);
    bool IsParentOf(PGUIMenuTreeItem* item) const;
    void AddItem(PGUIMenuTreeItem* item);
    PGUIMenuTreeItem* AddItem(const Toshi::TLString& label, unsigned int state);
    void RemoveItem(PGUIMenuTreeItem* item);
    void DeleteItem(PGUIMenuTreeItem* item);
    PGUIMenuTreeItem* ChooseNextItem(int direction);
    PGUIMenuTreeItem* ChooseChildItem();
    PGUIMenuTreeItem* FindChildItem(int index);
    PGUIMenuTreeItem* FindChildItem(const Toshi::TLString& label, bool recursive);
    // Calls enter for every item below this one before its own children and leave after them; filter, if
    // given, is called for this item first and stops the walk when it returns false. (Parameter names invented.)
    void RecurseTree(bool (__stdcall* enter)(PGUIMenuTreeItem*, void*), bool (__stdcall* leave)(PGUIMenuTreeItem*, void*),
        bool (__stdcall* filter)(PGUIMenuTreeItem*, void*), void* data);
    const Toshi::TNodeList<PGUIItemData>& GetChildren() const { return m_oChildren; }

protected:
    PGUIMenuTreeItem(const PGUIMenuTreeItem& other);

private:
    friend class PGUIDiscMenuDialog;
    friend class PGUIMenuBar;
    friend class PGUIMenuDialog;
    friend class PGUIMenuTree;
    friend class AGUIMenuItem;

    PGUIMenuTreeItemStyle* m_pStyle;            // +0x18
    PGUIMenuTreeItem* m_pParent;                // +0x1C
    Toshi::TNodeList<PGUIItemData> m_oChildren; // +0x20
};

class PGUI_API PGUIMenuTreeItemStyle : public Toshi::TNodeList<PGUIMenuTreeItemStyle>::TNode
{
public:
    // Which level of a menu tree is shown; the enumerator values are not known yet
    enum DisplayLevel
    {
    };

    // inline: PGUIMenuTree::CreateItemStyleGroup and CreateMenuStyleGroup fill the members in directly
    PGUIMenuTreeItemStyle(Toshi::TGUIStyle* currentItemStyle, Toshi::TGUIStyle* currentItemSelectedStyle, Toshi::TGUIStyle* nextItemStyle,
                          Toshi::TGUIWidget* previousMenuTemplate, Toshi::TGUIWidget* currentMenuTemplate, Toshi::TGUIWidget* nextMenuTemplate)
    {
        m_pCurrentItemStyle = currentItemStyle;
        m_pCurrentItemSelectedStyle = currentItemSelectedStyle;
        m_pNextItemStyle = nextItemStyle;
        m_pPreviousMenuTemplate = previousMenuTemplate;
        m_pCurrentMenuTemplate = currentMenuTemplate;
        m_pNextMenuTemplate = nextMenuTemplate;
    }
    ~PGUIMenuTreeItemStyle();

    Toshi::TGUIWidget* GetNextMenuTemplate() const;
    Toshi::TGUIWidget* GetCurrentMenuTemplate() const;
    Toshi::TGUIWidget* GetPreviousMenuTemplate() const;
    Toshi::TGUIStyle* GetNextItemStyle() const;
    Toshi::TGUIStyle* GetCurrentItemSelectedStyle() const;
#ifdef PGUICORE_EXPORTS
    Toshi::TGUIStyle* GetCurrentItemStyle() const;
#else
    // inline here: SimJP reads the member and does not import the function
    Toshi::TGUIStyle* GetCurrentItemStyle() const { return m_pCurrentItemStyle; }
#endif
    int GetParameterCount() const;
    Toshi::TGUIStyle* GetItemStyle(DisplayLevel level) const;
    Toshi::TGUIStyle* GetSelectedItemStyle(DisplayLevel level) const;

private:
    friend class PGUIMenuTree;      // UpdateMenu reads the templates

    Toshi::TGUIStyle* m_pCurrentItemStyle;              // +0x0C
    Toshi::TGUIStyle* m_pCurrentItemSelectedStyle;      // +0x10
    Toshi::TGUIStyle* m_pNextItemStyle;                 // +0x14
    Toshi::TGUIWidget* m_pPreviousMenuTemplate;         // +0x18
    Toshi::TGUIWidget* m_pCurrentMenuTemplate;          // +0x1C
    Toshi::TGUIWidget* m_pNextMenuTemplate;             // +0x20
};

#endif

// PGUIGridLayout (PGUICore.dll): a layout manager that places the children in a grid of rows and columns.
// Only the accessors are written so far.
#ifndef PGUIGRIDLAYOUT_H
#define PGUIGRIDLAYOUT_H
#include "PGUIAPI.h"
#include "PGUILayoutManager.h"

class PPropertyValue;

class PGUI_API PGUIGridLayout : public Toshi::PGUILayoutManager
{
public:
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    bool Val_columns_property(const PPropertyValue& value);
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual PGUIGridLayout* Clone() const;                       // slot 13
    PGUIGridLayout();
    virtual ~PGUIGridLayout();
    int GetNumCOls() const;     // sic: the exported name has this spelling
    int GetNumRows() const;
    void SetNumRows(int rows);
    void SetNumCols(int columns);

    void Set_columns_property(const PPropertyValue& value);
    void Set_rows_property(const PPropertyValue& value);
    PPropertyValue Get_rows_property() const;
    PPropertyValue Get_columns_property() const;

    virtual void DoPack(Toshi::TGUIWidget* widget) const;                           // slot 14
    virtual void DoLayout(Toshi::TGUIWidget* widget, int& arg1, int& arg2) const;   // slot 15

protected:
    PGUIGridLayout(const PGUIGridLayout& other);
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    enum { MAX_CELLS = 64 };        // rows or columns

    // One row or column while the children are measured.  name: guess
    struct Cells
    {
        short m_sSize;
        short m_sSizeMode;          // TGUIWidget::SizeMode of all children in it together
    };

    short m_sNumRows;           // +0x14
    short m_sNumCols;           // +0x16

    static Toshi::TGUILayoutInfo* ms_layout_info;

public:
    bool Val_rows_property(const PPropertyValue&);
};

#endif

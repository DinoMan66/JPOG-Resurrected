// Toshi::TGUIPropertySpec - describes one editable property of a GUI class (TGuiInterface.dll).
// Size 0x24 (vtable, then the members below).
#ifndef TGUIPROPERTYSPEC_H
#define TGUIPROPERTYSPEC_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TPString.h"

class PPropertyValue;

namespace Toshi {

class TGUIDeserialisable;

class TGUI_API TGUIPropertySpec
{
public:
    // what kind of value the property holds (numbers are the ones the binary tests; names are descriptive guesses)
    enum PropertyKind
    {
        KIND_ENUMERATION = 1,   // one of a list of named values
        KIND_CLASS_NAME = 2     // the name of a class derived from m_pBaseClass
    };

    struct Comparator;      // orders the specs in the classes' ms_oPropertySetOrdered

    TGUIPropertySpec(const TPCString& name);
    virtual ~TGUIPropertySpec();
    virtual TGUIPropertySpec* Clone() const = 0;                                                    // slot 1
    virtual void set(TGUIDeserialisable* object, const PPropertyValue& value) const = 0;            // slot 2
    virtual PPropertyValue get(const TGUIDeserialisable* object) const = 0;                         // slot 3
    virtual bool validate(const TGUIDeserialisable* object, const PPropertyValue& value) const = 0; // slot 4
    TGUIPropertySpec& operator=(const TGUIPropertySpec& other);

    bool operator==(const TGUIPropertySpec& other);

    const TClass* GetType() const { return m_pType; }
    void SetType(const TClass* type) { m_pType = type; }     // inline: TGUIStyle::DeclareParameter
    const TPCString& GetName() const { return m_oName; }
    void SetName(const TPCString& name) { m_oName = name; }
    const TClass* GetSourceClass() const { return m_pSourceClass; }
    int GetSortHint() const;
    bool AllowsAutoInstall() const;
    bool IsClassName() const;
    const TClass* GetBaseClass() const;
    bool IsEnumerated() const
    {
        if (m_iKind != KIND_ENUMERATION) {
            return false;
        }
        if (m_iEnumCount > 0) {
            return true;
        }
        return false;
    }
    int GetEnumCount() const
    {
        if (m_iKind == KIND_ENUMERATION) {
            return m_iEnumCount;
        }
        return 0;
    }
    int GetEnumValue(const TPCString& name) const;
#ifdef TGUIPROPERTYSPEC_ENUMNAME_INLINED    // TGUIStyle::SerialiseWidgetProps has it inlined
    const TPCString& GetEnumName(int index) const { return m_aEnumNames[index]; }
#else
    const TPCString& GetEnumName(int index) const;
#endif

protected:
    TGUIPropertySpec(const TPCString& name, const TClass* type, bool autoInstall, const TClass* sourceClass, int sortHint);
    TGUIPropertySpec(const TPCString& name, const TClass* type, bool autoInstall, const TClass* sourceClass, int sortHint,
                     const TClass* baseClass);
    TGUIPropertySpec(const TPCString& name, const TClass* type, bool autoInstall, const TClass* sourceClass, int sortHint,
                     int enumCount, const char* const* enumNames);
    TGUIPropertySpec(const TGUIPropertySpec& other);

private:
    const TClass* m_pType;          // +0x04
    TPCString m_oName;              // +0x08
    bool m_bAutoInstall;            // +0x0C
    const TClass* m_pSourceClass;   // +0x10 the class that declares the property
    int m_iSortHint;                // +0x14
    int m_iKind;                    // +0x18 PropertyKind
    union
    {
        int m_iEnumCount;           // +0x1C when the kind is KIND_ENUMERATION
        const TClass* m_pBaseClass; // +0x1C otherwise
    };
    TPCString* m_aEnumNames;        // +0x20 m_iEnumCount names

    friend struct Comparator;
    friend class TGUIDeserialisable;
};

// Property sets are ordered by the name of the property
struct TGUIPropertySpec::Comparator
{
    static int Compare(const TGUIPropertySpec* a, const TGUIPropertySpec* b) { return a->m_oName.Compare(b->m_oName); }
};

} // namespace Toshi
#endif

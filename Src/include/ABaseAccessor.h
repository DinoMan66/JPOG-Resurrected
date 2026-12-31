// ABaseAccessor (SimJP.exe): one named property of a class that can be read or changed.
#ifndef ABASEACCESSOR_H
#define ABASEACCESSOR_H
#include "TObject.h"
#include "TPString.h"

class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

// exported as a whole class: the implicit copy constructor and assignment are exported too
class __declspec(dllexport) ABaseAccessor
{
public:
    ABaseAccessor(const char* name);
    ABaseAccessor(const Toshi::TPCString& name);
    virtual ~ABaseAccessor();
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual ABaseAccessor* Clone();
    const Toshi::TPCString& GetName() const;

protected:
    /* 0x04 */ Toshi::TPCString m_oName;
};

class __declspec(dllexport) AAccessor : public ABaseAccessor
{
public:
    typedef void (Toshi::TObject::*GetFunction)(PPropertyValue& value);
    typedef void (Toshi::TObject::*SetFunction)(const PPropertyValue& value);
    typedef void (Toshi::TObject::*CanModifyFunction)(bool& visible, bool& enabled);

    AAccessor(const char* name, GetFunction get, SetFunction set, CanModifyFunction canModify, SetFunction modify);

    virtual ~AAccessor();
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual ABaseAccessor* Clone();

protected:
    /* 0x08 */ GetFunction m_pfnGet;
    /* 0x0C */ SetFunction m_pfnSet;
    /* 0x10 */ CanModifyFunction m_pfnCanModify;
    /* 0x14 */ SetFunction m_pfnModify;
};

// An accessor for functions that take indices, for example a row and a column.
class __declspec(dllexport) AIndexedAccessor : public ABaseAccessor
{
public:
    typedef void (Toshi::TObject::*GetFunction)(int* const indices, int numIndices, PPropertyValue& value);
    typedef void (Toshi::TObject::*SetFunction)(int* const indices, int numIndices, const PPropertyValue& value);
    typedef void (Toshi::TObject::*CanModifyFunction)(int* const indices, int numIndices, bool& visible, bool& enabled);

    AIndexedAccessor(const char* name, int* const indices, int numIndices, GetFunction get, SetFunction set,
                     CanModifyFunction canModify, SetFunction modify);
    AIndexedAccessor(const char* name, int index, GetFunction get, SetFunction set, CanModifyFunction canModify, SetFunction modify);

    virtual ~AIndexedAccessor();
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual ABaseAccessor* Clone();

private:
    /* 0x08 */ int m_aiIndices[4];
    /* 0x18 */ int m_iNumIndices;
    /* 0x1C */ GetFunction m_pfnGet;
    /* 0x20 */ SetFunction m_pfnSet;
    /* 0x24 */ CanModifyFunction m_pfnCanModify;
    /* 0x28 */ SetFunction m_pfnModify;
};

// A property that a research upgrade switches on.
class AUpgradeAccessor : public AAccessor
{
public:
    AUpgradeAccessor(const char* name, SetFunction set);
    virtual ~AUpgradeAccessor();
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual ABaseAccessor* Clone();
};

// An accessor for a class's plain int functions: it converts to and from PPropertyValue itself.
// The original does not export it, so its name and the names of its members are our own.
class AIntAccessor : public ABaseAccessor
{
public:
    typedef int (Toshi::TObject::*GetFunction)();
    typedef void (Toshi::TObject::*SetFunction)(int value);
    typedef void (Toshi::TObject::*CanModifyFunction)(bool& visible, bool& enabled);

    AIntAccessor(const char* name, GetFunction get, SetFunction set = 0, CanModifyFunction canModify = 0,
                 SetFunction modify = 0)
        : ABaseAccessor(name), m_pfnGet(get), m_pfnSet(set), m_pfnCanModify(canModify), m_pfnModify(modify)
    {
    }

    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual ABaseAccessor* Clone();

private:
    /* 0x08 */ GetFunction m_pfnGet;
    /* 0x0C */ SetFunction m_pfnSet;
    /* 0x10 */ CanModifyFunction m_pfnCanModify;
    /* 0x14 */ SetFunction m_pfnModify;
};

// An accessor for a class's plain float functions, like AIntAccessor (not exported either, the names are our own).
// Its functions are not written yet.
class AFloatAccessor : public ABaseAccessor
{
public:
    typedef float (Toshi::TObject::*GetFunction)();
    typedef void (Toshi::TObject::*SetFunction)(float value);
    typedef void (Toshi::TObject::*CanModifyFunction)(bool& visible, bool& enabled);

    AFloatAccessor(const char* name, GetFunction get, SetFunction set = 0, CanModifyFunction canModify = 0,
                 SetFunction modify = 0)
        : ABaseAccessor(name), m_pfnGet(get), m_pfnSet(set), m_pfnCanModify(canModify), m_pfnModify(modify)
    {
    }

    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual ABaseAccessor* Clone();

private:
    /* 0x08 */ GetFunction m_pfnGet;
    /* 0x0C */ SetFunction m_pfnSet;
    /* 0x10 */ CanModifyFunction m_pfnCanModify;
    /* 0x14 */ SetFunction m_pfnModify;
};

#endif

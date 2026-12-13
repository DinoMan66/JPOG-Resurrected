// ABaseAccessor (SimJP.exe): one named property of a class that can be read or changed.
#ifndef ABASEACCESSOR_H
#define ABASEACCESSOR_H
#include "TObject.h"

namespace Toshi
{
class TPCString;
}
class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class ABaseAccessor : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABaseAccessor)

public:
    virtual ABaseAccessor* Clone();
    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);
    const Toshi::TPCString& GetName() const;

private:
    /* 0x04 */ const char* m_pName;
};

class AAccessor : public ABaseAccessor
{
public:
    typedef void (Toshi::TObject::*GetFunction)(PPropertyValue& value);
    typedef void (Toshi::TObject::*SetFunction)(const PPropertyValue& value);

    virtual bool CallAccessModify(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessSet(Toshi::TObject* object, const PPropertyValue& value);
    virtual bool CallAccessGet(Toshi::TObject* object, PPropertyValue& value);

private:
    /* 0x08 */ GetFunction m_pfnGet;
    /* 0x0C */ SetFunction m_pfnSet;
    /* 0x10 */ unsigned char m_unk10[0x4];
    /* 0x14 */ SetFunction m_pfnModify;
};

#endif

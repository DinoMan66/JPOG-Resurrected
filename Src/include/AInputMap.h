// AInputMap (SimJP.exe): the player's control bindings.
#ifndef AINPUTMAP_H
#define AINPUTMAP_H
#include "TObject.h"
#include "TPString.h"

class PPropertyValue;
class AInputMap;

class APropertyStorage
{
public:
    unsigned char m_unk00[8];
};

extern AInputMap* g_84d9c0;

using Toshi::TClass;
using Toshi::TObject;

class AInputMap : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInputMap)

public:
    enum Property { };

    const PPropertyValue& GetProperty(AInputMap::Property property) const;
    void SetProperty(AInputMap::Property property, const PPropertyValue& value);
    unsigned int GetFlags() const;
    static AInputMap* GetInputMap();

private:
    /* 0x04 */ unsigned char m_unk04[0x74];
    /* 0x78 */ unsigned int m_uiFlags;
    /* 0x7C */ APropertyStorage m_aProperties[1];
    /* 0x84 */ unsigned char m_unk84[8];
    /* 0x8C */ Toshi::TPCString m_aoFlagNames[2];
    /* 0x94 */ Toshi::TPCString m_aoPropertyNames[1];

public:
    enum Flag
    {
    };

    bool IsFlagSet(AInputMap::Flag flag) const;
    void ClearFlag(AInputMap::Flag flag);
    void SetFlag(AInputMap::Flag flag);
public:
    Flag FindFlag(const Toshi::TPCString& name) const;
    Toshi::TPCString GetFlagName(AInputMap::Flag flag) const;
    Toshi::TPCString GetPropertyName(AInputMap::Property property) const;
};

#endif

// AUnitIcons (SimJP.exe): the icon textures of the unit types.
#ifndef AUNITICONS_H
#define AUNITICONS_H
#include "AUnit.h"
#include "TGUIColour.h"
#include "TObject.h"

class AUnit;

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

struct AUnitIconNode
{
    /* 0x00 */ unsigned char m_unk00[0x10];
    /* 0x10 */ unsigned int m_uiFlags;
};

struct AUnitAnimIconNode
{
    /* 0x00 */ unsigned char m_unk00[0x24];
    /* 0x24 */ float m_unk24;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ Toshi::TGUIColour m_oColour;
};

class AUnitIcons : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitIcons)

public:
    bool SetAnimColor(AUnitAnimIconNode& node, Toshi::TGUIColour& colour);
    bool SetAnimSpeed(AUnitAnimIconNode& node, float speed);

    virtual bool Serialise(ASaveData& saveData);
    bool Create();

protected:
public:
    static void CreateIcons();
protected:

public:
    static bool __stdcall GetShowInfoMode();
    static void __stdcall SetShowInfoMode(bool show);

private:
    bool SetupDefaultAnims();

public:
    void RemoveIcon(unsigned int);

public:
    void RemoveIcon(AUnit*);

public:
    bool AddIcon(unsigned int, bool);

public:
    bool AddIcon(AUnit*, bool);

public:
    bool IsAnimated(AUnitIconNode&);

public:
    bool SetIconShowInfoMode(AUnitIconNode&, bool);
};

#endif

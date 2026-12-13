// AResearchUpgradeUnitEffect (SimJP.exe): the effect of a research item that upgrades a unit type.
#ifndef ARESEARCHUPGRADEUNITEFFECT_H
#define ARESEARCHUPGRADEUNITEFFECT_H
#include "TObject.h"
#include "TPString.h"

class AUnitFactoryUnitType;
namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class AResearchUpgradeUnitEffect : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AResearchUpgradeUnitEffect)

public:
    Toshi::TGUITextureSection* GetIcon() const;
    AUnitFactoryUnitType* GetUnitType() const;
    virtual void OnRetract(class AResearchItem* item, bool silent);

private:
    void SendUnitMessages(class AResearchItem* item, bool unlocked);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ AUnitFactoryUnitType* m_pUnitType;
    /* 0x14 */ Toshi::TPCString m_oAccessorName;
    /* 0x18 */ Toshi::TGUITextureSection* m_pIcon;

public:
    Toshi::TPCString GetAccessorName() const;
};

#endif

// AResearchUpgradeUnitEffect (SimJP.exe): the effect of a research item that upgrades a unit type.
#ifndef ARESEARCHUPGRADEUNITEFFECT_H
#define ARESEARCHUPGRADEUNITEFFECT_H
#include "AResearchEffect.h"
#include "TPString.h"

class AResearchItem;
class AResearchManager;
class AUnitFactoryUnitType;
class PPropertyValue;
namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class AResearchUpgradeUnitEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchUpgradeUnitEffect)

public:
    __declspec(dllexport) AResearchUpgradeUnitEffect() {}
    __declspec(dllexport) virtual ~AResearchUpgradeUnitEffect() {}
    static AResearchEffect* __stdcall Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager);
    __declspec(dllexport) Toshi::TGUITextureSection* GetIcon() const
    {
        return m_pIcon;
    }
    __declspec(dllexport) AUnitFactoryUnitType* GetUnitType() const
    {
        return m_pUnitType;
    }

private:
    void SendUnitMessages(class AResearchItem* item, bool unlocked);

private:
    /* 0x10 */ AUnitFactoryUnitType* m_pUnitType;
    /* 0x14 */ Toshi::TPCString m_oAccessorName;
    /* 0x18 */ Toshi::TGUITextureSection* m_pIcon;
    /* 0x1C */ bool m_bSendMail;        // name: caller (OnAvailable)

public:
    __declspec(dllexport) Toshi::TPCString GetAccessorName() const
    {
        return m_oAccessorName;
    }

    // virtual functions in the original vtable order
public:
    virtual void OnAvailable(class AResearchItem* item, bool immediate);
    virtual void OnReceive(class AResearchItem* item, bool immediate);
    virtual void OnRetract(class AResearchItem* item, bool silent);
    virtual void OnApplyToUnit(class AResearchItem* item, class AUnit* unit);
};

#endif

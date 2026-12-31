// AWallUnitNode (SimJP.exe): one post of a fence or wall.
// AWallManager.h comes before the guard: it includes this file itself, because the manager holds a node.
#include "AWallManager.h"
#ifndef AWALLUNITNODE_H
#define AWALLUNITNODE_H
#include "TObject.h"
#include "TQList.h"
#include "TVector.h"

class AUnitBuilding;

class AUnit;

class __declspec(dllexport) AWallUnitNode : public Toshi::TQList<AWallUnitNode>::TNode
{
    friend class AActiveUnit;
    friend class ASafariLayingState;
    friend class AWallManager;

public:
    AWallUnitNode();
    AWallUnitNode(const AWallUnitNode& other)
        : Toshi::TQList<AWallUnitNode>::TNode(other), m_pUnit(other.m_pUnit), m_oPosition(other.m_oPosition), m_oFacing(other.m_oFacing),
          m_eType(other.m_eType), m_eDir(other.m_eDir), m_pAddonUnit(other.m_pAddonUnit), m_uiFlags(other.m_uiFlags)
    {
    }
    void Init();
    AUnit* GetWallUnit();
    void SetPosition(const Toshi::TVector3& position);
    void SetFacing(const Toshi::TVector3& facing);
    float GetHealthRatio() const;
    void DecrHealth(float amount);

public:
    bool HasBeenChecked() const
    {
        return (m_uiFlags & 0x200) != 0;
    }
    void SetChecked(bool checked)
    {
        SetFlag(0x200, checked);
    }
    eWallDirEnum GetDir()
    {
        return m_eDir;
    }
    bool IsElectric()
    {
        return (m_uiFlags & 0x100) != 0;
    }
    void SetElectric(bool electric)
    {
        SetFlag(0x100, electric);
    }
    unsigned char GetFlareID()
    {
        return static_cast<unsigned char>(m_uiFlags >> 11);
    }
    void SetFlareID(unsigned char id)
    {
        m_uiFlags = (m_uiFlags & 0xfff807ff) | (id << 11);
    }
    unsigned char GetExits() const
    {
        return static_cast<unsigned char>(m_uiFlags);
    }
    void DelExits(unsigned char exits)
    {
        m_uiFlags &= ~exits;
    }
    void AddExits(unsigned char exits)
    {
        m_uiFlags |= exits;
    }
    void SetExits(unsigned char exits)
    {
        m_uiFlags = (m_uiFlags & 0xffffff00) | exits;
    }
    bool IsBroken()
    {
        return (m_uiFlags & 0x400) != 0;
    }
    void SetBroken(bool broken)
    {
        SetFlag(0x400, broken);
    }
    void SetType(WALLTYPE type);
    WALLTYPE GetType()
    {
        return m_eType;
    }
    const Toshi::TVector3& GetFacing() const
    {
        return m_oFacing;
    }
    const Toshi::TVector3& GetPosition() const
    {
        return m_oPosition;
    }
    AUnitBuilding* GetAddonUnit()
    {
        return m_pAddonUnit;
    }
    bool IsAddon() const
    {
        return m_pAddonUnit != 0;
    }
    void UpgradeNode(bool upgrade);

private:
    void SetFlag(unsigned int flag, bool set);
    void UpgradeAsAddon(bool upgrade);
    void UpgradeAsNonAddon(bool upgrade);

private:
    /* 0x08 */ AUnit* m_pUnit;
    /* 0x0C */ Toshi::TVector3 m_oPosition;
    /* 0x18 */ Toshi::TVector3 m_oFacing;
    /* 0x24 */ WALLTYPE m_eType;
    /* 0x28 */ eWallDirEnum m_eDir;
    /* 0x2C */ AUnitBuilding* m_pAddonUnit;
    /* 0x30 */ unsigned int m_uiFlags;

    // The units that stand for the walls without one of their own, one for each wall size.
    static AUnit* sm_pPT1Unit;
    static AUnit* sm_pPT2Unit;
    static AUnit* sm_pPT3Unit;

public:
    void Destroy();
    static void __stdcall DestroyStatics();
    void SetHealth(float health);
    float GetHealth() const;
    int GetNumExits() const;

public:
    static void __stdcall CreateStatics();
};

#endif

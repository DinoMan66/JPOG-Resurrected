// AWallUnitNode (SimJP.exe): one post of a fence or wall.
#ifndef AWALLUNITNODE_H
#define AWALLUNITNODE_H
#include "TObject.h"
#include "TVector.h"
#include "AWallManager.h"

class AUnitBuilding;

class AUnit;

class AWallUnitNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWallUnitNode)
    friend class AActiveUnit;

public:
    bool HasBeenChecked() const;
    void SetChecked(bool checked);
    eWallDirEnum GetDir();
    bool IsElectric();
    void SetElectric(bool electric);
    unsigned char GetFlareID();
    void SetFlareID(unsigned char id);
    unsigned char GetExits() const;
    void DelExits(unsigned char exits);
    void AddExits(unsigned char exits);
    void SetExits(unsigned char exits);
    bool IsBroken();
    void SetBroken(bool broken);
    WALLTYPE GetType();
    const Toshi::TVector3& GetFacing() const;
    const Toshi::TVector3& GetPosition() const;
    AUnitBuilding* GetAddonUnit();
    bool IsAddon() const;
    void UpgradeNode(bool upgrade);

private:
    void SetFlag(unsigned int flag, bool set);
    void UpgradeAsAddon(bool upgrade);
    void UpgradeAsNonAddon(bool upgrade);

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ AUnit* m_pUnit;
    /* 0x0C */ Toshi::TVector3 m_oPosition;
    /* 0x18 */ Toshi::TVector3 m_oFacing;
    /* 0x24 */ WALLTYPE m_eType;
    /* 0x28 */ eWallDirEnum m_eDir;
    /* 0x2C */ AUnitBuilding* m_pAddonUnit;
    /* 0x30 */ unsigned int m_uiFlags;

public:
    void Destroy();
};

#endif

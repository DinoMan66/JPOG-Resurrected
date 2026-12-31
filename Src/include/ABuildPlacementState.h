// ABuildPlacementState (SimJP.exe): the state of placing a building.
#ifndef ABUILDPLACEMENTSTATE_H
#define ABUILDPLACEMENTSTATE_H
#include "TObject.h"
#include "AScrollingState.h"
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitBuilding;
namespace Toshi { class TVector3; }

namespace Toshi { class TTerrainDecal; }

class AUnit;

class ABuildPlacementState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ABuildPlacementState)

protected:
    static const unsigned int BLOCKFLAGS_ALL_BLOCKED;

    void MakeCursor();

public:
    ABuildPlacementState(const char* modelName);
    virtual ~ABuildPlacementState();
    virtual void OnRemoval();

protected:
    virtual AUnitBuilding* PlaceThing(bool& placed);
    virtual bool DeterminePosition(const Toshi::TVector3& position);
    virtual void CalculateBlockFlags();
    virtual bool LoadTraits();
    virtual bool CanRotateThing();
    virtual void RotateThing(int direction);
    virtual bool DoRemoveState();

private:
public:
    // One thing that can be placed
    // names: guess
    struct PlacementExit
    {
        /* 0x00 */ int m_iX;
        /* 0x04 */ int m_iZ;
        /* 0x08 */ int m_iDirection;
    };

    struct PlacementInfo
    {
        PlacementInfo()
            : m_iNumExits(0), m_pExits(0), m_ucFacing(0), m_unk2F(-2), m_unk30(0.0f), m_unk34(0.0f), m_iNumDecals(0), m_ppDecals(0),
              m_iBlocked(0), m_unk44(0.0f), m_unk48(false)
        {
        }

        /* 0x00 */ Toshi::TCString m_oUnitName;     // name: guess
        /* 0x08 */ int m_iSizeX;                    // names: caller (CreateDecalArray)
        /* 0x0C */ int m_iSizeZ;
        /* 0x10 */ unsigned int m_uiCost;           // name: caller (OnInsertion shows it as the money preview)
        /* 0x14 */ int m_iNumExits;                 // name: guess
        /* 0x18 */ PlacementExit* m_pExits;                  // name: guess (freed with the state)
        /* 0x1C */ int m_iMinX;                     // names: caller (DeterminePosition)
        /* 0x20 */ int m_iMinZ;
        /* 0x24 */ int m_iMaxX;
        /* 0x28 */ int m_iMaxZ;
        /* 0x2C */ signed char m_cRotatedSizeX;
        /* 0x2D */ signed char m_cRotatedSizeZ;
        /* 0x2E */ unsigned char m_ucFacing;        // name: caller (RotateThing)
        /* 0x2F */ signed char m_unk2F;
        /* 0x30 */ float m_unk30;
        /* 0x34 */ float m_unk34;
        /* 0x38 */ int m_iNumDecals;
        /* 0x3C */ Toshi::TTerrainDecal** m_ppDecals;
        /* 0x40 */ int m_iBlocked;                   // name: caller (PlaceBuilding does nothing when it is set)
        /* 0x44 */ float m_unk44;
        /* 0x48 */ bool m_unk48;
        /* 0x4C */ Toshi::TLString m_oScreenName;   // name: guess (OnInsertion gives it to the money preview)
        /* 0x50 */ bool m_bCanRotate;               // name: caller (CanRotateThing)
    };

protected:
    void RenderUIMesh(const PlacementInfo& info, bool ghost);
    void RenderUIMeshes();

    /* 0x60 */ PlacementInfo* m_pPlacement;         // name: caller (RotateThing)
    /* 0x64 */ Toshi::TLString m_unk64;
    /* 0x68 */ Toshi::TLString m_oHintMessage;      // name: caller (OnInsertion gives it to SetHintMessage)
    /* 0x6C */ PlacementInfo m_oGhostPlacement;     // name: guess (RenderUIMeshes)
    /* 0xC0 */ PlacementInfo m_oPlacement;
    /* 0x114 */ bool m_unk114;
    /* 0x118 */ int m_unk118[6];
    /* 0x130 */ float m_unk130;
    /* 0x134 */ float m_unk134;
    /* 0x138 */ float m_unk138;
    /* 0x13C */ const Toshi::TClass* m_pUnitClass;  // name: guess (the constructor looks a class of units up)
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

protected:
    void PrePlaceBuilding(Toshi::TVector3&);

protected:
    void PostPlaceBuilding(AUnit*, Toshi::TVector3 const&);

protected:
    void CreateDecalArray();

protected:
    AUnitBuilding* PlaceBuilding();

protected:
    void GetRotatedUV(int rotation, Toshi::TVector2*const uv);
};

#endif

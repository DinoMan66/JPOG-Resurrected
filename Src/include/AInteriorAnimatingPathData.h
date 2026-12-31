// AInteriorSpecialPathData and AInteriorAnimatingPathData (SimJP.exe): the settings of controlled and animated paths inside a building.
#ifndef AINTERIORANIMATINGPATHDATA_H
#define AINTERIORANIMATINGPATHDATA_H
#include "AAnimatableObject.h"
#include "AInteriorPath.h"
#include "TObject.h"
#include "TPString.h"
#include "TQList.h"
#include "TVector.h"

class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class AInteriorSpecialPathData : public AInteriorPathData
{
    TOSHI_DECLARE_CLASS(AInteriorSpecialPathData)

public:
    AInteriorSpecialPathData();
    virtual ~AInteriorSpecialPathData();
    virtual void Create(AUnitBuilding& building, const PProperties* properties, int network, AInteriorNetworkNames::NetworkTypes type, int path,
                        int count);
    virtual const Toshi::TClass& GetPathClass();

    /* 0x34 */ int m_iComponentIndex;        // name: caller (StopAnimPlaying)
    /* 0x38 */ int m_iPathCode;              // name: caller (the path argument of AUnitComponent's functions)
    /* 0x3C */ float m_fExitDelay;           // name: caller (IsPathExitUnlocked adds the component's exit delay)
    /* 0x40 */ AAttachedTransform m_oUnitTransform;
};

class AInteriorAnimatingPathData : public AInteriorSpecialPathData
{
    TOSHI_DECLARE_CLASS(AInteriorAnimatingPathData)

public:
    // An animation that a unit can play on the path
    class AAnimationItem : public Toshi::TQList<AAnimationItem>::TNode
    {
    public:
        ~AAnimationItem() {}

        /* 0x08 */ OBJECT_ANIM_STATES m_eAnimState;
        /* 0x0C */ Toshi::TPCString m_oStartAnim;       // name: string ("StartAnim", LoadAnimationList)
        /* 0x10 */ Toshi::TPCString m_aoEndAnims[3];     // one for each aesthetic state of the user
        /* 0x1C */ unsigned char m_ucProbability;        // name: caller (ChooseAnimationItem)
        /* 0x1D */ unsigned char m_ucStates;             // one bit for each aesthetic state
    };

    AInteriorAnimatingPathData();
    virtual ~AInteriorAnimatingPathData();
    virtual void Create(AUnitBuilding& building, const PProperties* properties, int network, AInteriorNetworkNames::NetworkTypes type, int path,
                        int count);
    virtual const TClass& GetPathClass();

private:
    void LoadAnimationList(AUnitBuilding& building, Toshi::TQList<AAnimationItem>& items, const PPropertyValue* value);

public:
    /* 0x48 */ Toshi::TPCString m_unk48;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ Toshi::TVector3 m_unk50;
    /* 0x5C */ float m_unk5C;
    /* 0x60 */ unsigned char m_ucFlags;
    /* 0x64 */ Toshi::TQList<AAnimationItem> m_oAnimations64;
    /* 0x6C */ Toshi::TQList<AAnimationItem> m_oAnimations6C;
    /* 0x74 */ Toshi::TQList<AAnimationItem> m_oEnterAnimations;     // name: caller (UnitEnteredPath)
    /* 0x7C */ float m_unk7C;
    /* 0x80 */ float m_unk80;
    /* 0x84 */ float m_unk84;
    /* 0x88 */ float m_unk88;
    /* 0x8C */ float m_unk8C;
    /* 0x90 */ unsigned char m_unk90[0x90];
    /* 0x120 */ float m_unk120;
    /* 0x124 */ float m_unk124;
    /* 0x128 */ float m_fStartTime;          // name: caller (UnitPathAnimationStart)
    /* 0x12C */ float m_fEndTime;            // name: caller (UnitPathAnimationEnd)
    /* 0x130 */ float m_unk130;
};

#endif

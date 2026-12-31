// ARoadAddonPlacementState (SimJP.exe): the state of placing something along a road.
#ifndef AROADADDONPLACEMENTSTATE_H
#define AROADADDONPLACEMENTSTATE_H
#include "TObject.h"
#include "ABuildPlacementState.h"

using Toshi::TClass;
using Toshi::TObject;

class AInstanceNode;

class ARoadAddonPlacementState : public ABuildPlacementState
{
    TOSHI_DECLARE_CLASS(ARoadAddonPlacementState)

protected:
    virtual void RotateThing(int direction);
    virtual bool CanRotateThing();
public:
    virtual void OnRemoval();

protected:
    virtual AUnitBuilding * PlaceThing(bool &);

protected:
    virtual void CalculateBlockFlags();

protected:
    virtual bool LoadTraits();

private:
    /* 0x140 */ AInstanceNode* m_pModel;               // name: caller (OnRemoval)
    /* 0x144 */ bool m_bUnk144;
    /* 0x148 */ int m_iAddonType;                      // name: caller (constructor)
    /* 0x14C */ Toshi::TPCString m_oModelName;           // name: string "Model" (LoadTraits)

public:
    ARoadAddonPlacementState(const char* modelName);
    virtual ~ARoadAddonPlacementState();

private:
    void LoadModel();
    void SetModelVisible(bool, bool);
};

#endif

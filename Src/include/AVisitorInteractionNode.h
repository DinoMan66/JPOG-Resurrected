// AVisitorInteractionNode (SimJP.exe): a node where visitors interact.
#ifndef AVISITORINTERACTIONNODE_H
#define AVISITORINTERACTIONNODE_H
#include "AAnimatableObject.h"
#include "ASteerInteractionNode.h"

class ASteerInteraction;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AVisitorInteractionNode : public ASteerInteractionNode
{
    TOSHI_DECLARE_CLASS(AVisitorInteractionNode)

public:
    AVisitorInteractionNode();

    // virtual functions in the original vtable order
public:
    virtual bool Initialise(const PProperties* properties);
    virtual void InteractionDestroyed(ASteerInteraction* interaction);

protected:
    virtual bool ShouldCreateNewInteraction(ASteer* steer);
    virtual void HaveCreatedNewInteraction();

private:
    /* 0x10 */ ANamedAnimation m_oAnimation;
    /* 0x1C */ int m_iMaxInstances;              // name: string "MaxInstances"
    /* 0x20 */ float m_fSpawnPeriod;             // name: string "SpawnPeriod"
    /* 0x24 */ float m_fSpawnChance;             // name: string "SpawnChance"
    /* 0x28 */ int m_iAllowedWeather;            // name: string "AllowedWeather"
    /* 0x2C */ float m_fDesiredSpeed;            // name: string "DesiredSpeed"
    /* 0x30 */ float m_fCheckPeriod;             // name: string "CheckPeriod"
    /* 0x34 */ int m_iLowPopulationCount;        // name: string "LowPopulationCount"
    /* 0x38 */ int m_iNumInteractions;
    /* 0x3C */ float m_fLastInteractionTime;

private:
    /* 0x40 */ float m_unk40;
};

#endif

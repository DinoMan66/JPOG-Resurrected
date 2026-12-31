// Interactions between two steering units (SimJP.exe).
#ifndef ASTEERINTERACTIONS_H
#define ASTEERINTERACTIONS_H
#include "TManagedPtr.h"
#include "ASteerInteractionNode.h"
#include "AAnimatableObject.h"
#include "TObject.h"
#include "TArray.h"
#include "TNodeList.h"
#include "AVisitorInteractionNode.h"

class ASaveData;
class AActiveUnit;

class AUnit;
class AVisitorInterface;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ARoadPairInteractionNode : public AVisitorInteractionNode
{
    TOSHI_DECLARE_CLASS(ARoadPairInteractionNode)

public:
    virtual bool Initialise(const PProperties* properties);
    virtual ASteerInteraction* CheckForNewInteraction(ASteer* steer);

private:
    enum AnimType                           // names: guess (the mood of a visitor picks one of the animations)
    {
        ANIM_GREET,
        ANIM_SPECIAL,
        ANIM_NONE
    };

    static AnimType __stdcall GetVisitorAnimType(AVisitorInterface* visitor);

    /* 0x44 */ ANamedAnimation m_aoFirstAnimations[2];    // the way there and standing; names: string "spcl_h_gr1", "spcl_s_gr1" (Initialise)
    /* 0x5C */ ANamedAnimation m_aoSecondAnimations[2];
};

class __declspec(dllexport) ARoadRestAddonInteractionNode : public ASteerInteractionNode
{
    TOSHI_DECLARE_CLASS(ARoadRestAddonInteractionNode)

public:
    ARoadRestAddonInteractionNode() {}
    virtual bool Initialise(const PProperties* properties);
    virtual ASteerInteraction* CheckForNewInteraction(ASteer* steer);

private:
    /* 0x10 */ ANamedAnimation m_oAnimation;
    /* 0x1C */ float m_fForwardStopDist;         // name: string "ForwardStopDist"
};

class ASteerInteraction : public Toshi::TObject, public Toshi::TRefCountBase
{
    TOSHI_DECLARE_CLASS(ASteerInteraction)

public:
    ASteerInteraction(ASteerInteractionNode* node, ASteer* steer);
    virtual ~ASteerInteraction();
    virtual void Update(float deltaTime, ASteer* steer) = 0;
    virtual bool IsFinished(ASteer* steer) = 0;
    virtual void CancelInteraction(ASteer* steer);

public:
protected:
    /* 0x08 */ ASteerInteractionNode* m_pNode;     // told when this interaction is destroyed

public:
    bool UpdateCheckFinished(float deltaTime, ASteer* steer);
};

class ASingleAnimInteraction : public ASteerInteraction
{
    TOSHI_DECLARE_CLASS(ASingleAnimInteraction)

public:
    virtual ~ASingleAnimInteraction();
    virtual bool IsFinished(ASteer* steer);
    virtual void CancelInteraction(ASteer* steer);

private:
    /* 0x0C */ ANamedAnimation m_oAnimation;
    /* 0x18 */ unsigned char m_unk18[0x10];
    /* 0x28 */ int m_iState;                    // name: guess (like ARoadAddonInteraction; CancelInteraction ends it)
    /* 0x2C */ float m_unk2C;
};

class ASteerInteractionManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerInteractionManager)

public:
    ASteerInteractionManager();
    bool Create();
    virtual ~ASteerInteractionManager();
    bool CheckForNewInteractionAtRoadPoint(ASteer* steer);

private:
    bool CheckForNewInteractionAux(Toshi::TNodeList<ASteerInteractionNode>& nodes, ASteer* steer);

    /* 0x04 */ Toshi::TNodeList<ASteerInteractionNode> m_oNodes;
    /* 0x14 */ float m_unk14;
    /* 0x18 */ float m_unk18;
    /* 0x1C */ Toshi::TNodeList<ASteerInteractionNode> m_oRoadPointNodes; // name: caller (CheckForNewInteractionAtRoadPoint)

public:
    bool CheckForNewInteraction(ASteer* steer);
    void Update(float deltaTime);
};

#endif

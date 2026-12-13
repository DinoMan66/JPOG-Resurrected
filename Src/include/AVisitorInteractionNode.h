// AVisitorInteractionNode (SimJP.exe): a node where visitors interact.
#ifndef AVISITORINTERACTIONNODE_H
#define AVISITORINTERACTIONNODE_H
#include "TObject.h"

class ASteerInteraction;

using Toshi::TClass;
using Toshi::TObject;

class AVisitorInteractionNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVisitorInteractionNode)

public:
    virtual void InteractionDestroyed(ASteerInteraction* interaction);

protected:
    virtual void HaveCreatedNewInteraction();

private:
    /* 0x04 */ unsigned char m_unk04[0x34];
    /* 0x38 */ int m_iNumInteractions;
    /* 0x3C */ float m_fLastInteractionTime;
};

#endif

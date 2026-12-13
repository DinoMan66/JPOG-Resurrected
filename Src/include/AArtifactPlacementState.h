// AArtifactPlacementState (SimJP.exe): the state of placing an artifact.
#ifndef AARTIFACTPLACEMENTSTATE_H
#define AARTIFACTPLACEMENTSTATE_H
#include "AScrollingState.h"
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AArtifactPlacementState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AArtifactPlacementState)

protected:
    virtual void DeployArtifact_DinoFunBall(const Toshi::TVector2& position);
    virtual void DeployArtifact_DinoChewToy(const Toshi::TVector2& position);

public:
    AArtifactPlacementState(int type);
    virtual ~AArtifactPlacementState();

private:
    /* 0x60 */ int m_unk60;
    /* 0x64 */ int m_unk64;
    /* 0x68 */ unsigned char m_unk68[8];
    /* 0x70 */ bool m_unk70;
};

#endif

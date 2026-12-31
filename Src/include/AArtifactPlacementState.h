// AArtifactPlacementState (SimJP.exe): the state of placing an artifact.
#ifndef AARTIFACTPLACEMENTSTATE_H
#define AARTIFACTPLACEMENTSTATE_H
#include "AScrollingState.h"
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TTerrainDecal;
}

class AArtifactPlacementState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AArtifactPlacementState)


public:
    AArtifactPlacementState(int type);
    virtual ~AArtifactPlacementState();

private:
    /* 0x60 */ int m_unk60;
    enum
    {
        FLAG_VALIDPOSITION = 1,                       // name: caller (OnActivate)
        FLAG_POSITIONCHANGED = 2                      // name: caller (Render)
    };

public:
    static bool __stdcall IsPositionValid(const Toshi::TVector2& position);
private:

    /* 0x64 */ Toshi::TTerrainDecal* m_pPositionDecal; // name: caller (RemovePositionDecal)
    /* 0x68 */ Toshi::TVector2 m_oPosition;            // name: caller (ProcessDeployCommand)
    /* 0x70 */ unsigned char m_ucFlags;
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

public:
    virtual void Render();

    // virtual functions in the original vtable order
protected:
    virtual void SetPositionDecal(const Toshi::TVector2& position, Toshi::TVector3& decalPosition);
    virtual void RemovePositionDecal();
    virtual void ProcessDeployCommand();
    virtual void DeployArtifact_HerbivoreLure(const Toshi::TVector2& position);
    virtual void DeployArtifact_CarnivoreLure(const Toshi::TVector2& position);
    virtual void DeployArtifact_DinoChewToy(const Toshi::TVector2& position);
    virtual void DeployArtifact_DinoFunBall(const Toshi::TVector2& position);
};

#endif

// ASecurityCameraState (SimJP.exe): the state in which the player looks through a security camera.
#ifndef ASECURITYCAMERASTATE_H
#define ASECURITYCAMERASTATE_H
#include "AMiniGameState.h"
#include "TObject.h"

class ASecurityCameraComponent;

using Toshi::TClass;
using Toshi::TObject;

class ASecurityCameraState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(ASecurityCameraState)

public:
    enum CameraViewState { };

protected:
    bool IsRecordIconOn();
    void SetCameraViewState(ASecurityCameraState::CameraViewState state);
    ASecurityCameraComponent* GetCameraComponent();

private:
    void ToggleRecordIcon();

private:
    /* 0x780 */ ASecurityCameraComponent* m_pCameraComponent;
    /* 0x784 */ CameraViewState m_eCameraViewState;
    /* 0x788 */ bool m_bRecordIconOn;

protected:
    bool IsCameraViewState(ASecurityCameraState::CameraViewState state);

public:
    ASecurityCameraState(AUnit* unit);
    virtual ~ASecurityCameraState();
};

#endif

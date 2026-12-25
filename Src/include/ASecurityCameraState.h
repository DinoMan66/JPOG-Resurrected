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
    friend class ATurretControlState;
    TOSHI_DECLARE_CLASS(ASecurityCameraState)

public:
    enum CameraViewState { };

protected:
    __declspec(dllexport) bool IsRecordIconOn()
    {
        return m_bRecordIconOn;
    }
    __declspec(dllexport) void SetCameraViewState(ASecurityCameraState::CameraViewState state)
    {
        m_eCameraViewState = state;
    }
    __declspec(dllexport) ASecurityCameraComponent* GetCameraComponent()
    {
        return m_pCameraComponent;
    }

private:
    void ToggleRecordIcon();

private:
    /* 0x780 */ ASecurityCameraComponent* m_pCameraComponent;
    /* 0x784 */ CameraViewState m_eCameraViewState;
    /* 0x788 */ bool m_bRecordIconOn;
    /* 0x78C */ float m_unk78C;
    /* 0x790 */ Toshi::TGUITextureSection* m_apOverlays[2];     // name: caller (LoadOverlayTextures)
    static const char* sm_caOverlayTextureNames[];

protected:
    __declspec(dllexport) bool IsCameraViewState(ASecurityCameraState::CameraViewState state)
    {
        if (m_eCameraViewState == state)
        {
            return true;
        }
        return false;
    }

public:
    ASecurityCameraState(AUnit* unit);
    ASecurityCameraState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~ASecurityCameraState();

protected:
    virtual void AttachScopeCamera();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

protected:
    virtual bool ProcessInput_View(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool OnGUIPaint(Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);

private:
    void AutomaticCameraControl(float);
    void LoadOverlayTextures();

public:
    static const Toshi::TCString sm_sCameraLocatorName;
};

#endif

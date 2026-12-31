// AMiniSafariState (SimJP.exe): the safari mini game.
#ifndef AMINISAFARISTATE_H
#define AMINISAFARISTATE_H
#include "AMiniGameState.h"
#include "AJeepsLeftHUDElement.h"
#include "TObject.h"

#include "AMessagePopupState.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AMiniSafariState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniSafariState)

protected:
    virtual bool IsValidTarget(AUnit* unit) const;

private:
    // In-class inlines: the original never calls them out of line.
    __declspec(dllexport) bool IsFlagged(const unsigned short& flag)
    {
        return (m_usFlags & flag) != 0;
    }
    __declspec(dllexport) void SetFlag(const unsigned short& flag, bool enable)
    {
        if (enable)
        {
            m_usFlags |= flag;
        }
        else
        {
            m_usFlags &= ~flag;
        }
    }

private:
    /* 0x780 */ Toshi::TManagedPtr<AUnitProxy> m_oUnk780;
    /* 0x784 */ float m_unk784;
    /* 0x788 */ int m_unk788;
    /* 0x78C */ int m_unk78C;
    /* 0x790 */ int m_unk790;
    /* 0x794 */ int m_unk794;
    /* 0x798 */ unsigned short m_usFlags;
    /* 0x79C */ AJeepsLeftHUDElement m_oJeepsLeftHud;       // name: caller (constructor)

    static const Toshi::TCString sm_sCameraLocatorName;

    void ReturnToGame();
    bool PushOutOfGeometry();
    bool FindEmptyUISquare(const Toshi::TVector3& position, unsigned int& x, unsigned int& z);

public:
    AMiniSafariState(Toshi::TManagedPtr<AUnitProxy> unit);
    AMiniSafariState(AUnit* unit);
    virtual ~AMiniSafariState();

private:
    /* 0x7EC */ Toshi::TListener<AMiniSafariState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oAbandonListener;   // name: caller (OnAbandonMessage)

public:
    void CheatEnableShootMode(const bool& enable);
    virtual void OnDeactivate();

private:
    virtual void ClearState_TakePhoto();
    virtual void ClearState_UserDriveVehicle();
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
    virtual AParam SetMiniGameParam(Toshi::TCString const &, AParams const &, AParams &);

private:
    virtual void SetState_Shoot();

private:
    virtual void ClearState_Shoot();

private:
    virtual void SetState_UserDriveVehicle();

private:
    virtual void SetState_TakePhoto();

protected:
    virtual bool ProcessInput_UserDriveVehicle(Toshi::TInputInterface::InputEvent const *, AInputMap *);

private:
    virtual void UpdateRadar();

private:
    void HideAllHUDElements();

protected:
    void UpdateShootStateContextButtons();

private:
    void SetCameraToReverseAngle(const Toshi::TInputInterface::EventType& event);

private:
    static bool __stdcall OnAbandonMessage(AMiniSafariState* safari, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);

private:
    bool IsJeepStationary();
    void ProcessRescueCommand();
    static float sm_fVisitorsRescueRange;
};

#endif

// ACameraManager (SimJP.exe): the manager of the game cameras.
#ifndef ACAMERAMANAGER_H
#define ACAMERAMANAGER_H
#include "TCString.h"
#include "ATargetController.h"
#include "TObject.h"

class ACamera;

using Toshi::TClass;
using Toshi::TObject;

class ACameraManager : public ATargetController
{
    TOSHI_DECLARE_CLASS(ACameraManager)

public:
    static ACameraManager* __stdcall GetCameraManager();
    ACamera* GetActiveCamera() const;

private:
    /* 0x24 */ ACamera* m_pActiveCamera;

public:
    ACameraManager();
    virtual ~ACameraManager();

    virtual void RequestTargetPosition(ATarget& target) const;
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    virtual bool OnUpdate(float deltaTime);
protected:
    virtual bool OnCreate();

protected:
    virtual void OnActivate();

protected:
    virtual void OnDeactivate();

public:
    bool SetCameraType(Toshi::TClass const *);
    bool SetCameraType(Toshi::TCString const &);

protected:
    ACamera * CreateCamera(Toshi::TClass const *);

private:
    static ACamera* sm_poDefaultCamera;
protected:
    void SetActiveCamera(ACamera *);
private:

public:
    bool SetDefaultCamera();

protected:
    void DeleteCamera(ACamera* camera);

protected:
    void SetMRUCamera(ACamera*);
};

#endif

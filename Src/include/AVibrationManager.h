// AVibrationManager (SimJP.exe): the manager of controller vibration.
#ifndef AVIBRATIONMANAGER_H
#define AVIBRATIONMANAGER_H
#include "TInputInterface.h"
#include "TNodeList.h"
#include "TObject.h"
#include "TTask.h"
#include "TVector.h"
#include "AInputHandler.h"

class AOptions;
class AOptionLoadEvent;

using Toshi::TClass;
using Toshi::TObject;

// One vibration of the controller.
class AVibration : public Toshi::TNodeList<AVibration>::TNode
{
public:
    AVibration();
    ~AVibration() {}
    void f668790(const Toshi::TVector4& position, float strength, float duration, float unk28, float unk2C, int type);

private:
    /* 0x0C */ Toshi::TVector4 m_oPosition;
    /* 0x1C */ float m_unk1C;
    /* 0x20 */ float m_unk20;
    /* 0x24 */ float m_unk24;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ float m_unk2C;
    /* 0x30 */ float m_unk30;
    /* 0x34 */ int m_unk34;
};

class AVibrationManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AVibrationManager)

public:
    AVibrationManager();
    virtual ~AVibrationManager();

public:
    static AVibrationManager* ms_pVibrationManager;

    static AVibrationManager* GetVibrationManager();
    void AddVibration(const Toshi::TVector4& position, float strength, float duration, float unk28, float unk2C, int type);
    void RemoveAllVibrations();
    void SetFeelerPosition(const Toshi::TVector4& position);
    bool DeserialiseOptions(AOptions& options);
    bool SerialiseOptions(AOptions& options);

private:
    /* 0x24 */ Toshi::TVector4 m_oFeelerPosition;

private:
    enum
    {
        NUM_VIBRATIONS = 128
    };

    /* 0x34 */ Toshi::TInputDeviceController* m_pController;     // name: caller (OnControllerChange)
    /* 0x38 */ float m_fStrength;                                // name: caller (OnActivate passes it to SetVibration)
    /* 0x3C */ AVibration* m_pVibrations;
    /* 0x40 */ Toshi::TNodeList<AVibration> m_oVibrations;       // names: caller (AddVibration)
    /* 0x50 */ Toshi::TNodeList<AVibration> m_oFreeVibrations;
    /* 0x60 */ Toshi::TListener<AVibrationManager, AInputHandler, AInputHandler::ControllerChangeEvent> m_oControllerChangeListener;
    /* 0x74 */ Toshi::TListener<AVibrationManager, AOptions, AOptionLoadEvent> m_oOptionLoadListener;
    static bool __stdcall OnOptionLoad(AVibrationManager* manager, AOptions* options, AOptionLoadEvent* event);

public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    static bool __stdcall OnControllerChange(AVibrationManager* manager, AInputHandler* handler, AInputHandler::ControllerChangeEvent* event);
};

#endif

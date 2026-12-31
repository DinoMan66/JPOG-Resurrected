// AInputHandler (SimJP.exe): the task that hands the input events to the game. Its class is not exported; only the task base is known
// (ARootTask::OnActivate and OnChildDied treat it as a task).
#ifndef AINPUTHANDLER_H
#define AINPUTHANDLER_H
#include "TTask.h"

namespace Toshi { class TInputDevice; class TInputDeviceKeyboard; class TInputInterface; }

class AInputMap;

class AInputHandler : public Toshi::TTask
{
public:
    static Toshi::TClass m_sClass;

    class ControllerChangeEvent
    {
    public:
        /* 0x00 */ int m_unk00;
        /* 0x04 */ Toshi::TInputDevice* m_pController;      // name: caller (AVibrationManager::OnControllerChange)
    };

private:
    /* 0x24 */ unsigned char m_unk24[0x5C];

public:
    /* 0x80 */ Toshi::TEmitter<AInputHandler, ControllerChangeEvent> m_oControllerChangeEmitter;    // name: caller (AVibrationManager::OnCreate)

    void f667e70(Toshi::TInputDevice* device);       // makes the device the active one; name unknown

public:
    AInputMap* f667e20();       // not exported; returns the input map, the member at 0x54
    Toshi::TInputInterface* f667e60();       // not exported; returns the input interface at 0x24
    Toshi::TInputDeviceKeyboard* f667e40();       // not exported; name unknown
};

#endif

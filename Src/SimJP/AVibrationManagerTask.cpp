// AVibrationManager: the task that lets the controller vibrate.
#include "AVibrationManager.h"
#include "AApplication.h"
#include "AInputHandler.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AVibrationManager::AVibrationManager() : m_oFeelerPosition(Toshi::TVector4::VEC_ZERO), m_pController(0), m_fStrength(0.0f), m_pVibrations(0)
{
    ms_pVibrationManager = this;
}

AVibrationManager::~AVibrationManager()
{
    ms_pVibrationManager = 0;
}

bool AVibrationManager::OnCreate()
{
    m_pVibrations = new AVibration[NUM_VIBRATIONS];
    for (int i = 0; i < NUM_VIBRATIONS; i++)
    {
        m_oFreeVibrations.InsertTail(&m_pVibrations[i]);
    }
    m_oControllerChangeListener.Connect(&g_oTheApp.GetRootTask()->GetInputSystem()->m_oControllerChangeEmitter, this, OnControllerChange, 0);
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    return Toshi::TTask::OnCreate();
}

void AVibrationManager::OnDestroy()
{
    while (!m_oFreeVibrations.IsEmpty())
    {
        m_oFreeVibrations.RemoveHead();
    }
    while (!m_oVibrations.IsEmpty())
    {
        m_oVibrations.RemoveHead();
    }
    delete[] m_pVibrations;
    m_oOptionLoadListener.Disconnect();
    Toshi::TTask::OnDestroy();
}

void AVibrationManager::OnActivate()
{
    if (m_pController)
    {
        m_pController->SetVibration(static_cast<Toshi::TInputDeviceController::VIBRATION_ACTUATOR>(0), m_fStrength);
    }
    Toshi::TTask::OnActivate();
}

void AVibrationManager::OnDeactivate()
{
    if (m_pController)
    {
        m_pController->SetVibration(static_cast<Toshi::TInputDeviceController::VIBRATION_ACTUATOR>(0), 0.0f);
    }
    Toshi::TTask::OnDeactivate();
}

void AVibrationManager::AddVibration(const Toshi::TVector4& position, float strength, float duration, float unk28, float unk2C, int type)
{
    if (!m_oFreeVibrations.IsEmpty())
    {
        AVibration* vibration = m_oFreeVibrations.RemoveHead();
        vibration->f668790(position, strength, duration, unk28, unk2C, type);
        m_oVibrations.InsertTail(vibration);
    }
}

void AVibrationManager::RemoveAllVibrations()
{
    m_oFreeVibrations.Append(m_oVibrations);
    m_fStrength = 0.0f;
    if (m_pController)
    {
        m_pController->SetVibration(static_cast<Toshi::TInputDeviceController::VIBRATION_ACTUATOR>(0), 0.0f);
        m_pController->SetVibration(static_cast<Toshi::TInputDeviceController::VIBRATION_ACTUATOR>(1), 0.0f);
    }
}

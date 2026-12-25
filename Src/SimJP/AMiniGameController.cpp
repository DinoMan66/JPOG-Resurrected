// AMiniGameController
#include "AMission.h"
#include "ARegisteredClasses.h"
#include "ASaveData.h"
#include "AParkManager.h"

extern unsigned char g_852d40;




void __stdcall AMiniGameController::DeinitialiseStatic()
{
}

void __stdcall AMiniGameController::InitialiseStatic()
{
}

Toshi::TClass& AMiniGameController::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AMiniGameController::CreateObjectInPlace(void* memory)
{
    return new (memory) AMiniGameController;
}

Toshi::TObject* __stdcall AMiniGameController::CreateObject()
{
    return new AMiniGameController;
}

bool __stdcall AMiniGameController::OnMiniGameEvent(AMiniGameController*, AMiniGameState*, AMiniGameState::MiniGameEvent*)
{
    return true;
}

void AMiniGameController::ToggleCheatVehicleShootMode()
{
    if (g_852d40 & 1)
        g_852d40 &= ~1;
    else
        g_852d40 |= 1;
}

bool AMiniGameController::Serialise(ASaveData& data)
{
    if (AParkManager::GetParkManager()->SaveAsMission() == true)
    {
        m_oParamLists.DeleteAll();
    }
    data.f692220(m_oParamLists);
    return true;
}

bool AMiniGameController::Deserialise(ASaveData& data)
{
    m_oParamLists.DeleteAll();
    if (data.GetClassVersionMajor(m_sClass) >= 4)
    {
        data.f691f40(m_oParamLists);
    }
    return true;
}

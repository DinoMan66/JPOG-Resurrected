// AOptionLogic: the logic behind the options screen.
#include "AOptionLogic.h"
#include "TNewDelete.h"

extern AOptionLogic::ASetupMode g_8b87e0[];

TOSHI_DEFINE_CLASS_FUNCTIONS(AOptionLogic)

int AOptionLogic::GetEnumeratedModeCount() const
{
    return ms_iEnumeratedModeCount;
}

int AOptionLogic::ms_iEnumeratedModeCount;

AOptionLogic::ASetupMode& AOptionLogic::GetEnumeratedMode(unsigned int mode)
{
    return g_8b87e0[mode];
}

bool AOptionLogic::SetOption(OPTION option, float value)
{
    AOptionSetting setting;
    AOptionSetting result;
    setting.m_eOption = option;
    setting.m_fValue = value;
    return AttemptOptionSet(setting, result);
}

bool AOptionLogic::GetOption(OPTION option, float& value)
{
    AOptionSetting setting;
    setting.m_eOption = option;
    OptionGet(setting);
    value = setting.m_fValue;
    return setting.m_unk04;
}

bool AOptionLogic::SetOption(OPTION option, LMH value)
{
    AOptionSetting setting;
    AOptionSetting result;
    setting.m_eOption = option;
    setting.m_eLevel = value;
    return AttemptOptionSet(setting, result);
}

bool AOptionLogic::GetOption(OPTION option, LMH& value)
{
    AOptionSetting setting;
    setting.m_eOption = option;
    OptionGet(setting);
    value = setting.m_eLevel;
    return setting.m_unk04;
}

bool AOptionLogic::SetOption(OPTION option, bool value)
{
    AOptionSetting setting;
    AOptionSetting result;
    setting.m_eOption = option;
    setting.m_bValue = value;
    return AttemptOptionSet(setting, result);
}

bool AOptionLogic::GetOption(OPTION option, bool& value)
{
    AOptionSetting setting;
    setting.m_eOption = option;
    OptionGet(setting);
    value = setting.m_bValue;
    return setting.m_unk04;
}

bool AOptionLogic::SetOption(OPTION option, AScreenRes& value)
{
    AOptionSetting setting;
    AOptionSetting result;
    setting.m_eOption = option;
    setting.m_oScreenRes = value;
    return AttemptOptionSet(setting, result);
}

bool AOptionLogic::GetOption(OPTION option, AScreenRes& value)
{
    AOptionSetting setting;
    setting.m_eOption = option;
    OptionGet(setting);
    value = setting.m_oScreenRes;
    return setting.m_unk04;
}

void AOptionLogic::AddMode(unsigned int a, unsigned int b, unsigned int c)
{
    g_8b87e0[ms_iEnumeratedModeCount].m_unk00 = a;
    g_8b87e0[ms_iEnumeratedModeCount].m_unk04 = b;
    g_8b87e0[ms_iEnumeratedModeCount].m_unk08 = c;
    ms_iEnumeratedModeCount++;
}

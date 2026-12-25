// AOptionLogic: the logic behind the options screen.
#include "AOptionLogic.h"
#include "TNewDelete.h"
#include "TTerrainShader.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AOptionLogic)

unsigned int AOptionLogic::s_ui32ModeCount;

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
    s_aEnumeratedModeArray[s_ui32ModeCount].m_unk00 = a;
    s_aEnumeratedModeArray[s_ui32ModeCount].m_unk04 = b;
    s_aEnumeratedModeArray[s_ui32ModeCount].m_unk08 = c;
    s_ui32ModeCount++;
}

void AOptionLogic::SaveOptions(State& state)
{
    AOptionSetting screenRes;
    screenRes.m_eOption = static_cast<OPTION>(0);
    OptionGet(screenRes);
    state.m_oScreenRes = screenRes.m_oScreenRes;

    AOptionSetting option1;
    option1.m_eOption = static_cast<OPTION>(1);
    OptionGet(option1);
    state.m_eOption1 = option1.m_eLevel;

    AOptionSetting option2;
    option2.m_eOption = static_cast<OPTION>(2);
    OptionGet(option2);
    state.m_eOption2 = option2.m_eLevel;

    AOptionSetting option3;
    option3.m_eOption = static_cast<OPTION>(3);
    OptionGet(option3);
    state.m_eOption3 = option3.m_eLevel;

    AOptionSetting option4;
    option4.m_eOption = static_cast<OPTION>(4);
    OptionGet(option4);
    state.m_eOption4 = option4.m_eLevel;

    AOptionSetting option5;
    option5.m_eOption = static_cast<OPTION>(5);
    OptionGet(option5);
    state.m_eOption5 = option5.m_eLevel;

    AOptionSetting option6;
    option6.m_eOption = static_cast<OPTION>(6);
    OptionGet(option6);
    state.m_eOption6 = option6.m_eLevel;

    AOptionSetting option9;
    option9.m_eOption = static_cast<OPTION>(9);
    OptionGet(option9);
    state.m_bOption9 = option9.m_bValue;

    AOptionSetting option10;
    option10.m_eOption = static_cast<OPTION>(10);
    OptionGet(option10);
    state.m_eOption10 = option10.m_eLevel;

    AOptionSetting option11;
    option11.m_eOption = static_cast<OPTION>(11);
    OptionGet(option11);
    state.m_eOption11 = option11.m_eLevel;

    AOptionSetting option12;
    option12.m_eOption = static_cast<OPTION>(12);
    OptionGet(option12);
    state.m_eOption12 = option12.m_eLevel;

    AOptionSetting option7;
    option7.m_eOption = static_cast<OPTION>(7);
    OptionGet(option7);
    state.m_bOption7 = option7.m_bValue;
}

void AOptionLogic::LoadOptions(State& state)
{
    AOptionSetting screenRes;
    AOptionSetting screenResResult;
    screenRes.m_eOption = static_cast<OPTION>(0);
    screenRes.m_oScreenRes = state.m_oScreenRes;
    AttemptOptionSet(screenRes, screenResResult);

    AOptionSetting option1;
    AOptionSetting option1Result;
    option1.m_eOption = static_cast<OPTION>(1);
    option1.m_eLevel = state.m_eOption1;
    AttemptOptionSet(option1, option1Result);

    AOptionSetting option2;
    AOptionSetting option2Result;
    option2.m_eOption = static_cast<OPTION>(2);
    option2.m_eLevel = state.m_eOption2;
    AttemptOptionSet(option2, option2Result);

    AOptionSetting option3;
    AOptionSetting option3Result;
    option3.m_eOption = static_cast<OPTION>(3);
    option3.m_eLevel = state.m_eOption3;
    AttemptOptionSet(option3, option3Result);

    AOptionSetting option4;
    AOptionSetting option4Result;
    option4.m_eOption = static_cast<OPTION>(4);
    option4.m_eLevel = state.m_eOption4;
    AttemptOptionSet(option4, option4Result);

    AOptionSetting option5;
    AOptionSetting option5Result;
    option5.m_eOption = static_cast<OPTION>(5);
    option5.m_eLevel = state.m_eOption5;
    AttemptOptionSet(option5, option5Result);

    AOptionSetting option6;
    AOptionSetting option6Result;
    option6.m_eOption = static_cast<OPTION>(6);
    option6.m_eLevel = state.m_eOption6;
    AttemptOptionSet(option6, option6Result);

    AOptionSetting option9;
    AOptionSetting option9Result;
    option9.m_eOption = static_cast<OPTION>(9);
    option9.m_bValue = state.m_bOption9;
    AttemptOptionSet(option9, option9Result);

    AOptionSetting option10;
    AOptionSetting option10Result;
    option10.m_eOption = static_cast<OPTION>(10);
    option10.m_eLevel = state.m_eOption10;
    AttemptOptionSet(option10, option10Result);

    AOptionSetting option11;
    AOptionSetting option11Result;
    option11.m_eOption = static_cast<OPTION>(11);
    option11.m_eLevel = state.m_eOption11;
    AttemptOptionSet(option11, option11Result);

    AOptionSetting option12;
    AOptionSetting option12Result;
    option12.m_eOption = static_cast<OPTION>(12);
    option12.m_eLevel = state.m_eOption12;
    AttemptOptionSet(option12, option12Result);

    AOptionSetting option7;
    AOptionSetting option7Result;
    option7.m_eOption = static_cast<OPTION>(7);
    option7.m_bValue = state.m_bOption7;
    AttemptOptionSet(option7, option7Result);
}

void AOptionLogic::GetCurrentOptionMax(AOptionSetting& setting)
{
    GetCurrentOptionMax(setting);
    Toshi::TTerrainShader* terrainShader;
    Toshi::TGrassShader* grassShader;
    Toshi::TSkinShader* skinShader;
    GetShaders(terrainShader, grassShader, skinShader);
    if (setting.m_eOption == static_cast<OPTION>(8))
    {
        setting.m_bValue = true;
        if (!terrainShader->IsHighEndTerrain())
        {
            setting.m_unk04 = false;
        }
        else
        {
            setting.m_unk04 = terrainShader->IsCapableHighEndWater();
        }
    }
}

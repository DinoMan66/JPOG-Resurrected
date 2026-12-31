// AOptionLogic: the logic behind the options screen.
#include "AOptionLogic.h"
#include "TNewDelete.h"
#include "TTerrainShader.h"
#include "TMath.h"
#include "TRenderD3DInterface.h"
#include "TSkinShaderD3D.h"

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

// The highest value of an option that the hardware can show
void AOptionLogic::GetOptionMax(AOptionSetting& setting)
{
    Toshi::TTerrainShader* terrainShader;
    Toshi::TGrassShader* grassShader;
    Toshi::TSkinShader* skinShader;
    GetShaders(terrainShader, grassShader, skinShader);
    switch (setting.m_eOption)
    {
    case 0:
        setting.m_unk04 = true;
        setting.m_eLevel = LMH_HIGH;
        break;
    case 1:
        setting.m_unk04 = true;
        setting.m_eLevel = LMH_HIGH;
        break;
    case 2:
        setting.m_unk04 = true;
        setting.m_eLevel = LMH_HIGH;
        break;
    case 3:
        if (terrainShader->IsCapableHighEndTerrain())
        {
            setting.m_eLevel = LMH_HIGH;
        }
        else if (!terrainShader->IsCapableTerrainDetailPass())
        {
            setting.m_eLevel = LMH_LOW;
        }
        else
        {
            setting.m_eLevel = LMH_MEDIUM;
        }
        m_eTerrainQuality = Toshi::TMath::Min(setting.m_eLevel, m_eTerrainQuality);
        setting.m_unk04 = true;
        break;
    case 5:
        setting.m_unk04 = true;
        setting.m_eLevel = LMH_HIGH;
        break;
    case 6:
        setting.m_unk04 = true;
        setting.m_eLevel = LMH_HIGH;
        break;
    case 7:
        setting.m_bValue = true;
        setting.m_unk04 = grassShader->IsCapableGrass(terrainShader);
        break;
    case 8:
        setting.m_bValue = true;
        setting.m_unk04 = terrainShader->IsCapableHighEndWater();
        break;
    case 9:
        setting.m_bValue = true;
        setting.m_unk04 = true;
        break;
    case 10:
        setting.m_fValue = 1.0f;
        setting.m_unk04 = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer())->IsCapableColourCorrection();
        break;
    case 11:
        setting.m_fValue = 1.0f;
        setting.m_unk04 = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer())->IsCapableColourCorrection();
        break;
    case 12:
        setting.m_fValue = 1.0f;
        setting.m_unk04 = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer())->IsCapableColourCorrection();
        break;
    case 13:
        setting.m_bValue = true;
        setting.m_unk04 = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer())->IsCapableColourCorrection();
        break;
    }
}

void AOptionLogic::OptionGet(AOptionSetting& setting)
{
    Toshi::TTerrainShader* terrainShader;
    Toshi::TGrassShader* grassShader;
    Toshi::TSkinShader* skinShader;
    GetShaders(terrainShader, grassShader, skinShader);
    switch (setting.m_eOption)
    {
    case 0:
        setting.m_oScreenRes = m_oScreenRes;
        setting.m_unk04 = true;
        break;
    case 1:
        setting.m_eLevel = m_eTextureQuality;
        setting.m_unk04 = true;
        break;
    case 2:
        setting.m_eLevel = m_eTerrainDetail;
        setting.m_unk04 = true;
        break;
    case 3:
        if (terrainShader->IsHighEndTerrain())
        {
            setting.m_eLevel = LMH_HIGH;
        }
        else if (!terrainShader->IsTerrainDetailPass())
        {
            setting.m_eLevel = LMH_LOW;
        }
        else
        {
            setting.m_eLevel = LMH_MEDIUM;
        }
        m_eTerrainQuality = setting.m_eLevel = Toshi::TMath::Min(setting.m_eLevel, m_eTerrainQuality);
        setting.m_unk04 = true;
        break;
    case 4:
        setting.m_eLevel = m_eModelQuality;
        setting.m_unk04 = true;
        break;
    case 5:
        setting.m_eLevel = m_eEffects;
        setting.m_unk04 = true;
        break;
    case 6:
        setting.m_eLevel = m_eDrawDistance;
        setting.m_unk04 = true;
        break;
    case 7:
        setting.m_bValue = grassShader->IsGrass();
        setting.m_unk04 = grassShader->IsCapableGrass(terrainShader);
        break;
    case 8:
        setting.m_bValue = terrainShader->IsHighEndWater();
        setting.m_unk04 = terrainShader->IsCapableHighEndWater();
        if (setting.m_unk04 == true)
        {
            setting.m_unk04 = terrainShader->IsHighEndTerrain();
        }
        break;
    case 9:
        setting.m_bValue = m_bWindowed;
        setting.m_unk04 = false;
        // falls into the next option, as the original does
    case 10:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        setting.m_unk04 = renderer->IsColourCorrection();
        setting.m_fValue = renderer->GetBrightness();
        break;
    }
    case 11:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        setting.m_unk04 = renderer->IsColourCorrection();
        setting.m_fValue = renderer->GetContrast();
        break;
    }
    case 12:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        setting.m_unk04 = renderer->IsColourCorrection();
        setting.m_fValue = renderer->GetGamma();
        break;
    }
    case 13:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        setting.m_unk04 = renderer->IsCapableColourCorrection();
        setting.m_bValue = renderer->IsColourCorrection();
        break;
    }
    }
}

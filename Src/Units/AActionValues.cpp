// Action and quality tables.
#include "AActionValues.h"

// The quality values, style and message of every action
AActionValues::AActionValues()
{
    m_aActions[0].m_afQualities[0] = 0.8f;
    m_aActions[0].m_afQualities[1] = 0.0f;
    m_aActions[0].m_afQualities[2] = 0.3f;
    m_aActions[0].m_eStyle = AActionStyle_0;
    m_aActions[0].m_iMessageId = 0x1069;
    m_aActions[1].m_afQualities[0] = 0.0f;
    m_aActions[1].m_afQualities[1] = 0.8f;
    m_aActions[1].m_afQualities[2] = 0.3f;
    m_aActions[1].m_eStyle = AActionStyle_0;
    m_aActions[1].m_iMessageId = 0x106a;
    m_aActions[2].m_afQualities[0] = 0.0f;
    m_aActions[2].m_afQualities[1] = 0.9f;
    m_aActions[2].m_afQualities[2] = 0.3f;
    m_aActions[2].m_eStyle = AActionStyle_1;
    m_aActions[2].m_iMessageId = 0x106b;
    m_aActions[3].m_afQualities[0] = 0.75f;
    m_aActions[3].m_afQualities[1] = 0.3f;
    m_aActions[3].m_afQualities[2] = 0.2f;
    m_aActions[3].m_eStyle = AActionStyle_0;
    m_aActions[3].m_iMessageId = 0x106c;
    m_aActions[4].m_afQualities[0] = 1.5f;
    m_aActions[4].m_afQualities[1] = 0.0f;
    m_aActions[4].m_afQualities[2] = 0.0f;
    m_aActions[4].m_eStyle = AActionStyle_0;
    m_aActions[4].m_iMessageId = 0x106d;
    m_aActions[5].m_afQualities[0] = 1.5f;
    m_aActions[5].m_afQualities[1] = 0.0f;
    m_aActions[5].m_afQualities[2] = 0.2f;
    m_aActions[5].m_eStyle = AActionStyle_0;
    m_aActions[5].m_iMessageId = 0x106e;
    m_aActions[6].m_afQualities[0] = 1.5f;
    m_aActions[6].m_afQualities[1] = 0.0f;
    m_aActions[6].m_afQualities[2] = 0.0f;
    m_aActions[6].m_eStyle = AActionStyle_0;
    m_aActions[6].m_iMessageId = 0x106e;
    m_aActions[7].m_afQualities[0] = 1.5f;
    m_aActions[7].m_afQualities[1] = 0.0f;
    m_aActions[7].m_afQualities[2] = 0.0f;
    m_aActions[7].m_eStyle = AActionStyle_0;
    m_aActions[7].m_iMessageId = 0x106e;
    m_aActions[8].m_afQualities[0] = 1.5f;
    m_aActions[8].m_afQualities[1] = 0.0f;
    m_aActions[8].m_afQualities[2] = 0.0f;
    m_aActions[8].m_eStyle = AActionStyle_0;
    m_aActions[8].m_iMessageId = 0x106e;
    m_aActions[9].m_afQualities[0] = 1.5f;
    m_aActions[9].m_afQualities[1] = 0.0f;
    m_aActions[9].m_afQualities[2] = 0.0f;
    m_aActions[9].m_eStyle = AActionStyle_0;
    m_aActions[9].m_iMessageId = 0x106f;
    m_aActions[10].m_afQualities[0] = 1.5f;
    m_aActions[10].m_afQualities[1] = 0.0f;
    m_aActions[10].m_afQualities[2] = 0.0f;
    m_aActions[10].m_eStyle = AActionStyle_0;
    m_aActions[10].m_iMessageId = 0x106d;
    m_aActions[11].m_afQualities[0] = 0.7f;
    m_aActions[11].m_afQualities[1] = 0.1f;
    m_aActions[11].m_afQualities[2] = 0.2f;
    m_aActions[11].m_eStyle = AActionStyle_0;
    m_aActions[11].m_iMessageId = 0x1070;
    m_aActions[12].m_afQualities[0] = 3.0f;
    m_aActions[12].m_afQualities[1] = 0.0f;
    m_aActions[12].m_afQualities[2] = 0.2f;
    m_aActions[12].m_eStyle = AActionStyle_0;
    m_aActions[12].m_iMessageId = 0x1071;
    m_aActions[13].m_afQualities[0] = 3.0f;
    m_aActions[13].m_afQualities[1] = 0.0f;
    m_aActions[13].m_afQualities[2] = 0.0f;
    m_aActions[13].m_eStyle = AActionStyle_0;
    m_aActions[13].m_iMessageId = 0x1071;
    m_aActions[14].m_afQualities[0] = 3.0f;
    m_aActions[14].m_afQualities[1] = 0.0f;
    m_aActions[14].m_afQualities[2] = 0.0f;
    m_aActions[14].m_eStyle = AActionStyle_0;
    m_aActions[14].m_iMessageId = 0x1071;
    m_aActions[15].m_afQualities[0] = 3.0f;
    m_aActions[15].m_afQualities[1] = 0.0f;
    m_aActions[15].m_afQualities[2] = 0.0f;
    m_aActions[15].m_eStyle = AActionStyle_0;
    m_aActions[15].m_iMessageId = 0x1071;
    m_aActions[16].m_afQualities[0] = 3.0f;
    m_aActions[16].m_afQualities[1] = 0.0f;
    m_aActions[16].m_afQualities[2] = 0.0f;
    m_aActions[16].m_eStyle = AActionStyle_0;
    m_aActions[16].m_iMessageId = 0x1072;
    m_aActions[17].m_afQualities[0] = 0.5f;
    m_aActions[17].m_afQualities[1] = 0.1f;
    m_aActions[17].m_afQualities[2] = 0.2f;
    m_aActions[17].m_eStyle = AActionStyle_0;
    m_aActions[17].m_iMessageId = 0x1073;
    m_aActions[18].m_afQualities[0] = 0.5f;
    m_aActions[18].m_afQualities[1] = 0.1f;
    m_aActions[18].m_afQualities[2] = 0.2f;
    m_aActions[18].m_eStyle = AActionStyle_0;
    m_aActions[18].m_iMessageId = 0x1073;
    m_aActions[19].m_afQualities[0] = 0.75f;
    m_aActions[19].m_afQualities[1] = 0.5f;
    m_aActions[19].m_afQualities[2] = 0.2f;
    m_aActions[19].m_eStyle = AActionStyle_0;
    m_aActions[19].m_iMessageId = 0x1074;
    m_aActions[20].m_afQualities[0] = 0.5f;
    m_aActions[20].m_afQualities[1] = 0.65f;
    m_aActions[20].m_afQualities[2] = 0.2f;
    m_aActions[20].m_eStyle = AActionStyle_1;
    m_aActions[20].m_iMessageId = 0x1075;
    m_aActions[21].m_afQualities[0] = 0.45f;
    m_aActions[21].m_afQualities[1] = 0.45f;
    m_aActions[21].m_afQualities[2] = 0.2f;
    m_aActions[21].m_eStyle = AActionStyle_1;
    m_aActions[21].m_iMessageId = 0x1076;
    m_aActions[22].m_afQualities[0] = 0.3f;
    m_aActions[22].m_afQualities[1] = 0.3f;
    m_aActions[22].m_afQualities[2] = 0.1f;
    m_aActions[22].m_eStyle = AActionStyle_1;
    m_aActions[22].m_iMessageId = 0x1077;
    m_aActions[23].m_afQualities[0] = 0.6f;
    m_aActions[23].m_afQualities[1] = 0.6f;
    m_aActions[23].m_afQualities[2] = 0.15f;
    m_aActions[23].m_eStyle = AActionStyle_1;
    m_aActions[23].m_iMessageId = 0x1078;
    m_aActions[24].m_afQualities[0] = 0.1f;
    m_aActions[24].m_afQualities[1] = 0.6f;
    m_aActions[24].m_afQualities[2] = 0.15f;
    m_aActions[24].m_eStyle = AActionStyle_0;
    m_aActions[24].m_iMessageId = 0x1079;
    m_aActions[25].m_afQualities[0] = 0.3f;
    m_aActions[25].m_afQualities[1] = 0.4f;
    m_aActions[25].m_afQualities[2] = 0.15f;
    m_aActions[25].m_eStyle = AActionStyle_0;
    m_aActions[25].m_iMessageId = 0x107a;
    m_aActions[26].m_afQualities[0] = 0.2f;
    m_aActions[26].m_afQualities[1] = 0.2f;
    m_aActions[26].m_afQualities[2] = 0.2f;
    m_aActions[26].m_eStyle = AActionStyle_1;
    m_aActions[26].m_iMessageId = 0x107b;
    m_aActions[27].m_afQualities[0] = 0.2f;
    m_aActions[27].m_afQualities[1] = 0.2f;
    m_aActions[27].m_afQualities[2] = 0.2f;
    m_aActions[27].m_eStyle = AActionStyle_1;
    m_aActions[27].m_iMessageId = 0x107c;
    m_aActions[28].m_afQualities[0] = 0.05f;
    m_aActions[28].m_afQualities[1] = 0.1f;
    m_aActions[28].m_afQualities[2] = 0.2f;
    m_aActions[28].m_eStyle = AActionStyle_0;
    m_aActions[28].m_iMessageId = 0x107d;
}

const Toshi::TCString& AActionValues::GetName(AActionTypes action)
{
    return scm_aActions[action];
}

AActionValues& AActionValues::GetActionValues()
{
    return sm_oSingleton;
}

int AActionValues::GetMessageId(AActionTypes action)
{
    return m_aActions[action].m_iMessageId;
}

AActionValues::AActionStyle AActionValues::GetStyle(AActionTypes action)
{
    return m_aActions[action].m_eStyle;
}

float AActionValues::GetValue(AActionTypes action, AQualities::QualityTypes quality)
{
    return m_aActions[action].m_afQualities[quality];
}

float AQualities::GetValue(QualityTypes type) const
{
    return m_afValues[type];
}

float AQualities::GetOONumTypes()
{
    return 1.0f / NUM_QUALITIES;
}

int __stdcall AActionValues::GetID(const char* name)
{
    for (int i = 0; i < NUM_ACTIONS; i++)
    {
        if (scm_aActions[i] == name)
        {
            return i;
        }
    }
    return -1;
}

// The mean of the three qualities, each at most 1
float AQualities::GetOverallScore() const
{
    return (GetValueCapped(0) + GetValueCapped(1) + GetValueCapped(2)) * (1.0f / 3.0f);
}

// AOptionLogic (SimJP.exe): the logic behind the options screen.
#ifndef AOPTIONLOGIC_H
#define AOPTIONLOGIC_H
#include "TObject.h"

namespace Toshi
{
class TTerrainShader;
class TGrassShader;
class TSkinShader;
}

using Toshi::TClass;
using Toshi::TObject;

class AOptionLogic : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AOptionLogic)

public:
    __declspec(dllexport) int GetEnumeratedModeCount() const
    {
        return s_ui32ModeCount;
    }

public:
    struct ASetupMode
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        unsigned int m_unk08;
    };
    __declspec(dllexport) ASetupMode& GetEnumeratedMode(unsigned int mode)
    {
        return s_aEnumeratedModeArray[mode];
    }

public:
    enum OPTION { };
    // Low, medium, high. names: guess, from the name of the type and the order in OptionGet
    enum LMH { LMH_LOW, LMH_MEDIUM, LMH_HIGH };

    struct AScreenRes
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        unsigned int m_unk08;
        unsigned int m_unk0C;
    };

    struct AOptionSetting
    {
        /* 0x00 */ OPTION m_eOption;
        /* 0x04 */ bool m_unk04;
        /* 0x08 */ union
        {
            float m_fValue;
            LMH m_eLevel;
            bool m_bValue;
            AScreenRes m_oScreenRes;
        };
    };

    // The options that the video dialog keeps to restore them. The members are named after the options. name: function (SaveOptions)
    struct State
    {
        /* 0x00 */ AScreenRes m_oScreenRes;
        /* 0x10 */ LMH m_eOption1;
        /* 0x14 */ LMH m_eOption2;
        /* 0x18 */ LMH m_eOption3;
        /* 0x1C */ LMH m_eOption4;
        /* 0x20 */ LMH m_eOption5;
        /* 0x24 */ LMH m_eOption6;
        /* 0x28 */ bool m_bOption9;
        /* 0x2C */ LMH m_eOption10;
        /* 0x30 */ LMH m_eOption11;
        /* 0x34 */ LMH m_eOption12;
        /* 0x38 */ bool m_bOption7;
    };
    void SaveOptions(State& state);
    void LoadOptions(State& state);

    bool SetOption(OPTION option, float value);
    bool SetOption(OPTION option, LMH value);
    bool SetOption(OPTION option, bool value);
    bool SetOption(OPTION option, AScreenRes& value);
    bool GetOption(OPTION option, float& value);
    bool GetOption(OPTION option, LMH& value);
    bool GetOption(OPTION option, bool& value);
    bool GetOption(OPTION option, AScreenRes& value);
    bool AttemptOptionSet(AOptionSetting& setting, AOptionSetting& result);
    void OptionGet(AOptionSetting& setting);

private:
    void AddMode(unsigned int a, unsigned int b, unsigned int c);
    bool ModeExists(unsigned int a, unsigned int b, unsigned int c);

    static unsigned int s_ui32ModeCount;
    static AScreenRes m_oScreenRes;
    static LMH m_eTextureQuality;
    static LMH m_eTerrainDetail;
    static LMH m_eTerrainQuality;
    static LMH m_eModelQuality;
    static LMH m_eEffects;
    static LMH m_eDrawDistance;
    static bool m_bWindowed;
    static ASetupMode s_aEnumeratedModeArray[];

public:
    void EnumerateModes();
    AOptionLogic();
    virtual ~AOptionLogic();

public:
    void GetCurrentOptionMax(AOptionSetting&);
    void GetOptionMax(AOptionSetting& setting);
    void GetShaders(Toshi::TTerrainShader*& terrainShader, Toshi::TGrassShader*& grassShader, Toshi::TSkinShader*& skinShader);
};

#endif

// AOptionLogic (SimJP.exe): the logic behind the options screen.
#ifndef AOPTIONLOGIC_H
#define AOPTIONLOGIC_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AOptionLogic : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AOptionLogic)

public:
    static int ms_iEnumeratedModeCount;

    int GetEnumeratedModeCount() const;

public:
    struct ASetupMode
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        unsigned int m_unk08;
    };
    ASetupMode& GetEnumeratedMode(unsigned int mode);

public:
    enum OPTION { };
    enum LMH { };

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

public:
    virtual ~AOptionLogic();
};

#endif

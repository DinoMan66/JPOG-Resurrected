// Table of the park's visitor/unit actions: per action three quality values, a style and a message.
#ifndef AACTIONVALUES_H
#define AACTIONVALUES_H
#include "TCString.h"
#include "TMath.h"

class ASaveData;
class AQualities
{
public:
    enum QualityTypes
    {
        QualityTypes_0
    };
    enum
    {
        NUM_QUALITIES = 3
    };

    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    AQualities();
    static float __stdcall GetOONumTypes();
    float GetValueCapped(int type) const;
    float GetValueCapped(QualityTypes type) const;
    unsigned int GetDinoSeenMask() const;

protected:
public:
    virtual ~AQualities();

protected:
    virtual float GetValue(QualityTypes type) const;

    float m_afValues[NUM_QUALITIES];
    /* 0x10 */ unsigned int m_uiDinoSeenMask;
};

class AActionValues
{
public:
    enum AActionTypes
    {
        NUM_ACTIONS = 29
    };
    enum AActionStyle
    {
        AActionStyle_0
    };

    static const Toshi::TCString& __stdcall GetName(AActionTypes action);
    static AActionValues& __stdcall GetActionValues();
    int GetMessageId(AActionTypes action);
    AActionStyle GetStyle(AActionTypes action);
    float GetValue(AActionTypes action, AQualities::QualityTypes quality);

private:
    struct Action
    {
        float m_afQualities[AQualities::NUM_QUALITIES];
        AActionStyle m_eStyle;
        int m_iMessageId;
    };

    Action m_aActions[NUM_ACTIONS];

    static const Toshi::TCString scm_aActions[];
    static AActionValues sm_oSingleton;

private:
    static Toshi::TCString ms_aoNames[NUM_ACTIONS];
};

#endif

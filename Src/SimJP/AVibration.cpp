// AVibration: one vibration of the controller.
#include "AVibrationManager.h"
#include "TMath.h"

AVibration::AVibration()
    : m_oPosition(Toshi::TVector4::VEC_ZERO), m_unk1C(0.0f), m_unk20(0.0f), m_unk24(0.0f), m_unk28(0.0f), m_unk2C(0.0f), m_unk30(0.0f), m_unk34(0)
{
}

void AVibration::f668790(const Toshi::TVector4& position, float strength, float duration, float unk28, float unk2C, int type)
{
    Toshi::TMath::Clip(strength, 0.0f, 1.0f);
    m_oPosition = position;
    m_unk1C = strength;
    m_unk20 = strength;
    m_unk24 = duration;
    m_unk28 = 0.0f;
    m_unk2C = unk28;
    m_unk30 = unk2C;
    m_unk34 = type;
}

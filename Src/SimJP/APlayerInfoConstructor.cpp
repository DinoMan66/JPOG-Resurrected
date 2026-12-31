// APlayerInfo: construction.
#include "APlayerInfo.h"
#include "TGUIColour.h"
#include "TMath.h"
#include "TVector.h"

extern unsigned int g_8c54c8;                   // the entry fee at the start

// Two colours of the options file, and what the constructor makes of them
extern Toshi::TVector3 g_8c5908;
extern Toshi::TVector3 g_8c5914;
extern Toshi::TGUIColour g_8b2c68;
extern Toshi::TGUIColour g_8b2c6c;

APlayerInfo::APlayerInfo()
    : m_uiEntryFee(g_8c54c8), m_iMoney(0), m_cLeftOverTaxCents(0), m_bMoneySystemEnabled(true), m_unk10(0), m_oMoneyChangeEmitter(this),
      m_oMoneyPreviewEmitter(this)
{
    Toshi::TVector3 colour = g_8c5908;
    Toshi::TMath::Clip(colour.x, 0.0f, 1.0f);
    Toshi::TMath::Clip(colour.y, 0.0f, 1.0f);
    Toshi::TMath::Clip(colour.z, 0.0f, 1.0f);
    colour.Multiply(255.0f);
    g_8b2c68.SetRed(static_cast<unsigned char>(colour.x));
    g_8b2c68.SetGreen(static_cast<unsigned char>(colour.y));
    g_8b2c68.SetBlue(static_cast<unsigned char>(colour.z));
    colour = g_8c5914;
    Toshi::TMath::Clip(colour.x, 0.0f, 1.0f);
    Toshi::TMath::Clip(colour.y, 0.0f, 1.0f);
    Toshi::TMath::Clip(colour.z, 0.0f, 1.0f);
    colour.Multiply(255.0f);
    g_8b2c6c.SetRed(static_cast<unsigned char>(colour.x));
    g_8b2c6c.SetGreen(static_cast<unsigned char>(colour.y));
    g_8b2c6c.SetBlue(static_cast<unsigned char>(colour.z));
}

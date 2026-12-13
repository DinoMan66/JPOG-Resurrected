// AUnitVaccinationOrderPopup (SimJP.exe): the popup to order a vaccination.
#ifndef AUNITVACCINATIONORDERPOPUP_H
#define AUNITVACCINATIONORDERPOPUP_H
#include "TObject.h"

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIButton;

namespace Toshi
{
class TGUIScreen;
class TGUIFocusChangeEvent;
}

using Toshi::TClass;
using Toshi::TObject;

class AUnitVaccinationOrderPopup : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitVaccinationOrderPopup)

public:
    struct _AVaccineInfo;


protected:
    bool OnScreenFocusChange(Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);
    _AVaccineInfo& GetVaccineInfoAt(int index);

private:
    bool EnableSpeciesButton() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xFC];
    /* 0x100 */ int m_unk100;
    /* 0x104 */ unsigned char m_unk104[0xC];
    /* 0x110 */ int m_unk110;
    /* 0x114 */ _AVaccineInfo* m_apVaccineInfos[6];

protected:
    static bool __stdcall OnScreenFocusChangeHandler(AUnitVaccinationOrderPopup*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

protected:
    static bool __stdcall OnVaccinateButtonEvent(AUnitVaccinationOrderPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    bool OnVaccinateButtonEvent(PGUIButton*, Toshi::TGUIActionEvent*);

protected:
    static bool __stdcall OnActionEvent(AUnitVaccinationOrderPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    bool OnActionEvent(PGUIButton*, Toshi::TGUIActionEvent*);
};

#endif

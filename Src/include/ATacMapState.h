// ATacMapState (SimJP.exe): the full screen park map.
#ifndef ATACMAPSTATE_H
#define ATACMAPSTATE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATacMapState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATacMapState)

public:
    void SetYouAreHereFadeTime(float time);

private:
    void AddCurrentPositionInMap(unsigned short* pixels);
    void AddEvents(unsigned short* pixels);
    void InitMaterial();

private:
    /* 0x04 */ unsigned char m_unk04[0x180];
    /* 0x184 */ float m_fYouAreHereFadeTime;

private:
    void AddWhite(unsigned int, bool);

private:
    void AddBlack(unsigned int);

private:
    void UpdateContextButtons();

private:
    /* 0x188 */ unsigned char m_unk188[0x1C];
    /* 0x1A4 */ bool m_bGotoEnabled;

public:
    void SetGotoEnabled(bool);
};

#endif

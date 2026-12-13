// AMusicManager (SimJP.exe): chooses and plays the game's music.
#ifndef AMUSICMANAGER_H
#define AMUSICMANAGER_H
#include "TObject.h"

class AMusic
{
public:
    enum MUSICID { };
};

using Toshi::TClass;
using Toshi::TObject;

class AMusicManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMusicManager)

public:
    AMusic::MUSICID GetCurrentTrack();
    float GetTimeLeft() const;
    float GetMasterVolume();
    void PauseTrack();
    bool IsReadyForMovie();

private:
    enum MUSICMODE { };
    void SetMode(MUSICMODE mode, float fadeTime);
    void ModeStopped(float deltaTime);
    void ModePaused(float deltaTime);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ int m_unk24;
    /* 0x28 */ unsigned int m_uiFlags;
    /* 0x2C */ AMusic::MUSICID m_eCurrentTrack;
    /* 0x30 */ unsigned char m_unk30[0x14];
    /* 0x44 */ int m_unk44;
    /* 0x48 */ float m_fMasterVolume;
    /* 0x4C */ float m_fTimeLeft;

public:
    static AMusicManager* __stdcall GetInstance();

private:
    static AMusicManager* ms_pInstance;
};

#endif

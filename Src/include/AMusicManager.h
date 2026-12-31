// AMusicManager (SimJP.exe): chooses and plays the game's music.
#ifndef AMUSICMANAGER_H
#define AMUSICMANAGER_H
#include "TObject.h"
#include "TTask.h"

#include "AOptions.h"

struct FSOUND_STREAM;

class AMusic
{
public:
    enum MUSICID { };
};

using Toshi::TClass;
using Toshi::TObject;

class AMusicManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AMusicManager)
    friend class AMiniSafariState;

public:
    AMusicManager();
    virtual ~AMusicManager();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AMusic::MUSICID GetCurrentTrack()
    {
        return m_eCurrentTrack;
    }
    float GetTimeLeft() const;
    float GetMasterVolume();
    void PauseTrack();
    void PlayTrack(AMusic::MUSICID music, unsigned int flags, float fadeLength = s_cfFadeLength, bool interrupt = true);
    void SetMasterVolume(float volume);
    bool DeserialiseOptions(AOptions& options);
    bool SerialiseOptions(AOptions& options);
    bool IsReadyForMovie();

private:
    enum MUSICMODE { };
    void SetMode(MUSICMODE mode, float fadeTime);
    void ModeStopped(float deltaTime);
    void ModePaused(float deltaTime);

private:
    /* 0x24 */ FSOUND_STREAM* m_pStream;
    /* 0x28 */ unsigned int m_uiFlags;
    /* 0x2C */ AMusic::MUSICID m_eCurrentTrack;
    /* 0x30 */ AMusic::MUSICID m_eNextTrack;             // name: caller (StartAmbientLoop)
    /* 0x34 */ int m_iAmbientIndex;                      // name: caller (SelectNextAmbient)
    /* 0x38 */ AMusic::MUSICID m_eInterruptedTrack;      // name: guess (PlayTrack keeps the ambient track here)
    /* 0x3C */ int m_iNumAmbient;                        // name: caller (CreateAmbientLoop)
    /* 0x40 */ int* m_piAmbient;                         // name: caller (CreateAmbientLoop)
    /* 0x44 */ int m_iChannel;
    /* 0x48 */ float m_fMasterVolume;
    /* 0x4C */ float m_fTimeLeft;

public:
    __declspec(dllexport) static AMusicManager* __stdcall GetInstance() { return s_pInstance; }
    void StopAllMusic(float fadeLength = s_cfFadeLength);

private:
    static AMusicManager* s_pInstance;
    static const float s_cfFadeLength;

private:
    /* 0x50 */ int m_unk50;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ float m_unk58;
    /* 0x5C */ int m_unk5C;
    /* 0x60 */ Toshi::TListener<AMusicManager, AOptions, AOptionLoadEvent> m_oOptionLoadListener;

    // The settings of one track
    struct AMusicAttrib
    {
        /* 0x00 */ Toshi::TPCString m_oFileName;      // name: caller (OpenStream opens Data\Music\<it>.ogg)
        /* 0x04 */ int m_unk04;                       // the ambient tracks come first and have 0 here; name: caller (OnCreate)
        /* 0x08 */ unsigned char m_ucVolume;             // name: string "volume" (LoadMusicConfig)
        /* 0x09 */ unsigned char m_ucPriority;           // name: caller (PlayTrack)
        /* 0x0A */ unsigned char m_unk0A[2];
        /* 0x0C */ unsigned int m_uiFlags;
    };
    static AMusicAttrib s_aMusicAttribs[];

    static bool __stdcall OnOptionLoad(AMusicManager* manager, AOptions* options, AOptionLoadEvent* event);
    void Initialise();
    bool LoadMusicConfig(const char* fileName);
    void CreateAmbientLoop();
    int SelectNextAmbient();
    FSOUND_STREAM* OpenStream(int track, bool loop, bool unk);
    void CloseStream(FSOUND_STREAM* stream);
    void SetSurroundLevels(int level);

public:
    void StartAmbientLoop();
    void ResumeTrack();
public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    void EndCurrentTrack();



};

#endif

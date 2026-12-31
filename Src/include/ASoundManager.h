// ASoundManager (SimJP.exe): plays samples, voices and music.
#ifndef ASOUNDMANAGER_H
#define ASOUNDMANAGER_H
#include "TObject.h"
#include "TTask.h"
#include "TListenerList.h"
#include "TVector.h"
#include "TMap.h"
#include "TPString.h"

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TFileSystem;
class TTask;
}

class ASample
{
public:
    enum SAMPLECLASS { };

    // the names of the vtable slots 1-5 are not known yet
    virtual ~ASample();                                   // slot 0, name: caller (ASoundManager::OnDestroy deletes the samples)
    virtual void vf1(const char* section);                // loads the sample (ASoundManager::LoadSection)
    virtual void vf2();                                   // frees the sample (ASoundManager::UnLoadSection)
    virtual void vf3();
    virtual int vf4(unsigned int flags);                  // returns the channel
    virtual void vf5();
    virtual void SetPaused(int channel, bool paused);     // name: caller (ASoundManager::SetPaused)
    virtual void SetVolume(int channel, float volume);    // name: caller (ASoundManager::SetVolume)
    virtual int vf8();
    virtual float GetMinDistance();                       // name: caller (ASoundManager::GetMinDistance)
    int f68c9f0(int sample);                              // the sample to play for this one

    /* 0x04 */ unsigned int m_uiFlags;
    /* 0x08 */ unsigned char m_unk08[4];
    /* 0x0C */ Toshi::TPCString m_strName;
    /* 0x10 */ SAMPLECLASS m_eSampleClass;               // name: caller (ASoundManager::StopSounds)
};

namespace ASound
{
enum SFXID { };
}

class ASoundManager;
class AOptions;
class AOptionLoadEvent;

extern float g_842314;
extern float g_842320;
extern float g_8422e4;
extern float g_8422f0;
extern float g_8422fc;
extern float g_842308;
extern float g_84232c;

class ASoundManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ASoundManager)

public:
    static int __stdcall FindSampleByEnumName(const char* name);
    static int __stdcall FindSampleByEnumName(const Toshi::TPCString& name);

public:
    ASoundManager();
    virtual ~ASoundManager();

public:
    // One playing voice: the sample it plays, -1 when the channel is free.
    struct AChannel
    {
        AChannel() : m_iSample(-1), m_iHandle(-1), m_iFrequency(44100) {}

        /* 0x00 */ int m_iSample;
        /* 0x04 */ int m_iHandle;           // the FMOD channel
        /* 0x08 */ int m_iFrequency;        // name: guess, from its first value (44100)
    };

    enum { NUM_SAMPLES = 770 };

    typedef Toshi::TMap<Toshi::TPCString, ASound::SFXID, Toshi::TComparator<Toshi::TPCString> > SampleMap;

    __declspec(dllexport) static ASoundManager* GetInstance() { return s_pInstance; }
    void StopAllSounds();
private:
    static ASoundManager* s_pInstance;
    static Toshi::TFileSystem* s_pFileSystem;
    static char s_aSoundStringBuffer[];
    static int s_iPauseCount;
    static int s_iPauseChannel;
    static bool s_bUseHardware;
    static SampleMap s_oNameToEnum;
public:
    static SampleMap s_oFileToEnum;

protected:
    static AChannel* s_aChannels;     // a channel handle's low 12 bits index it
    static ASample* s_aSamples[];
    static ASound::SFXID s_aVoices[][10];

private:
public:
    __declspec(dllexport) static const Toshi::TFileSystem* GetFileSystem()
    {
        return s_pFileSystem;
    }
    __declspec(dllexport) static char* GetStringBuffer()
    {
        return s_aSoundStringBuffer;
    }
    __declspec(dllexport) static bool IsPaused()
    {
        return s_iPauseCount > 0;
    }
    static void __stdcall ResetPause();
    static void __stdcall UnPause(bool all);
    __declspec(dllexport) static bool IsHardwareMode()
    {
        return s_bUseHardware;
    }
    static ASample* GetSample(int sample);
    static bool IsLoopingSample(int sample);
    static bool SetHardwareMode(bool hardware);
    static float __stdcall GetAmbientVolume();
    static float __stdcall GetVoiceVolume();
    static float __stdcall GetSFXVolume();
    static void __stdcall SetSFXVolume(float volume);
    static void __stdcall SetAmbientVolume(float volume);
    static void __stdcall SetVoiceVolume(float volume);
    const Toshi::TPCString& GetSampleName(ASound::SFXID sound) const;
    const Toshi::TPCString& GetSampleNameFromChannel(int channel) const;
    int GetSound(int channel) const;
    float GetPanSeparation() const;
    bool SetPanSeparation(float separation);
    bool SerialiseOptions(AOptions& options);
    bool DeserialiseOptions(AOptions& options);
    static bool __stdcall OnOptionLoad(ASoundManager* manager, AOptions* options, AOptionLoadEvent* event);
    void SetListenerPosition(const Toshi::TVector3& position);
    void SetListenerVelocity(const Toshi::TVector3& velocity);
    void SetListenerOrientation(const Toshi::TVector3& forward, const Toshi::TVector3& up);
    virtual void OnChildDied(const Toshi::TClass& type, const Toshi::TTask* task);
    virtual void OnActivate();
    virtual void OnDeactivate();

private:
    static void __stdcall UpdatePlayingVolumes(ASample::SAMPLECLASS sampleClass);

    /* 0x24 */ float m_fPanSeparation;
    /* 0x28 */ Toshi::TVector3 m_oListenerPosition;
    /* 0x34 */ Toshi::TVector3 m_oListenerVelocity;
    /* 0x40 */ Toshi::TVector3 m_oListenerForward;
    /* 0x4C */ Toshi::TVector3 m_oListenerUp;
    /* 0x58 */ Toshi::TTask* m_pMusicTask;

public:
    enum VOICE { };
    enum VOICETYPE { };
    int PlayVoice(VOICE voice, VOICETYPE type);
    int PlaySound(int sound);
    int PlaySound(int sound, unsigned int flags, float volume);
    int PlaySound3D(int sound, const Toshi::TVector3& position);
    int PlaySound3D(int sound, const Toshi::TVector3& position, unsigned int flags, float volume);

public:
    bool SetPosition(int, Toshi::TVector3 const&);

public:
    bool SetVolume(int channel, float volume);
    bool SetPaused(int channel, bool paused);

public:
    bool StopSound(int);

private:
    /* 0x5C */ Toshi::TListener<ASoundManager, AOptions, AOptionLoadEvent> m_oOptionLoadListener;
public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDestroy();

public:
    float GetMinDistance(ASound::SFXID) const;

public:
    bool SetPitch(int, float);
    float GetPitch(int channel) const;
    bool GetPaused(int channel) const;
    bool SetVelocity(int channel, const Toshi::TVector3& velocity);
    bool LoadSection(ASample::SAMPLECLASS sampleClass, const char* name);
    bool UnLoadSection(ASample::SAMPLECLASS sampleClass, const char* name);
    bool UnLoadInGameSections();
    void StopSounds(ASample::SAMPLECLASS sampleClass);
    static void __stdcall Pause(bool music);
    bool IsReadyForMovie();

public:
    bool LoadInitialSections();
    static int __stdcall FindSampleByFilename(char const *);
    void StopVoice();
    void SetLocale();

private:
    bool LoadConfig(const char* fileName);
};

#endif

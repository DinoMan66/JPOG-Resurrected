// ASoundManager (SimJP.exe): plays samples, voices and music.
#ifndef ASOUNDMANAGER_H
#define ASOUNDMANAGER_H
#include "TObject.h"
#include "TVector.h"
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

    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ unsigned int m_uiFlags;
    /* 0x08 */ unsigned char m_unk08[4];
    /* 0x0C */ Toshi::TPCString m_strName;
};

namespace ASound
{
enum SFXID { };
}

class ASoundManager;
extern ASoundManager* g_852d04;
extern Toshi::TFileSystem* g_852d00;
extern char g_8af3e0[];
extern int g_852d08;
extern bool g_8424a4;
extern ASample* g_8ae7c0[];
extern float g_842314;
extern float g_842320;
extern float g_8422e4;

class ASoundManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASoundManager)

public:
    static ASoundManager* GetInstance();
    static const Toshi::TFileSystem* GetFileSystem();
    static char* GetStringBuffer();
    static bool IsPaused();
    static void __stdcall ResetPause();
    static void __stdcall UnPause(bool all);
    static bool IsHardwareMode();
    static ASample* GetSample(int sample);
    static bool IsLoopingSample(int sample);
    static bool SetHardwareMode(bool hardware);
    static float GetAmbientVolume();
    static float GetVoiceVolume();
    static float GetSFXVolume();
    static void __stdcall SetAmbientVolume(float volume);
    static void __stdcall SetVoiceVolume(float volume);
    const Toshi::TPCString& GetSampleName(ASound::SFXID sound) const;
    float GetPanSeparation() const;
    void SetListenerPosition(const Toshi::TVector3& position);
    void SetListenerVelocity(const Toshi::TVector3& velocity);
    void SetListenerOrientation(const Toshi::TVector3& forward, const Toshi::TVector3& up);
    virtual void OnChildDied(const Toshi::TClass& type, const Toshi::TTask* task);

private:
    static void __stdcall UpdatePlayingVolumes(ASample::SAMPLECLASS sampleClass);

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ float m_fPanSeparation;
    /* 0x28 */ Toshi::TVector3 m_oListenerPosition;
    /* 0x34 */ Toshi::TVector3 m_oListenerVelocity;
    /* 0x40 */ Toshi::TVector3 m_oListenerForward;
    /* 0x4C */ Toshi::TVector3 m_oListenerUp;
    /* 0x58 */ const Toshi::TTask* m_pMusicTask;

public:
    int PlaySound(int sound);
    int PlaySound(int sound, unsigned int flags, float volume);
    int PlaySound3D(int sound, const Toshi::TVector3& position);
    int PlaySound3D(int sound, const Toshi::TVector3& position, unsigned int flags, float volume);

public:
    bool SetPosition(int, Toshi::TVector3 const&);

public:
    bool SetVolume(int, float);

public:
    bool StopSound(int);
};

#endif

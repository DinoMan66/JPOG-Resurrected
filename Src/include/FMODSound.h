// The functions of the FMOD 3 sound library that ASoundManager (SimJP.exe) calls.
// name: guess (the game's import thunks are encrypted; the names follow from the arguments and the results)
#ifndef FMODSOUND_H
#define FMODSOUND_H

struct FSOUND_SAMPLE;
struct FSOUND_STREAM;

const int FSOUND_ALL = -3;      // every playing channel

void __stdcall FSOUND_Close();
void __stdcall FSOUND_Update();
int __stdcall FSOUND_GetMaxChannels();
signed char __stdcall FSOUND_Init(int mixRate, int maxSoftwareChannels, unsigned int flags);
signed char __stdcall FSOUND_SetHWND(void* window);
void __stdcall FSOUND_SetSFXMasterVolume(int volume);
void __stdcall FSOUND_GetMemoryStats(unsigned int* current, unsigned int* maximum);
signed char __stdcall FSOUND_StopSound(int channel);
signed char __stdcall FSOUND_SetPaused(int channel, signed char paused);
signed char __stdcall FSOUND_GetPaused(int channel);
int __stdcall FSOUND_GetFrequency(int channel);
FSOUND_SAMPLE* __stdcall FSOUND_GetCurrentSample(int channel);
signed char __stdcall FSOUND_Sample_GetDefaults(FSOUND_SAMPLE* sample, int* frequency, int* volume, int* pan, int* priority);
signed char __stdcall FSOUND_3D_SetAttributes(int channel, const float* position, const float* velocity);
void __stdcall FSOUND_3D_Listener_SetAttributes(const float* position, const float* velocity, float forwardX, float forwardY, float forwardZ, float topX, float topY, float topZ);
FSOUND_STREAM* __stdcall FSOUND_Stream_OpenFile(const char* fileName, unsigned int mode, int memoryLength);
signed char __stdcall FSOUND_Stream_Close(FSOUND_STREAM* stream);
void __stdcall f72fb96(int channel, int level);     // sets the surround level of a channel
signed char __stdcall f72fbe4(int unk);              // called with 0 before FSOUND_Init when sounds are not played by the hardware
signed char __stdcall f72fbf0(int unk);              // both called right after FSOUND_Init
void __stdcall f72fbf6(int unk);
void __stdcall f72fb9c();                           // called when all music stops

#endif

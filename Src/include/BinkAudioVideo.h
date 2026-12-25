// The functions of binkw32.dll that SimJP.exe imports.
#ifndef BINKAUDIOVIDEO_H
#define BINKAUDIOVIDEO_H

struct BINK
{
    /* 0x00 */ unsigned int Width;
    /* 0x04 */ unsigned int Height;
    /* 0x08 */ unsigned int Frames;
};

#define BINK_IMPORT extern "C" __declspec(dllimport)

BINK_IMPORT int __stdcall BinkWait(BINK* bink);
BINK_IMPORT void* __stdcall BinkOpenDirectSound(unsigned long param);
BINK_IMPORT int __stdcall BinkDoFrame(BINK* bink);
BINK_IMPORT void __stdcall BinkNextFrame(BINK* bink);
BINK_IMPORT int __stdcall BinkCopyToBuffer(BINK* bink, void* dest, int destPitch, unsigned int destHeight, unsigned int destX,
                                           unsigned int destY, unsigned int flags);
BINK_IMPORT int __stdcall BinkCopyToBufferRect(BINK* bink, void* dest, int destPitch, unsigned int destHeight, unsigned int destX,
                                               unsigned int destY, unsigned int srcX, unsigned int srcY, unsigned int srcW,
                                               unsigned int srcH, unsigned int flags);
BINK_IMPORT void __stdcall BinkClose(BINK* bink);
BINK_IMPORT BINK* __stdcall BinkOpen(const char* name, unsigned int flags);
BINK_IMPORT int __stdcall BinkSetSoundOnOff(BINK* bink, int onOff);
BINK_IMPORT void __stdcall BinkSetSoundTrack(unsigned int totalTracks, unsigned int* tracks);
BINK_IMPORT void __stdcall RADSetMemory(void* (__stdcall* allocate)(unsigned long), void (__stdcall* release)(void*));
BINK_IMPORT void __stdcall BinkService(BINK* bink);
BINK_IMPORT int __stdcall BinkSetSoundSystem(void* (__stdcall* open)(unsigned long), unsigned long param);

#endif

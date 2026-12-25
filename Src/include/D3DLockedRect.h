// The locked rectangle IDirect3DTexture8::LockRect fills in (d3d8min.h only declares it).
#ifndef D3DLOCKEDRECT_H
#define D3DLOCKEDRECT_H

struct _D3DLOCKED_RECT
{
    int Pitch;
    void* pBits;
};
typedef _D3DLOCKED_RECT D3DLOCKED_RECT;

#endif

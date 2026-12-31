// The parts of Direct3DX 8 that the shader DLLs use: vectors, matrices and textures from files.
#ifndef D3DX8MIN_H
#define D3DX8MIN_H
#include "d3d8min.h"

struct D3DXVECTOR2
{
    D3DXVECTOR2() {}
    D3DXVECTOR2(float _x, float _y) : x(_x), y(_y) {}

    float x;
    float y;
};

struct D3DXVECTOR3
{
    D3DXVECTOR3() {}
    D3DXVECTOR3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float x;
    float y;
    float z;
};

struct D3DXMATRIX
{
    float m[4][4];
};

extern "C" HRESULT __stdcall D3DXCreateTextureFromFileA(IDirect3DDevice8* device, const char* fileName, IDirect3DTexture8** texture);
extern "C" D3DXMATRIX* __stdcall D3DXMatrixLookAtLH(D3DXMATRIX* out, const D3DXVECTOR3* eye, const D3DXVECTOR3* at, const D3DXVECTOR3* up);
extern "C" D3DXMATRIX* __stdcall D3DXMatrixOrthoLH(D3DXMATRIX* out, float width, float height, float nearZ, float farZ);
extern "C" D3DXMATRIX* __stdcall D3DXMatrixMultiply(D3DXMATRIX* out, const D3DXMATRIX* a, const D3DXMATRIX* b);
extern "C" D3DXMATRIX* __stdcall D3DXMatrixScaling(D3DXMATRIX* out, float x, float y, float z);
extern "C" D3DXMATRIX* __stdcall D3DXMatrixTranspose(D3DXMATRIX* out, const D3DXMATRIX* matrix);

#endif

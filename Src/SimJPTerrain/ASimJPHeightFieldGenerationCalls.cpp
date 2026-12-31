// ASimJPHeightFieldGeneration: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightFieldGeneration.h"
#include "TNewDelete.h"
#include "TFile.h"
#include "TMath.h"
#include <math.h>
#include "ASimJPHeightField.h"

// a new height field holding the points x0..x1, y0..y1 (inclusive), clipped to this one
ASimJPHeightFieldGeneration* ASimJPHeightFieldGeneration::CopyRegion(int x0, int y0, int x1, int y1)
{
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= m_sWidth)
        x1 = m_sWidth - 1;
    if (y1 >= m_sHeight)
        y1 = m_sHeight - 1;

    int width = x1 - x0 + 1;
    int height = y1 - y0 + 1;
    ASimJPHeightFieldGeneration* pCopy = new ASimJPHeightFieldGeneration(width, height);

    for (int x = x0; x <= x1; x++)
        for (int y = y0; y <= y1; y++)
            pCopy->m_ppData[x - x0][y - y0] = m_ppData[x][y];

    return pCopy;
}

void ASimJPHeightField::GenerateCustomHeightField(unsigned int seed, float arg1, float arg2, float arg3, float arg4, int arg5, int arg6,
                                                  int arg7, int arg8, int arg9, float arg10, float arg11, float arg12)
{
    ASimJPHeightFieldGeneration generation(GetFieldSizeX(), GetFieldSizeZ());
    generation.SetKernel(m_pKernel);
    generation.EnableScratchPad();
    generation.CreateEntireIsland(seed, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    CopyHeightField(generation);
}

// The file holds the heights as floats with the highest byte first
bool ASimJPHeightFieldGeneration::LoadFullQuality(const Toshi::TCString& fileName)
{
    Toshi::TFile* file = Toshi::TFile::Create(fileName, 1);
    if (!file)
    {
        return false;
    }
    int size = file->GetSize();
    unsigned char* data = new unsigned char[size + 2];
    unsigned int read = file->Read(data, size);
    if (read <= 0)
    {
        Toshi::TFile::Destroy(file);
        delete[] data;
        return false;
    }
    Toshi::TFile::Destroy(file);
    data[read + 1] = 0;
    unsigned char* source = data;
    for (int y = 0; y < m_sHeight; y++)
    {
        for (int x = 0; x < m_sWidth; x++)
        {
            int byte0 = source[0];
            int byte1 = source[1];
            int byte2 = source[2];
            int byte3 = source[3];
            int value = (byte0 << 24) | (byte1 << 16) | (byte2 << 8) | byte3;
            source += 4;
            m_ppData[x][y] = *reinterpret_cast<float*>(&value);
        }
    }
    delete[] data;
    return true;
}

// The bits of the number, for the file.  name: guess
static inline int GetFloatBits(float value)
{
    return *reinterpret_cast<int*>(&value);
}

// The opposite of LoadFullQuality
void ASimJPHeightFieldGeneration::SaveAsFullQuality(const Toshi::TCString& fileName)
{
    unsigned char buffer[4352];
    unsigned char* output = buffer;
    Toshi::TCString text;
    Toshi::TFile* file = Toshi::TFile::Create(fileName, 8);
    if (file)
    {
        for (int y = 0; y < m_sHeight; y++)
        {
            for (int x = 0; x < m_sWidth; x++)
            {
                float height = m_ppData[x][y];
                output[0] = GetFloatBits(height) >> 24;
                output[1] = GetFloatBits(height) >> 16;
                output[2] = GetFloatBits(height) >> 8;
                output[3] = GetFloatBits(height);
                output += 4;
                if (output - buffer > 4000)
                {
                    file->Write(buffer, output - buffer);
                    output = buffer;
                }
            }
        }
        if (output - buffer > 0)
        {
            file->Write(buffer, output - buffer);
        }
        Toshi::TFile::Destroy(file);
    }
}

// Looks to the right of the middle for ground that is no longer at full height after the grid has been blurred
void ASimJPHeightFieldGeneration::GetInlandMountainPos(float& position, float unused, int blurSize)
{
    ASimJPHeightFieldGeneration* blurred = Copy();
    blurred->Average(blurSize);
    int left = m_sWidth / 2;
    int right = m_sWidth / 2;
    int x;
    int y;
    for (y = 0; y < m_sHeight; y++)
    {
        for (x = m_sWidth / 2; x >= 0; x--)
        {
            if (m_ppData[x][y] != 1.0f)
            {
                left = x;
                x = -1;
            }
        }
    }
    for (y = 0; y < m_sHeight; y++)
    {
        for (x = m_sWidth / 2; x < m_sWidth; x++)
        {
            if (m_ppData[x][y] != 1.0f)
            {
                right = x;
                x = m_sWidth + 1;
            }
        }
    }
    position = m_oRand.GetFloat() * right;
    m_oRand.GetFloat();
    delete blurred;
}

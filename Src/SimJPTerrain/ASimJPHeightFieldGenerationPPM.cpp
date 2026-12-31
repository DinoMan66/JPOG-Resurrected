// ASimJPHeightFieldGeneration: the grid as a picture.
#define SIMJPTERRAIN_EXPORTS
#include <stdlib.h>
#include <string.h>
#include "ASimJPHeightFieldGeneration.h"
#include "TCString.h"
#include "TFile.h"
#include "TMemory.h"
#include "TNewDelete.h"

// In colour the sea is blue and the land goes from sand to snow, else the heights are shades of grey
void ASimJPHeightFieldGeneration::SaveAsPPM(const Toshi::TCString& fileName, bool normalise, bool coloured)
{
    unsigned char line[4352];
    unsigned char* output = line;
    Toshi::TCString header;
    Toshi::TFile* file = Toshi::TFile::Create(fileName, 8);
    if (!file)
    {
        return;
    }
    ASimJPHeightFieldGeneration* grid = this;
    if (normalise == true && !coloured)
    {
        grid = Copy();
        grid->Normalize();
    }
    header.Format("P%d\n%d %d\n255\n", 6, m_sWidth, m_sHeight);
    file->Write(header.GetString(0), header.Length());
    header.Length();                    // the original calls it and does not use the result
    for (int y = 0; y < m_sHeight; y++)
    {
        for (int x = 0; x < m_sWidth; x++)
        {
            if (coloured == true)
            {
                int red;
                int green;
                int blue;
                float value = grid->m_ppData[x][y];
                if (value < -2.0f)
                {
                    red = 0;
                    green = 26;
                    blue = 128;
                }
                else if (value <= 0.0f)
                {
                    red = 147;
                    green = 185;
                    blue = 255;
                }
                else if (value <= 1.0f)
                {
                    red = 223;
                    green = 218;
                    blue = 179;
                }
                else if (value <= 2.5f)
                {
                    red = 104;
                    green = 210;
                    blue = 68;
                }
                else if (value <= 4.5f)
                {
                    red = 4;
                    green = 162;
                    blue = 28;
                }
                else if (value <= 7.5f)
                {
                    red = 2;
                    green = 98;
                    blue = 17;
                }
                else if (value <= 13.0f)
                {
                    red = 137;
                    green = 170;
                    blue = 23;
                }
                else if (value <= 20.0f)
                {
                    red = 172;
                    green = 180;
                    blue = 167;
                }
                else
                {
                    red = 236;
                    green = 237;
                    blue = 235;
                }
                *output++ = red;
                *output++ = green;
                *output++ = blue;
            }
            else
            {
                unsigned char grey = (unsigned char)(grid->m_ppData[x][y] * 255.0f);
                *output++ = grey;
                *output++ = grey;
                *output++ = grey;
            }
        }
        file->Write(line, output - line);
        output = line;
    }
    char lineEnd = '\n';
    file->Write(&lineEnd, 1);
    Toshi::TFile::Destroy(file);
    if (grid != this && grid != 0)
    {
        delete grid;
    }
}

// P6 is a picture with three bytes for each point, P7 one with four; the first byte is the height
bool ASimJPHeightFieldGeneration::LoadPPM(const Toshi::TCString& fileName, bool resize)
{
    bool loaded = false;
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
    if (data[0] == 'P' && (data[1] == '6' || data[1] == '7'))
    {
        int type = data[1] - '0';
        char* source = (char*)data + 3;
        if (*source == '#')
        {
            source = strchr(source, '\n') + 1;
        }
        int width = atoi(source);
        source = strchr(source, ' ');
        int height = atoi(source);
        source = strchr(strchr(source, '\n') + 1, '\n') + 1;
        if (resize == true && (m_sWidth != width || m_sHeight != height))
        {
            m_sWidth = width;
            m_sHeight = height;
            if (m_ppData != 0)
            {
                for (unsigned int i = 0; i < m_sWidth; i++)
                {
                    delete[] m_ppData[i];
                }
                delete[] m_ppData;
            }
            m_ppData = new float*[m_sWidth];
            for (int column = 0; column < m_sWidth; column++)
            {
                m_ppData[column] = new float[m_sHeight];
            }
        }

        // What the picture has beyond the grid is skipped
        int pictureX = 0;
        int pictureY = 0;
        unsigned int x;
        unsigned int y;
        if (type == 6)
        {
            for (y = 0; y < m_sHeight; y++)
            {
                for (x = 0; x < m_sWidth; x++)
                {
                    int value = (unsigned char)*source;
                    source += 3;
                    if (pictureX >= m_sWidth && pictureX >= width)
                    {
                        pictureX = 0;
                        pictureY++;
                    }
                    if (pictureY >= m_sHeight)
                    {
                        break;
                    }
                    m_ppData[x][y] = value * (1.0f / 255.0f);
                    pictureX++;
                }
            }
        }
        else
        {
            for (y = 0; y < m_sHeight; y++)
            {
                for (x = 0; x < m_sWidth; x++)
                {
                    int value = (unsigned char)*source;
                    source += 4;
                    pictureX++;
                    if (pictureX >= m_sWidth && pictureX >= width)
                    {
                        pictureX = 0;
                        pictureY++;
                    }
                    if (pictureY >= m_sHeight)
                    {
                        break;
                    }
                    m_ppData[x][y] = value * (1.0f / 255.0f);
                }
            }
        }
        loaded = true;
    }
    delete[] data;
    return loaded;
}

// The heights as signed shades, with one section in another shade and one point of it in white
void ASimJPHeightFieldGeneration::SaveAsErrorPPM(const Toshi::TCString& fileName, unsigned int sectionX, unsigned int sectionY, unsigned int x, unsigned int y,
                                                 bool normalise)
{
    unsigned char line[4352];
    unsigned char* output = line;
    Toshi::TCString header;
    Toshi::TFile* file = Toshi::TFile::Create(fileName, 8);
    if (!file)
    {
        return;
    }
    ASimJPHeightFieldGeneration* grid = this;
    if (normalise == true)
    {
        grid = Copy();
        grid->Normalize();
    }
    header.Format("P%d\n%d %d\n255\n", 6, m_sWidth, m_sHeight);
    file->Write(header.GetString(0), header.Length());
    header.Length();                    // the original calls it and does not use the result
    for (int row = 0; row < m_sHeight; row++)
    {
        for (int column = 0; column < m_sWidth; column++)
        {
            char shade = (char)(grid->m_ppData[column][row] * 255.0f);
            if (sectionX == column >> 4 && sectionY == row >> 4)
            {
                if (x == column - (column >> 4) * 16 && y == row - (row >> 4) * 16)
                {
                    *output++ = 255;
                    *output++ = 255;
                    *output++ = 255;
                }
                else
                {
                    *output++ = (unsigned char)(shade * 1.0f);
                    *output++ = (unsigned char)(shade * 0.2f);
                    *output++ = (unsigned char)(shade * 0.2f);
                }
            }
            else
            {
                *output++ = shade;
                *output++ = shade;
                *output++ = shade;
            }
        }
        file->Write(line, output - line);
        output = line;
    }
    char lineEnd = '\n';
    file->Write(&lineEnd, 1);
    Toshi::TFile::Destroy(file);
    if (grid != this && grid != 0)
    {
        delete grid;
    }
}

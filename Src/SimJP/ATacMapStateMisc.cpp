// ATacMapState: what moves is drawn on top of the static map.
#include "ATacMapState.h"
#include "TGUIScreen.h"
#include "TGUITextureSection.h"
#include "TGUIDisplayContext.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "TMath.h"

void ATacMapState::AddDynamicObjectsToTexture(unsigned short* pixels)
{
    AddDynamicUnits(pixels);
    AddDamageFlash(pixels);
}

// Colours the blocks of buildings, roads, fences and safari points into the map; a road or a fence gets a light
// border where the block beside it is free
void ATacMapState::AddStructures()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int step = ASimJPTerrain::s_uiTerrainUIBlockSize >> m_uiPixelShift;
    int lastRow = m_iMapWidth - 1;
    for (unsigned int z = 0; z < m_uiPixelsZ; z += step)
    {
        for (unsigned int x = 0; x < m_uiPixelsX; x += step)
        {
            int index = m_iMapWidth * (lastRow - z) + x;
            unsigned int terrainX = x << m_uiPixelShift;
            unsigned int terrainZ = z << m_uiPixelShift;
            unsigned int flags = terrain->GetUIFlags(terrainX, terrainZ);
            if (flags != 0)
            {
                unsigned short colour;
                if (m_unk4F && ASimJPTerrain::IsBuildingFlag(flags))
                {
                    colour = m_usBuildingColour;
                }
                else if (m_unk52 && flags == ASimJPTerrain::s_uiRoad)
                {
                    colour = m_usRoadColour;
                    if (terrainX > 7 && !terrain->IsObstructed(terrainX - 8, terrainZ))
                    {
                        AddWhite(index - 1, false);
                        AddWhite(index - m_iMapWidth - 1, false);
                    }
                    if (terrainZ > 7 && !terrain->IsObstructed(terrainX, terrainZ - 8))
                    {
                        AddWhite(index + m_iMapWidth, false);
                        AddWhite(index + m_iMapWidth * 2, false);
                    }
                    if (terrainX < terrain->GetHeightField()->GetFieldSizeX() - 9 && !terrain->IsObstructed(terrainX + 8, terrainZ))
                    {
                        AddWhite(index + 2, false);
                        AddWhite(index - m_iMapWidth + 1, false);
                    }
                    if (terrainZ < terrain->GetHeightField()->GetFieldSizeZ() - 9 && !terrain->IsObstructed(terrainX, terrainZ + 8))
                    {
                        AddWhite(index - m_iMapWidth * 2, false);
                        AddWhite(index - m_iMapWidth * 2 + 1, false);
                    }
                }
                else if (m_unk4D && flags == ASimJPTerrain::s_uiFence)
                {
                    if (terrainX > 7 && !terrain->IsObstructed(terrainX - 8, terrainZ))
                    {
                        AddWhite(index - 1, false);
                        AddWhite(index - m_iMapWidth - 1, false);
                    }
                    if (terrainZ > 7 && !terrain->IsObstructed(terrainX, terrainZ - 8))
                    {
                        AddWhite(index + m_iMapWidth, false);
                        AddWhite(index + m_iMapWidth * 2, false);
                    }
                    if (terrainX < terrain->GetHeightField()->GetFieldSizeX() - 9 && !terrain->IsObstructed(terrainX + 8, terrainZ))
                    {
                        AddWhite(index + 2, false);
                        AddWhite(index - m_iMapWidth + 1, false);
                    }
                    if (terrainZ < terrain->GetHeightField()->GetFieldSizeZ() - 9 && !terrain->IsObstructed(terrainX, terrainZ + 8))
                    {
                        AddWhite(index - m_iMapWidth * 2, false);
                        AddWhite(index - m_iMapWidth * 2 + 1, false);
                    }
                    colour = m_usFenceColour;
                }
                else if (m_unk55 && flags == ASimJPTerrain::s_uiSafariPoint)
                {
                    colour = m_usSafariPointColour;
                }
                else
                {
                    continue;
                }
                m_pusStaticPixels[index] = colour;
                m_pusStaticPixels[index + 1] = colour;
                m_pusStaticPixels[index - m_iMapWidth] = colour;
                m_pusStaticPixels[index - m_iMapWidth + 1] = colour;
            }
        }
    }
}

// Tints a pixel of the map red: its red part becomes 11 to 31, the other parts stay.
void ATacMapState::AddRed(unsigned int pixel)
{
    static unsigned int s_uiNumPixels = m_iMapWidth * m_iMapHeight;
    if (pixel >= s_uiNumPixels)
    {
        return;
    }
    int colour = m_pusStaticPixels[pixel];
    unsigned int part = colour & 0x1F;
    int red = (part >> 1) + 13;
    red = red > 31 ? 31 : (red < 11 ? 11 : red);
    m_pusStaticPixels[pixel] = colour & 0xFFE0;
    m_pusStaticPixels[pixel] |= red & 0x1F;
}

void ATacMapState::AddGreen(unsigned int pixel)
{
    static unsigned int s_uiNumPixels = m_iMapWidth * m_iMapHeight;
    if (pixel >= s_uiNumPixels)
    {
        return;
    }
    int colour = m_pusStaticPixels[pixel];
    unsigned int part = (colour >> 5) & 0x1F;
    int green = (part >> 1) + 13;
    green = green > 31 ? 31 : (green < 11 ? 11 : green);
    m_pusStaticPixels[pixel] = colour & 0xFC1F;
    m_pusStaticPixels[pixel] |= (green & 0x1F) << 5;
}

void ATacMapState::AddBlue(unsigned int pixel)
{
    static unsigned int s_uiNumPixels = m_iMapWidth * m_iMapHeight;
    if (pixel >= s_uiNumPixels)
    {
        return;
    }
    int colour = m_pusStaticPixels[pixel];
    unsigned int part = (colour >> 10) & 0x1F;
    int blue = (part >> 1) + 13;
    blue = blue > 31 ? 31 : (blue < 11 ? 11 : blue);
    m_pusStaticPixels[pixel] = colour & 0xFFE0;
    m_pusStaticPixels[pixel] |= blue & 0x1F;
}

// Turns a pixel of the map white: its colour in grey order, brighter unless it stays dark
void ATacMapState::AddWhite(unsigned int pixel, bool dark)
{
    static unsigned int s_uiNumPixels = m_iMapWidth * m_iMapHeight;
    if (pixel >= s_uiNumPixels)
    {
        return;
    }
    int colour = m_pusStaticPixels[pixel];
    unsigned int blue = colour & 0x1F;
    unsigned int green = (colour >> 5) & 0x1F;
    unsigned int red = (colour >> 10) & 0x1F;
    blue >>= 1;
    green >>= 1;
    red >>= 1;
    if (!dark)
    {
        blue += 13;
        green += 13;
        red += 13;
    }
    m_pusStaticPixels[pixel] = (blue & 0x1F) << 10;
    m_pusStaticPixels[pixel] |= (green & 0x1F) << 5;
    m_pusStaticPixels[pixel] |= red & 0x1F;
    m_pusStaticPixels[pixel] |= 0x8000;
}

void ATacMapState::RenderIcon(Toshi::TGUIScreen* screen, Toshi::TGUITextureSection* section, int x, int y)
{
    unsigned int width = section->GetWidth();
    unsigned int height = section->GetHeight();
    Toshi::TGUIDisplayContext* displayContext = screen->GetDisplayContext();
    Toshi::TGUIColour colour((unsigned char)255, (unsigned char)255, (unsigned char)255, (unsigned char)255);
    displayContext->Imp_DrawTextureSection(section, colour, x - width / 2, y - height / 2, width, height, static_cast<Toshi::TGUIAlignment>(0), static_cast<Toshi::TGUIAlignment>(0));
}

// Starts from what the active camera looks at
void ATacMapState::InitCameraInfo()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    camera->GetTargetPosition(m_vCameraTarget);
    Toshi::TMath::Clip(m_vCameraTarget.x, 0.0f, terrain->GetSizeX() - 1);
    Toshi::TMath::Clip(m_vCameraTarget.z, 0.0f, terrain->GetSizeZ() - 1);
    m_vCameraTarget.y = -terrain->GetHeightField()->GetHeight(m_vCameraTarget.x, m_vCameraTarget.z);
    m_fCameraDistance = camera->GetDistance();
    m_fCameraMaxDistance = camera->ConstMaxDistance();
    m_fCameraMinDistance = camera->ConstMinDistance();
    m_fCameraRotation = camera->GetRotation();
    RefreshCamera();
}

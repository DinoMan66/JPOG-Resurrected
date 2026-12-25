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

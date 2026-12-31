// PGUITRTextureFactory: textures from image files in the PPM format.
#include "PGUIRenderer.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "TTextureFactory.h"
#include "TTextureResource.h"

using Toshi::TMath;
using Toshi::TRenderInterface;
using Toshi::TTextureFactory;
using Toshi::TTextureResource;

// Reads a number of at most nine digits and the white space behind it, and returns what comes after them.
char* __stdcall f10006870(char* text, int* value);

// Makes a texture from an image: "P5" is grey with one byte a pixel, "P6" has three bytes a pixel and "P7" (not part of the
// PPM format) four, the last one for the alpha channel. Both sizes must be powers of two.
TTextureResource* PGUITRTextureFactory::ReadPPM(unsigned char* data, int size, int& width, int& height)
{
    if (size < 2) {
        return 0;
    }
    int step;
    int destStep;
    bool alpha;
    bool mask;
    if (data[0] == 'P' && data[1] == '5') {
        step = 1;
        destStep = 4;
        alpha = true;
        mask = true;
    } else if (data[0] == 'P' && data[1] == '6') {
        step = 3;
        destStep = 3;
        alpha = false;
        mask = false;
    } else if (data[0] == 'P' && data[1] == '7') {
        step = 4;
        destStep = 4;
        alpha = true;
        mask = false;
    } else {
        return 0;
    }

    // the rest of the first line and the comment lines
    unsigned char* source = data + 2;
    do {
        while (*source++ != '\n') {
        }
    } while (*source == '#');

    int sourceWidth;
    int sourceHeight;
    int maxValue;
    source = reinterpret_cast<unsigned char*>(f10006870(reinterpret_cast<char*>(source), &sourceWidth));
    source = reinterpret_cast<unsigned char*>(f10006870(reinterpret_cast<char*>(source), &sourceHeight));
    source = reinterpret_cast<unsigned char*>(f10006870(reinterpret_cast<char*>(source), &maxValue));
    if (sourceWidth <= 0 || sourceHeight <= 0) {
        return 0;
    }
    if (TMath::RoundUpPow2(sourceWidth) != sourceWidth || TMath::RoundUpPow2(sourceHeight) != sourceHeight) {
        return 0;
    }
    if (sourceWidth > 20000 || sourceHeight > 20000) {
        return 0;
    }
    int pitch = step * sourceWidth;
    if (sourceHeight * sourceWidth * step > size - (source - data)) {
        return 0;
    }

    // Opaque and fully transparent pixels need only 16 bits.
    if (alpha == true) {
        if (TestRGBA16(source, sourceWidth, sourceHeight, pitch, step) == true) {
            destStep = 2;
        }
    }
    if (step == 3) {
        destStep = 2;
    }
    int destWidth = TMath::RoundUpPow2(sourceWidth);
    int destHeight = TMath::RoundUpPow2(sourceHeight);
    int destPitch = destWidth * destStep;
    int destSize = destHeight * destPitch;
    width = destWidth;
    height = destHeight;

    TTextureFactory* factory = static_cast<TTextureFactory*>(
        m_pDisplayContext->m_pRenderInterface->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(18)));
    TTextureResource* texture;
    if (destStep == 2) {
        unsigned char* dest = new unsigned char[destSize];
        QuantiseRGBA16(source, sourceWidth, sourceHeight, pitch, step, dest, destWidth, destHeight, destPitch, destStep, mask, alpha);
        texture = factory->CreateTextureFromMemory(dest, destSize, 8, destWidth, destHeight);
        delete[] dest;
    } else if (destStep == 4) {
        texture = factory->CreateTextureFromMemory(source, destSize, 0x20, destWidth, destHeight);
    }
    texture->SetAddressModeMode(static_cast<TTextureResource::ADDRESSMODE>(2));
    return texture;
}

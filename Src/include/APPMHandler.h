// APPMHandler (SimJP.exe): a picture from a .ppm file.
#ifndef APPMHANDLER_H
#define APPMHANDLER_H

class APPMHandler
{
public:
    APPMHandler();
    ~APPMHandler();
    unsigned int f4770a0() const;                               // the size of the pixels in bytes
    int f4765b0(const char* fileName, int format, int unk);     // loads the file; the format is 0 or 1 for 16 bit colours, 2 for 32 bit
    unsigned int GetWidth() const
    {
        return m_usWidth;
    }
    unsigned int GetHeight() const
    {
        return m_usHeight;
    }
    void* GetPixels() const
    {
        return m_pPixels;
    }

private:
    /* 0x00 */ int m_iFormat;                                   // names: function (f4765b0)
    /* 0x04 */ unsigned short m_usWidth;
    /* 0x06 */ unsigned short m_usHeight;
    /* 0x08 */ void* m_pPixels;
    /* 0x0C */ unsigned int m_uiWidthMask;
    /* 0x10 */ unsigned int m_uiHeightMask;
};

#endif

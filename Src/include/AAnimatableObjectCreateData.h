// AAnimatableObjectCreateData (SimJP.exe): the settings an animatable object is created from.
#ifndef AANIMATABLEOBJECTCREATEDATA_H
#define AANIMATABLEOBJECTCREATEDATA_H
#include "AFadeDist.h"

class AAnimatableObjectCreateData
{
public:
    void SetCached(bool cached);

public:
    void SetFadeType(AFadeDist::Type type);
    void SetRunAnimSpeed(float speed);
    void SetWalkAnimSpeed(float speed);

private:
    /* 0x00 */ unsigned char m_unk00[0x10];
    /* 0x10 */ float m_fModelSize;
    /* 0x14 */ float m_fWalkAnimSpeed;
    /* 0x18 */ float m_fRunAnimSpeed;
    /* 0x1C */ unsigned int m_uiFlags;
    /* 0x20 */ AFadeDist::Type m_eFadeType;

public:
    void SetModelSize(float size);
};

#endif

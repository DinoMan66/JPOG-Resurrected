// AAnimatableObjectCreateData (SimJP.exe): the settings an animatable object is created from.
#ifndef AANIMATABLEOBJECTCREATEDATA_H
#define AANIMATABLEOBJECTCREATEDATA_H
#include "AFadeDist.h"
#include "TCString.h"
#include "TNodeList.h"

// One animation name in the list of an AAnimatableObjectCreateData
class AAnimNameNode : public Toshi::TNodeList<AAnimNameNode>::TNode
{
public:
    /* 0x0C */ Toshi::TCString m_oName;
};

class AAnimatableObjectCreateData
{
public:
    AAnimatableObjectCreateData();
    ~AAnimatableObjectCreateData();
    void AddAnimName(const Toshi::TCString& name);
    void SetUnitName(const Toshi::TCString& name);
    void SetModelName(const Toshi::TCString& name);
    void SetCached(bool cached);

public:
    void SetFadeType(AFadeDist::Type type);
    void SetRunAnimSpeed(float speed);
    void SetWalkAnimSpeed(float speed);

    // Bit of m_uiFlags
    enum
    {
        FLAG_CACHED = 1
    };

    /* 0x00 */ Toshi::TCString m_oUnitName;
    /* 0x08 */ Toshi::TCString m_oModelName;
    /* 0x10 */ float m_fModelSize;
    /* 0x14 */ float m_fWalkAnimSpeed;
    /* 0x18 */ float m_fRunAnimSpeed;
    /* 0x1C */ unsigned int m_uiFlags;
    /* 0x20 */ AFadeDist::Type m_eFadeType;
    /* 0x24 */ Toshi::TNodeList<AAnimNameNode> m_oAnimNames;

public:
    void SetModelSize(float size);
};

#endif

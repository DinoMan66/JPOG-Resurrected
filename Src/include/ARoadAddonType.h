// ARoadAddonType (SimJP.exe): a kind of thing placed along a road.
#ifndef AROADADDONTYPE_H
#define AROADADDONTYPE_H
#include "TObject.h"

class AUnitFactoryUnitType;

using Toshi::TClass;
using Toshi::TObject;

class ARoadAddonType : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadAddonType)

public:
    enum PositionStyle
    {
    };

    AUnitFactoryUnitType* GetUnitFactoryType();
    int GetParticleType();
    int GetAutoWeight();
    PositionStyle GetPositionStyle();
    struct AModel* GetModelFile();

private:
    void LoadModelFile();

    /* 0x04 */ struct AModel* m_pModelFile;
    /* 0x08 */ PositionStyle m_ePositionStyle;
    /* 0x0C */ int m_iAutoWeight;
    /* 0x10 */ int m_iParticleType;
    /* 0x14 */ AUnitFactoryUnitType* m_pUnitFactoryType;
};

#endif

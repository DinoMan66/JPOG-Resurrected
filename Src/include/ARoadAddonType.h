// ARoadAddonType (SimJP.exe): a kind of thing placed along a road.
#ifndef AROADADDONTYPE_H
#define AROADADDONTYPE_H
#include "TObject.h"
#include "TPString.h"

class PProperties;

class AUnitFactoryUnitType;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ARoadAddonType
{
public:
    ARoadAddonType();

    enum PositionStyle
    {
    };

    // In-class inline: the original never calls it out of line.
    Toshi::TPCString GetModelName()
    {
        return m_oModelName;
    }
    AUnitFactoryUnitType* GetUnitFactoryType()
    {
        return m_pUnitFactoryType;
    }
    int GetParticleType()
    {
        return m_iParticleType;
    }
    int GetAutoWeight()
    {
        return m_iAutoWeight;
    }
    PositionStyle GetPositionStyle()
    {
        return m_ePositionStyle;
    }
    // In-class inline: the original never calls it out of line.
    struct AModel* GetModelFile()
    {
        if (!m_pModelFile)
        {
            LoadModelFile();
        }
        return m_pModelFile;
    }

private:
    void LoadModelFile();

public:
    static const char* m_aszStyleNames[];

private:
    /* 0x00 */ Toshi::TPCString m_oModelName;
    /* 0x04 */ struct AModel* m_pModelFile;
    /* 0x08 */ PositionStyle m_ePositionStyle;
    /* 0x0C */ int m_iAutoWeight;
    /* 0x10 */ int m_iParticleType;
    /* 0x14 */ AUnitFactoryUnitType* m_pUnitFactoryType;

public:
    void Initialise(PProperties const *);

public:
    static float __stdcall GetChanceForStyle(PositionStyle);
};

#endif

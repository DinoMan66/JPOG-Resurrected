// ATerrainSelection (SimJP.exe): the area of terrain the player is pointing at.
#ifndef ATERRAINSELECTION_H
#define ATERRAINSELECTION_H
#include "TObject.h"
#include "TVector.h"

namespace Toshi
{
class TVector2;
}

using Toshi::TClass;
using Toshi::TObject;

class ATerrainSelection : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATerrainSelection)

public:
    enum eTerrainSelectTypeEnum
    {
        TERRAIN_SELECT_SQUARE,
        TERRAIN_SELECT_CIRCLE
    };

    const Toshi::TVector2& GetCenter();
    bool IsSquareSelection();
    bool IsCircleSelection();
    void SetSelectionType(eTerrainSelectTypeEnum type);
    void ClearTerraformObstructions();
    unsigned int GetHeight();
    unsigned int GetWidth();
    void ClearFlags(unsigned char flags);
    void SetFlags(unsigned char flags);
    void SetHeight(unsigned int height);
    void SetWidth(unsigned int width);
    void SetPathSelection(const Toshi::TVector2& start, Toshi::TVector2& end);

protected:
    void BuildCursor();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TVector2 m_oCenter;
    /* 0x2C */ unsigned char m_unk2C[0xC];
    /* 0x38 */ unsigned int m_uiWidth;
    /* 0x3C */ unsigned int m_uiHeight;
    /* 0x40 */ unsigned char m_unk40[4];
    /* 0x44 */ unsigned char m_ucFlags;
    /* 0x45 */ unsigned char m_unk45[3];
    /* 0x48 */ eTerrainSelectTypeEnum m_eSelectionType;
    /* 0x4C */ unsigned char m_unk4C[0x60];
    /* 0xAC */ int m_iNumTerraformObstructions;

public:
    void SetCenter(Toshi::TVector2 const&);

public:
    void SetSquareSelection(unsigned int, unsigned int);

public:
    bool Raise(float);

public:
    bool Lower(float);
};

#endif

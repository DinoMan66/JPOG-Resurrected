// ABuildingExit (SimJP.exe): a doorway of a building and its road connection.
#ifndef ABUILDINGEXIT_H
#define ABUILDINGEXIT_H
#include "TObject.h"
#include "TVector.h"

class ARoadPoint;
class ASafariPoint;
class AUnitBuilding;

using Toshi::TClass;
using Toshi::TObject;

class ABuildingExit : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildingExit)

public:
    void GetRoadPosition(Toshi::TVector2& position);
    void SetFlags(int flags);
    bool DoesHaveAnyInteriorLinks() const;
    const bool IsFlagSafariRest() const;
    const bool IsFlagSafariEnd() const;
    const bool IsFlagSafariStart() const;
    const bool IsFlagMarker() const;
    const bool IsFlagSnapToStart() const;
    const bool IsFlagInteriorOnly() const;
    const int GetFlags() const;
    ASafariPoint* GetSafariPoint() const;
    ARoadPoint* GetRoadPoint() const;
    const Toshi::TVector3& GetDirection() const;
    const Toshi::TVector3& GetPosition() const;
    void SetSafariPoint(AUnitBuilding* building, ASafariPoint* point);
    const bool IsNormalRoadPoint() const;
    const bool IsSafariRoadPoint() const;

private:
    /* 0x04 */ Toshi::TVector3 m_oPosition;
    /* 0x10 */ Toshi::TVector3 m_oDirection;
    /* 0x1C */ ARoadPoint* m_pRoadPoint;
    /* 0x20 */ ASafariPoint* m_pSafariPoint;
    /* 0x24 */ int m_iFlags;
    /* 0x28 */ int m_iRoadX;
    /* 0x2C */ int m_iRoadY;
    /* 0x30 */ unsigned char m_unk30[0xC];
    /* 0x3C */ int m_iNumInteriorLinks;

public:
    void SetPosition(const Toshi::TVector3& position, const Toshi::TVector3& direction);
};

#endif

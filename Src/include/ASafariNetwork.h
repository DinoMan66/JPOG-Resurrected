// ASafariNetwork (SimJP.exe): the route network of the safari rides.
#ifndef ASAFARINETWORK_H
#define ASAFARINETWORK_H
#include "TObject.h"
#include "TVector.h"

class ASafariPoint;

class AZone;

using Toshi::TClass;
using Toshi::TObject;

class ASafariNetwork : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariNetwork)

public:
    void ResetNetwork();
    int GetPathLength();
    int GetIteratorIndex();
    unsigned int GetLastKnownDir();
    virtual void StepRecompute();
    virtual void Draw();
    virtual void Recompute();
    int GetWaypointCount();

private:
    virtual void BuildBaseZone();
    virtual void AddObstacle(AZone& zone);
    virtual void AddObstacle(Toshi::TVector2* points, int count, bool closed);
    void RemoveTrees(Toshi::TVector2& from, Toshi::TVector2& to);

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ ASafariPoint* m_pStartPoint;
    /* 0x10 */ unsigned char m_unk10[0x4];
    /* 0x14 */ int m_iWaypointCount;
    /* 0x18 */ unsigned char m_unk18[0x60];
    /* 0x78 */ unsigned int m_uiLastKnownDir;
    /* 0x7C */ ASafariPoint* m_pCurrentPoint;
    /* 0x80 */ int m_iIteratorIndex;
    /* 0x84 */ unsigned char m_unk84[4];
    /* 0x88 */ int m_iPathLength;

public:
    ASafariPoint* GetStartPoint();

public:
    ASafariPoint* GetSafariPoint(int index);
    ASafariPoint* GetSafariPoint(int index, bool& found);
};

#endif

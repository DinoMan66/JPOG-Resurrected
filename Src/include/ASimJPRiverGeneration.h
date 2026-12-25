// ASimJPRiverGeneration (SimJPTerrain.dll, Z:\Projects\SimJP\Source\world\ASimJPRiverGeneration.cpp):
// a river as a line of points, made by midpoint displacement: the ends are set, then Split moves each
// segment's midpoint by a random amount and splits both halves again.
// 0x20 bytes; operator= is compiler-generated.
#ifndef ASIMJPRIVERGENERATION_H
#define ASIMJPRIVERGENERATION_H
#include "SimJPTerrainAPI.h"
#include "TVector.h"

class ASimJPHeightFieldGeneration;

class SIMJPTERRAIN_API ASimJPRiverGeneration
{
public:
    ASimJPRiverGeneration(int noOfPoints);
    ASimJPRiverGeneration(int noOfPoints, float roughness, float startX, float startY, float endX, float endY,
                          float minX, float minY, float maxX, float maxY);
    ~ASimJPRiverGeneration();

    void Calc(float roughness, float startX, float startY, float endX, float endY, float minX, float minY, float maxX,
              float maxY);
    ASimJPHeightFieldGeneration* ConvertToHeightField(int width, int height, bool);
    int GetNoOfPoints();
    void GetPoint(int index, float& x, float& y);

private:
    void CreateRiver(float roughness, float startX, float startY, float endX, float endY);
    void Split(int first, int last);

    /* 0x00 */ Toshi::TVector2* m_pPoints;
    /* 0x04 */ float m_fRoughness;          // how far Split moves a midpoint (name invented)
    /* 0x08 */ int m_iNoOfPoints;
    /* 0x0C */ float m_fStep;               // 1 / number of points (name invented)
    /* 0x10 */ float m_fMinX;               // Split keeps every point inside these bounds
    /* 0x14 */ float m_fMinY;
    /* 0x18 */ float m_fMaxX;
    /* 0x1C */ float m_fMaxY;
};

#endif

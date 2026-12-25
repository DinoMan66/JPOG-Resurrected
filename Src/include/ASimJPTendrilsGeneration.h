// ASimJPTendrilsGeneration (SimJPTerrain.dll, Z:\Projects\SimJP\Source\world\
// ASimJPTendrilsGeneration.cpp): a tree of branching tendrils (ASimJPSingleTendril), walked
// depth first with GetNext / ResetTraversal. Copy constructor and operator= are compiler-generated.
#ifndef ASIMJPTENDRILSGENERATION_H
#define ASIMJPTENDRILSGENERATION_H
#include "SimJPTerrainAPI.h"

class SIMJPTERRAIN_API ASimJPTendrilsGeneration
{
public:
    // 0x20 bytes
    class SIMJPTERRAIN_API ASimJPSingleTendril
    {
    public:
        ASimJPSingleTendril(float x, float y, float dirX, float dirY, float, int, int, float, int depth, float);
        ~ASimJPSingleTendril();

        ASimJPSingleTendril* GetNext();
        void ResetTraversal();

    private:
        friend class ASimJPTendrilsGeneration;   // Normalize scales every tendril

        /* 0x00 */ float m_fX;                  // start point
        /* 0x04 */ float m_fY;
        /* 0x08 */ float m_fDirX;               // unit direction
        /* 0x0C */ float m_fDirY;
        /* 0x10 */ float m_fLength;
        /* 0x14 */ short m_sNoOfChildren;
        /* 0x18 */ ASimJPSingleTendril** m_ppChildren;
        /* 0x1C */ short m_sCurChild;           // traversal: child being walked
        /* 0x1E */ bool m_bVisited;             // traversal: this tendril has been returned
    };

    ASimJPTendrilsGeneration(short noOfTendrils, float, int, int, float, float, int, float);
    ~ASimJPTendrilsGeneration();

    void Normalize();
    int GetNumberOfTendrils() { return m_sNoOfTendrils; }
    ASimJPSingleTendril* GetTendril(int index);

private:
    /* 0x00 */ ASimJPSingleTendril** m_ppTendrils;
    /* 0x04 */ short m_sNoOfTendrils;
};

#endif

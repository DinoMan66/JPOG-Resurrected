// ASimJPPrevTerrain (SimJPTerrain.dll, Z:\Projects\SimJP\Source\world\ASimJPPrevTerrain.cpp): the
// terrain of the new-game preview: an ASimJPTerrain with its own strata and shadow buffers and no grass.
// 0x6D0 bytes, no members of its own.
#ifndef ASIMJPPREVTERRAIN_H
#define ASIMJPPREVTERRAIN_H
#include "ASimJPTerrain.h"

class SIMJPTERRAIN_API ASimJPPrevTerrain : public ASimJPTerrain
{
    TOSHI_DECLARE_CLASS(ASimJPPrevTerrain)

public:
    ASimJPPrevTerrain();
    virtual ~ASimJPPrevTerrain();

    virtual void ComputeStrataBuffer(Toshi::TStrataFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 11
    virtual void ComputeShadowBuffer(Toshi::TShadowFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 12
    virtual unsigned int ComputeGrassMask(Toshi::TTerrainSection* pSection);                 // slot 14
    virtual void Create(unsigned int sizeX, unsigned int sizeZ, Toshi::TRenderInterface* pRenderer,
                        const char* pName);                                                  // slot 16
};

#endif

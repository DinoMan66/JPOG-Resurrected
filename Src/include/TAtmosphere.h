// Toshi::TSun and TAtmosphere (TRenderD3DInterface.dll): the members the shader DLLs call.
#ifndef TATMOSPHERE_H
#define TATMOSPHERE_H
#include "TRenderD3DAPI.h"

namespace Toshi {

class TRENDERD3D_API TSun
{
public:
    void SetIntensity(float intensity);
    void SetTheta(float theta);
};

class TRENDERD3D_API TAtmosphere
{
public:
    void SetAtmHGg(float g);
    void SetAtmInscatteringMult(float multiplier);
    void SetAtmBetaMieMult(float multiplier);
    void SetAtmBetaRayMult(float multiplier);
};

} // namespace Toshi
#endif

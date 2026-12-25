// AHQualities (SimJP.exe): final level of one habitat quality.
#include "AEnclosureAnalyser.h"

void AHQualities::SetHabitatFinalLevel(AQualities::QualityTypes type, float level)
{
    m_unk14[type] = level;
}

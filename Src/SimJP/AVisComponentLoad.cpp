// AVisComponent: loading a visitor attraction.
#include "AVisComponent.h"
#include "AEnclosureAnalyser.h"
#include "ASaveData.h"
#include "AEnclosureAnalyser.h"
#include "ASaveData.h"

bool AVisComponent::Deserialise(ASaveData& data)
{
    data.GetValue("VisitorCapacity", m_iCapacity);
    data.GetValue("VisitorCost", m_iVisitorCost);
    data.GetValue("VisitorFee", m_iVisitorFee);
    data.GetValue("AttractionName", m_iAttractionName);
    m_iPopulation = 0;
    AHQualities* qualities = const_cast<AHQualities*>(GetDinoHabitatQualities());
    if (qualities)
        qualities->SetSpecialisedQuality(m_iAttractionName);
    return true;
}

// AVaccinateServiceTarget: a job to vaccinate the dinosaurs.
#include "AVaccinateServiceTarget.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVaccinateServiceTarget)

bool AVaccinateServiceTarget::GetVaccinate(DISEASE_TYPES type) const
{
    return m_abVaccinate[type];
}

void AVaccinateServiceTarget::RemoveVaccine(DISEASE_TYPES type)
{
    m_abVaccinate[type] = false;
}

void AVaccinateServiceTarget::AddVaccine(DISEASE_TYPES type)
{
    m_abVaccinate[type] = true;
}

// The same unit and the same vaccines
bool AVaccinateServiceTarget::IsMatch(AServiceTarget& target) const
{
    if (target.GetType() != GetType() || target.GetUnit() != GetUnit())
    {
        return false;
    }
    for (int i = 0; i < 7; i++)
    {
        if (m_abVaccinate[i] != static_cast<AVaccinateServiceTarget&>(target).m_abVaccinate[i])
        {
            return false;
        }
    }
    return true;
}

bool AVaccinateServiceTarget::IsMatch(AUnit* unit) const
{
    return AServiceTarget::IsMatch(unit);
}

bool AVaccinateServiceTarget::IsValid() const
{
    bool valid = false;
    if (GetUnit())
        valid = true;
    return valid;
}

AVaccinateServiceTarget::~AVaccinateServiceTarget()
{
}

AVaccinateServiceTarget::AVaccinateServiceTarget(AUnit* unit)
    : AServiceTarget(unit, (TargetType)6, 100, 0)
{
    for (int i = 0; i < 7; ++i)
    {
        m_abVaccinate[i] = false;
    }
}

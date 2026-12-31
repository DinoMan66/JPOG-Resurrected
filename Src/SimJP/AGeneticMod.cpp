// AGeneticMod: a change to the DNA of a dinosaur.
#include "ADinoInfo.h"

AGeneticMod::AGeneticMod()
{
    m_unk06 = 1;
    m_acUnk00[0] = 0;
    m_acUnk00[1] = 0;
    m_acUnk00[2] = 0;
    m_acUnk00[3] = 0;
    m_acUnk00[4] = 0;
    m_cLethalGene = 0;
}

AGeneticMod::~AGeneticMod()
{
}

AGeneticMod& AGeneticMod::operator=(const AGeneticMod& other)
{
    m_acUnk00[0] = other.m_acUnk00[0];
    m_acUnk00[1] = other.m_acUnk00[1];
    m_acUnk00[2] = other.m_acUnk00[2];
    m_acUnk00[3] = other.m_acUnk00[3];
    m_acUnk00[4] = other.m_acUnk00[4];
    m_cLethalGene = other.m_cLethalGene;
    return *this;
}

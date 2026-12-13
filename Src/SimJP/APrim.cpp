// APrim: a collision primitive.
#include "APrim.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APrim)

APrim::~APrim()
{
}

APrim::APrim(PrimType type) : m_ePrimType(type)
{
}

APrim::APrim(const APrim& other) : Toshi::TObject(other), m_ePrimType(other.m_ePrimType)
{
}

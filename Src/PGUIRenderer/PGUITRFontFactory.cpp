// GUI font factory: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"

using Toshi::TClass;
using Toshi::TObject;
using Toshi::TPCString;

void __stdcall PGUITRFontFactory::DeinitialiseStatic()
{
}

void __stdcall PGUITRFontFactory::InitialiseStatic()
{
}

TObject* __stdcall PGUITRFontFactory::CreateObjectInPlace(void* p)
{
    return new (p) PGUITRFontFactory;
}

TObject* __stdcall PGUITRFontFactory::CreateObject()
{
    return new PGUITRFontFactory;
}

TClass& PGUITRFontFactory::GetClass() const
{
    return m_sClass;
}

int PGUITRFontFactory::GetFontCount() const
{
    return m_iFontCount;
}

PGUITRFontFactory::Font* PGUITRFontFactory::GetFont(int id) const
{
    return m_ppFonts[id];
}

bool PGUITRFontFactory::IsFontIDValid(int id) const
{
    if (id >= 0)
    {
        if (id < m_iFontCount)
        {
            return true;
        }
        return false;
    }
    return false;
}

const TPCString& PGUITRFontFactory::GetFontName(int id) const
{
    return m_ppFonts[id]->GetName();
}

void PGUITRFontFactory::Create(PGUITRDisplayContext* context)
{
    m_pDisplayContext = context;
}

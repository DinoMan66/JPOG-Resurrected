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
    return m_oFonts.Count();
}

PGUITRFontFactory::Font* PGUITRFontFactory::GetFont(int id) const
{
    return m_oFonts[id];
}

bool PGUITRFontFactory::IsFontIDValid(int id) const
{
    if (id < 0)
        return false;
    return id < m_oFonts.Count() ? true : false;
}

const TPCString& PGUITRFontFactory::GetFontName(int id) const
{
    return m_oFonts[id]->GetName();
}

void PGUITRFontFactory::Create(PGUITRDisplayContext* context)
{
    m_pDisplayContext = context;
}

PGUITRFontFactory::PGUITRFontFactory()
    : m_oFonts(10), m_pDisplayContext(0)
{
}

PGUITRFontFactory::~PGUITRFontFactory()
{
}

PGUITRFontFactory::Font::Font()
{
}

PGUITRFontFactory::Font::Font(const TPCString& name)
    : m_name(name)
{
}

// The number of the font with the name, or -1
int PGUITRFontFactory::FindFontID(const Toshi::TPCString& name)
{
    for (Toshi::TArray<Font*>::Iterator it(m_oFonts); it.IsValid(); ++it) {
        if (name == (*it)->GetName()) {
            return it.m_index;
        }
    }
    return -1;
}

int PGUITRFontFactory::GetFontID(const TPCString& name)
{
    int id = FindFontID(name);
    if (id != -1)
    {
        return id;
    }
    m_oFonts.Add(new Font(name));
    return m_oFonts.Count() - 1;
}

// ASteerLine: the lines of one square.
#include "ASteerManager.h"

// A point at the left side of the square.
void __stdcall ASteerLine::f492f60(ASteerLine* line, int x, int z, float scale)
{
    line->m_oEnd.x = line->m_oStart.x = x * scale;
    line->m_oEnd.y = line->m_oStart.y = (z + 0.5f) * scale;
    line->m_unk10 = false;
}

// A point at the top side of the square.
void __stdcall ASteerLine::f492f90(ASteerLine* line, int x, int z, float scale)
{
    line->m_oEnd.x = line->m_oStart.x = (x + 0.5f) * scale;
    line->m_oEnd.y = line->m_oStart.y = z * scale;
    line->m_unk10 = false;
}

// A point in the middle of the square.
void __stdcall ASteerLine::f492fc0(ASteerLine* line, int x, int z, float scale)
{
    line->m_oEnd.x = line->m_oStart.x = (x + 0.5f) * scale;
    line->m_oEnd.y = line->m_oStart.y = (z + 0.5f) * scale;
    line->m_unk10 = true;
}

// The bottom side of the square.
void __stdcall ASteerLine::f492ff0(ASteerLine* line, int x, int z, float scale)
{
    line->m_oStart.x = x * scale;
    line->m_oEnd.x = (x + 1.0f) * scale;
    line->m_oEnd.y = line->m_oStart.y = (z + 1.0f) * scale;
    line->m_unk10 = false;
}

// The right side of the square.
void __stdcall ASteerLine::f493040(ASteerLine* line, int x, int z, float scale)
{
    line->m_oEnd.x = line->m_oStart.x = (x + 1.0f) * scale;
    line->m_oStart.y = z * scale;
    line->m_oEnd.y = (z + 1.0f) * scale;
    line->m_unk10 = false;
}

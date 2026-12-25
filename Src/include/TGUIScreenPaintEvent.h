// Toshi::TGUIScreenPaintEvent: thrown while a screen paints itself.
#ifndef TGUISCREENPAINTEVENT_H
#define TGUISCREENPAINTEVENT_H

namespace Toshi
{

class TGUIScreenPaintEvent
{
public:
    /* 0x00 */ int m_iPhase;           // name: caller (AUnitSelection::RenderCallouts draws in phase 0)
};

} // namespace Toshi

#endif

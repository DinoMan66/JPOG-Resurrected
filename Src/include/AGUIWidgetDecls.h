// Declarations of the Toshi GUI types that the SimJP widgets' registration data refers to.
#ifndef AGUIWIDGETDECLS_H
#define AGUIWIDGETDECLS_H

namespace Toshi
{
class TGUIWidgetInfo;

class TGUIPropertySpec
{
public:
    struct Comparator;
};

template <class T> class TArray;
template <class T, class Comparator> class TSortedArray;
}

#endif

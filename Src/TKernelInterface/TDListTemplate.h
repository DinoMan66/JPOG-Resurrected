// TDList<T, N> (Z:\Toshi\Source\TKernel): the typed doubly linked list; the name comes from TFileManager::FindFileSystem's
// decorated name. What the second parameter means is not known.
#ifndef TDLISTTEMPLATE_H
#define TDLISTTEMPLATE_H
#include "TGenericLists.h"

namespace Toshi {

template <class T, int N>
class TDList : public TGenericDList
{
};

} // namespace Toshi
#endif

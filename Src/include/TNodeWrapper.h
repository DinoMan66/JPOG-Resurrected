// Toshi::TNodeWrapper<T> / TConstNodeWrapper<T> (recorded in exported function names): a list node that
// points at an object, so that the object can be in any number of lists.
#ifndef TNODEWRAPPER_H
#define TNODEWRAPPER_H
#include "TNodeList.h"

namespace Toshi
{

template <class T>
class TNodeWrapper : public TNodeList< TNodeWrapper<T> >::TNode
{
public:
    TNodeWrapper(T* object) : m_pObject(object) {}
    ~TNodeWrapper() {}

    T* GetObject() const { return m_pObject; }

private:
    /* 0x0C */ T* m_pObject;
};

template <class T>
class TConstNodeWrapper : public TNodeList< TConstNodeWrapper<T> >::TNode
{
public:
    TConstNodeWrapper(const T* object) : m_pObject(object) {}
    ~TConstNodeWrapper() {}

    const T* GetObject() const { return m_pObject; }

private:
    /* 0x0C */ const T* m_pObject;
};

} // namespace Toshi
#endif

// Toshi::TMap_TPair / TComparator: the key and value pairs of the input maps. The names come from the decorated names
// of TGUIInputContext::FindInputMapping and AInputMap::FindInputMapping.
#ifndef TMAP_H
#define TMAP_H
#include "TSortedArray.h"

namespace Toshi {

template <class T>
struct TComparator
{
    static bool IsEqual(const T& a, const T& b) { return a == b; }
    static int Compare(const T& a, const T& b)
    {
        if (a < b)
        {
            return -1;
        }
        return a == b ? 0 : 1;
    }
};

template <class K, class V, class Comparator>
class TMap_TPair
{
public:
    TMap_TPair() {}
    TMap_TPair(const K& key) { m_oKey = key; }      // an assignment: the original calls TPCString::operator= here
    TMap_TPair(const K& key, const V& value) : m_oKey(key), m_oValue(value) {}
    ~TMap_TPair() {}

    // The pairs of a map are kept in the order of their keys
    static int Compare(const TMap_TPair& a, const TMap_TPair& b)
    {
        return Comparator::Compare(a.m_oKey, b.m_oKey);
    }

    K m_oKey;       // +0
    V m_oValue;     // +4
};

// The map itself: the pairs in a sorted array (16 bytes).
template <class K, class V, class Comparator>
class TMap : public TSortedArray< TMap_TPair<K, V, Comparator>, TMap_TPair<K, V, Comparator> >
{
public:
    typedef TMap_TPair<K, V, Comparator> Pair;
    typedef typename TArray<Pair>::Iterator Iterator;

    TMap() {}
    explicit TMap(int grow) : TSortedArray<Pair, Pair>(grow) {}
    TMap(int grow, int capacity) : TSortedArray<Pair, Pair>(grow, capacity) {}

    // names: guess (AInputMap::FindInputMapping, AInputMap::AddInputMapping)
    Iterator FindKey(const K& key)
    {
        return Find(Pair(key));
    }
    // The same with a pair of its own.  name: guess (TLocale::FindLocaleInfo clears the key first)
    Iterator FindPair(const K& key)
    {
        Pair pair;
        pair.m_oKey = key;
        return Find(pair);
    }
    void Insert(const K& key, const V& value)
    {
        bool found = false;
        Pair pair(key, value);
        Iterator position = this->FindSorted(pair, found);
        this->InsertAt(position.m_index, 1);
        this->m_data[position.m_index] = pair;
    }
};

} // namespace Toshi
#endif

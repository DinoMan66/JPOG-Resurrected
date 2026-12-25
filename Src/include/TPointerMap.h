// A table with pointers as keys: THashMap with another way to choose the bucket. The class is not named anywhere.   name: guess
#ifndef TPOINTERMAP_H
#define TPOINTERMAP_H
#include "TNewDelete.h"

// A key that is a pointer is its own hash value.
template <class K>
struct TPointerHash
{
    static unsigned int Hash(const K& key)
    {
        return reinterpret_cast<unsigned int>(key);
    }
};

template <class K, class V, class Hasher = TPointerHash<K> >
class TPointerMap
{
public:
    struct Node
    {
        Node(const K& key, const V& value) : m_oKey(key), m_oValue(value), m_pNext(0) {}

        /* 0x00 */ K m_oKey;
        /* 0x04 */ V m_oValue;
        /* 0x08 */ Node* m_pNext;
    };

    bool Get(const K& key, V& value) const
    {
        for (const Node* node = m_ppBuckets[GetBucket(key)]; node; node = node->m_pNext)
        {
            if (node->m_oKey == key)
            {
                value = node->m_oValue;
                return true;
            }
        }
        return false;
    }
    void Set(const K& key, const V& value)
    {
        unsigned int bucket = GetBucket(key);
        Node* previous = 0;
        for (Node* node = m_ppBuckets[bucket]; node; node = node->m_pNext)
        {
            if (node->m_oKey == key)
            {
                node->m_oValue = value;
                return;
            }
            previous = node;
        }
        Node* added = new Node(key, value);
        if (previous)
        {
            previous->m_pNext = added;
        }
        else
        {
            m_ppBuckets[bucket] = added;
        }
        m_iCount++;
    }

private:
    unsigned int GetBucket(const K& key) const
    {
        return Hasher::Hash(key) % m_iNumBuckets;
    }

    /* 0x00 */ int m_iCount;
    /* 0x04 */ int m_iNumBuckets;
    /* 0x08 */ Node** m_ppBuckets;
};

#endif

// A table of keys and values in singly linked buckets. SimJP has it inlined for AUnitManager's list of the unit types
// that were created; the class is not named anywhere.   name: guess
#ifndef THASHMAP_H
#define THASHMAP_H
#include "TPString.h"
#include "TSystem.h"

template <class V>
class THashMap
{
public:
    struct Node
    {
        Node(const Toshi::TPCString& key, const V& value) : m_oKey(key), m_oValue(value), m_pNext(0) {}
        ~Node()
        {
            if (m_pNext)
            {
                delete m_pNext;
            }
        }

        /* 0x00 */ Toshi::TPCString m_oKey;
        /* 0x04 */ V m_oValue;
        /* 0x08 */ Node* m_pNext;
    };

    // Goes through the buckets one after the other
    class Iterator
    {
    public:
        Iterator(const THashMap* map) : m_iBucket(-1), m_pNode(0), m_pMap(map) {}
        Node* operator->() const { return m_pNode; }
        bool operator!=(const Iterator& other) const
        {
            return m_iBucket != other.m_iBucket || m_pNode != other.m_pNode || m_pMap != other.m_pMap;
        }
        void operator++()
        {
            if (m_pNode)
            {
                m_pNode = m_pNode->m_pNext;
            }
            while (!m_pNode)
            {
                if (++m_iBucket >= m_pMap->m_iNumBuckets)
                {
                    m_iBucket = -1;
                    return;
                }
                m_pNode = m_pMap->m_ppBuckets[m_iBucket];
            }
        }

    private:
        /* 0x00 */ int m_iBucket;
        /* 0x04 */ Node* m_pNode;
        /* 0x08 */ const THashMap* m_pMap;
    };

    THashMap() : m_iCount(0), m_ppBuckets(0)
    {
        SetNumBuckets(17);
    }
    ~THashMap()
    {
        Clear();
    }

    int Count() const { return m_iCount; }
    Iterator Begin() const
    {
        Iterator it(this);
        ++it;
        return it;
    }
    Iterator End() const { return Iterator(this); }

    bool Contains(const Toshi::TPCString& key) const
    {
        for (const Node* node = m_ppBuckets[GetBucket(key)]; node; node = node->m_pNext)
        {
            if (node->m_oKey == key)
            {
                return true;
            }
        }
        return false;
    }

    const Node* Find(const Toshi::TPCString& key) const
    {
        for (const Node* node = m_ppBuckets[GetBucket(key)]; node; node = node->m_pNext)
        {
            if (node->m_oKey == key)
            {
                return node;
            }
        }
        return 0;
    }
    // Copies the value of the key; false when there is none
    bool Get(const Toshi::TPCString& key, V& value) const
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
    void Set(const Toshi::TPCString& key, const V& value)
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
    unsigned int GetBucket(const Toshi::TPCString& key) const
    {
        return Toshi::TSystem::HashString(key->GetString(0)) % m_iNumBuckets;
    }
    void SetNumBuckets(unsigned int numBuckets)
    {
        m_ppBuckets = reinterpret_cast<Node**>(tmalloc(numBuckets * sizeof(Node*), 0, -1));
        m_iNumBuckets = numBuckets;
        m_iCount = 0;
        for (int i = 0; i < m_iNumBuckets; i++)
        {
            m_ppBuckets[i] = 0;
        }
    }
    void Clear()
    {
        if (m_ppBuckets)
        {
            for (int i = 0; i < m_iNumBuckets; i++)
            {
                if (m_ppBuckets[i])
                {
                    delete m_ppBuckets[i];
                    m_ppBuckets[i] = 0;
                }
            }
        }
        m_iCount = 0;
        if (m_ppBuckets)
        {
            tfree(m_ppBuckets);
            m_ppBuckets = 0;
        }
        m_iNumBuckets = 0;
    }

    /* 0x00 */ int m_iCount;
    /* 0x04 */ int m_iNumBuckets;
    /* 0x08 */ Node** m_ppBuckets;
};

#endif

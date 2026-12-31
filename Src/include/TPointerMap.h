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
        ~Node()
        {
            if (m_pNext)
            {
                delete m_pNext;
            }
        }

        /* 0x00 */ K m_oKey;
        /* 0x04 */ V m_oValue;
        /* 0x08 */ Node* m_pNext;
    };

    // Goes through the nodes of every bucket
    class Iterator
    {
    public:
        Iterator(const TPointerMap& map) : m_iBucket(-1), m_pNode(0), m_pMap(&map) {}

        Iterator& operator++()
        {
            if (m_pNode)
            {
                m_pNode = m_pNode->m_pNext;
            }
            if (!m_pNode)
            {
                m_iBucket++;
                while (m_iBucket < m_pMap->m_iNumBuckets && !m_pMap->m_ppBuckets[m_iBucket])
                {
                    m_iBucket++;
                }
                if (m_iBucket < m_pMap->m_iNumBuckets)
                {
                    m_pNode = m_pMap->m_ppBuckets[m_iBucket];
                }
                else
                {
                    m_iBucket = -1;
                    m_pNode = 0;
                }
            }
            return *this;
        }
        bool operator!=(const Iterator& other) const
        {
            return m_iBucket != other.m_iBucket || m_pNode != other.m_pNode || m_pMap != other.m_pMap;
        }
        Node* operator->() const
        {
            return m_pNode;
        }

    private:
        /* 0x00 */ int m_iBucket;
        /* 0x04 */ Node* m_pNode;
        /* 0x08 */ const TPointerMap* m_pMap;
    };
    friend class Iterator;

    Iterator Begin() const
    {
        Iterator first(*this);
        ++first;
        return first;
    }
    Iterator End() const
    {
        return Iterator(*this);
    }

    explicit TPointerMap(int numBuckets = 17)
    {
        m_ppBuckets = 0;
        m_iCount = 0;
        SetNumBuckets(numBuckets);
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
    }
    ~TPointerMap()
    {
        Clear();
        if (m_ppBuckets)
        {
            tfree(m_ppBuckets);
            m_ppBuckets = 0;
        }
        m_iNumBuckets = 0;
    }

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
    void SetNumBuckets(int numBuckets)
    {
        m_ppBuckets = reinterpret_cast<Node**>(tmalloc(numBuckets * sizeof(Node*), 0, -1));
        m_iNumBuckets = numBuckets;
        m_iCount = 0;
        for (int i = 0; i < m_iNumBuckets; i++)
        {
            m_ppBuckets[i] = 0;
        }
    }
    unsigned int GetBucket(const K& key) const
    {
        return Hasher::Hash(key) % m_iNumBuckets;
    }

    /* 0x00 */ int m_iCount;
    /* 0x04 */ int m_iNumBuckets;
    /* 0x08 */ Node** m_ppBuckets;
};

#endif

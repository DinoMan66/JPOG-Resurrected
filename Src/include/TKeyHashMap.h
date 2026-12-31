// Toshi::THashMap<K, V, Hash, Equal>: keys and values in singly linked buckets. The class and its template arguments are
// recorded in TGUIFont's exported statics (ms_oJpnNoPreBreakTable, ms_oJpnNoPostBreakTable); the members come from the
// out-of-line insert that TGUIFont::InitialiseStatic calls (TGuiInterface 0x1000e510).  member names: guess
// SimJP's own map with TPCString keys is the global ::THashMap in THashMap.h.
// Include TNewDelete.h before this header where Insert is used, so that its nodes come from tmalloc.
#ifndef TKEYHASHMAP_H
#define TKEYHASHMAP_H

namespace Toshi {

template <class T>
struct THash
{
    static unsigned int Hash(const T& key) { return key; }
};

template <class T>
struct TEqual
{
    static bool Equal(const T& a, const T& b) { return a == b; }
};

template <class K, class V, class Hash, class Equal>
class THashMap
{
public:
    struct Node
    {
        Node(const K& key, const V& value) : m_oKey(key), m_oValue(value), m_pNext(0) {}
        ~Node() { delete m_pNext; }

        /* 0x00 */ K m_oKey;
        /* ---- */ V m_oValue;
        /* ---- */ Node* m_pNext;
    };

    THashMap(int numBuckets)
    {
        m_ppBuckets = 0;
        m_iCount = 0;
        SetNumBuckets(numBuckets);
    }
    ~THashMap()
    {
        Clear();
        if (m_ppBuckets != 0) {
            delete[] m_ppBuckets;
            m_ppBuckets = 0;
        }
        m_iNumBuckets = 0;
    }
    void SetNumBuckets(int numBuckets)
    {
        m_ppBuckets = new Node*[numBuckets];
        m_iNumBuckets = numBuckets;
        m_iCount = 0;
        for (int i = 0; i < m_iNumBuckets; i++) {
            m_ppBuckets[i] = 0;
        }
    }
    void Clear()
    {
        if (m_ppBuckets != 0) {
            for (int i = 0; i < m_iNumBuckets; i++) {
                if (m_ppBuckets[i] != 0) {
                    delete m_ppBuckets[i];
                    m_ppBuckets[i] = 0;
                }
            }
        }
        m_iCount = 0;
    }

    unsigned int GetBucket(K key) const { return Hash::Hash(key) % m_iNumBuckets; }

    // Adds the key, or gives the key that is there already the new value
    void Insert(const K& key, const V& value);
    bool Contains(K key) const
    {
        for (const Node* node = m_ppBuckets[GetBucket(key)]; node != 0; node = node->m_pNext) {
            if (Equal::Equal(node->m_oKey, key)) {
                return true;
            }
        }
        return false;
    }
    // Leaves the value alone when the key is not in the map
    bool Find(K key, V& value) const
    {
        for (const Node* node = m_ppBuckets[GetBucket(key)]; node != 0; node = node->m_pNext) {
            if (Equal::Equal(node->m_oKey, key)) {
                value = node->m_oValue;
                return true;
            }
        }
        return false;
    }
    bool Remove(const K& key)
    {
        unsigned int bucket = Hash::Hash(key) % m_iNumBuckets;
        Node* previous = 0;
        for (Node* node = m_ppBuckets[bucket]; node != 0; node = node->m_pNext) {
            if (node->m_oKey == key) {
                if (previous != 0)
                    previous->m_pNext = node->m_pNext;
                else
                    m_ppBuckets[bucket] = node->m_pNext;
                node->m_pNext = 0;
                delete node;
                m_iCount--;
                return true;
            }
            previous = node;
        }
        return false;
    }

private:
    /* 0x00 */ int m_iCount;
    /* 0x04 */ int m_iNumBuckets;
    /* 0x08 */ Node** m_ppBuckets;
};

template <class K, class V, class Hash, class Equal>
void THashMap<K, V, Hash, Equal>::Insert(const K& key, const V& value)
{
    unsigned int bucket = Hash::Hash(key) % m_iNumBuckets;
    Node** buckets = m_ppBuckets;
    Node* previous = 0;
    for (Node* node = buckets[bucket]; node != 0; node = node->m_pNext) {
        if (Equal::Equal(node->m_oKey, key)) {
            node->m_oValue = value;
            return;
        }
        previous = node;
    }
    Node* added = new Node(key, value);
    if (previous == 0) {
        buckets[bucket] = added;
    } else {
        previous->m_pNext = added;
    }
    m_iCount++;
}

} // namespace Toshi
#endif

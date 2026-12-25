// ARandVector (SimJP.exe): picks one of several items at random, by their weights.
// name: the type of the exported AInteriorPath::sm_oNextPathsRandVector; the member names are guesses
#ifndef ARANDVECTOR_H
#define ARANDVECTOR_H
#include "TNewDelete.h"

template <class T>
class ARandVector
{
public:
    ARandVector(int maximum) : m_iTotal(0), m_iCount(0), m_iMaximum(maximum)
    {
        m_aSums = new T[maximum];
    }
    ~ARandVector()
    {
        delete[] m_aSums;
    }
    void Add(T weight)
    {
        if (m_iCount == 0)
        {
            m_aSums[m_iCount] = weight;
        }
        else
        {
            m_aSums[m_iCount] = m_aSums[m_iCount - 1] + weight;
        }
        m_iCount++;
        m_iTotal += weight;
    }
    void Clear()
    {
        m_iCount = 0;
        m_iTotal = 0;
    }
    T GetTotal()
    {
        return m_iTotal;
    }
    int f4c93f0();                      // the index of the item that was picked

private:
    /* 0x00 */ T* m_aSums;             // the weights of the items up to and including this one
    /* 0x04 */ T m_iTotal;
    /* 0x08 */ int m_iCount;
    /* 0x0C */ int m_iMaximum;
};

#endif

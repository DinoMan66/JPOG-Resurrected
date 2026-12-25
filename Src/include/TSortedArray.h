// Toshi::TSortedArray<T, Comparator> - a TArray whose elements are kept in the order Comparator gives
// (TGuiInterface.dll: the GUI classes' ms_oPropertySetOrdered, TGUIWidgetInfo's state variables).
#ifndef TSORTEDARRAY_H
#define TSORTEDARRAY_H
#include "TArray.h"

namespace Toshi {

template <class T, class Comparator>
class TSortedArray : public TArray<T>
{
public:
    TSortedArray() {}
    explicit TSortedArray(int grow) : TArray<T>(grow) {}
    TSortedArray(int grow, int capacity) : TArray<T>(grow, capacity) {}

    // Binary search for the insert position of value; on a hit it is just past the run of equal elements and found is set
    typename TArray<T>::Iterator FindSorted(const T& value, bool& found)
    {
        int low = 0;
        int high = m_count - 1;
        found = false;
        while (low <= high)
        {
            int middle = (low + high) / 2;
            int order = Comparator::Compare(value, m_data[middle]);
            if (order < 0)
                high = middle - 1;
            else if (order > 0)
                low = middle + 1;
            else
            {
                for (middle++; middle <= high; middle++)
                {
                    if (Comparator::Compare(value, m_data[middle]) != 0)
                        break;
                }
                found = true;
                return typename TArray<T>::Iterator(this, middle);
            }
        }
        return typename TArray<T>::Iterator(this, low);
    }

    // First element equal to value (binary search, then back over the equal neighbours), or the invalid iterator.
    // name: guess (AInputMap::FindInputMapping)
    typename TArray<T>::Iterator Find(const T& value)
    {
        int low = 0;
        int high = m_count - 1;
        while (low <= high)
        {
            int middle = (low + high) / 2;
            int order = Comparator::Compare(value, m_data[middle]);
            if (order < 0)
                high = middle - 1;
            else if (order > 0)
                low = middle + 1;
            else
            {
                for (middle--; middle >= low; middle--)
                {
                    if (Comparator::Compare(value, m_data[middle]) != 0)
                        break;
                }
                return typename TArray<T>::Iterator(this, middle + 1);
            }
        }
        return typename TArray<T>::Iterator(this, -1);
    }

    void Add(const T& value)
    {
        bool found = false;
        typename TArray<T>::Iterator position = FindSorted(value, found);
        InsertAt(position.m_index, 1);
        (*this)[position] = value;
    }
};

} // namespace Toshi
#endif

// AResearchManager: loading a list of items. Apart from the functions it calls out of line.
#include "TNewDelete.h"
#include "AResearchManager.h"
#include "AResearchItem.h"
#include "ASaveData.h"

// The counterpart of SerialiseResearchList. How far the items are came with version 2.0, whether they are paid for with 2.1.
bool AResearchManager::DeserialiseResearchList(ASaveData& data, const char* name, Toshi::TNodeList<AResearchItem>& list)
{
    unsigned int version = data.GetClassVersion(m_sClass);
    bool hasProgress = false;
    bool hasPaidFor = false;
    if (data.GetFileType() != 0)
    {
        hasProgress = true;
        hasPaidFor = true;
    }
    else
    {
        if (f609950(version, 0x20000))
        {
            hasProgress = true;
        }
        if (f609950(version, 0x20001))
        {
            hasPaidFor = true;
        }
    }
    int size;
    data.GetValue("ArraySize", size);
    if (size > 0)
    {
        float* progress = 0;
        int* uids = 0;
        bool* paidFor = 0;
        Toshi::TPCString* names = 0;
        if (data.GetFileType() == 0)
        {
            names = new Toshi::TPCString[size];
            data.GetValue(name, names, size);
        }
        else
        {
            uids = new int[size];
            data.GetValue(name, uids, size);
        }
        if (hasProgress)
        {
            progress = new float[size];
            data.GetValue(name, progress, size);
        }
        if (hasPaidFor)
        {
            paidFor = new bool[size];
            data.GetValue(name, paidFor, size);
        }
        for (int i = 0; i < size; i++)
        {
            AResearchItem* item;
            if (data.GetFileType() == 0)
            {
                item = FindItemByName(names[i]);
            }
            else
            {
                item = FindItemByUID(uids[i]);
            }
            if (item)
            {
                if (hasProgress)
                {
                    item->SetProgress(progress[i]);
                }
                if (hasPaidFor)
                {
                    item->m_bPaidFor = paidFor[i];
                }
                else
                {
                    item->m_bPaidFor = progress[i] > 0.0f;
                }
                item->GetList()->Remove(item);
                list.InsertTail(item);
            }
        }
        if (data.GetFileType() == 0)
        {
            delete[] names;
        }
        else
        {
            delete[] uids;
        }
        if (hasProgress)
        {
            delete[] progress;
        }
        if (hasPaidFor)
        {
            delete[] paidFor;
        }
    }
    return true;
}

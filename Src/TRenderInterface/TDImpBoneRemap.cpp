// TDImp::BoneRemap: gives the bones their final order after an import. Bones that only stand for something else are thrown
// away, manual bones that nothing hangs from go to the end, and the sub meshes get the new bone numbers.
// Apart from the members it calls out of line (TU-split rule, MATCHING_NOTES).
#include "TNewDelete.h"
#include "TDImp.h"
#include <stdlib.h>
#include <string.h>

namespace Toshi {

static const unsigned int NO_BONE = 0xFFFFFFFF;

int __cdecl CompareBoneIndices(const void* a, const void* b);               // name: caller (0x181a0, qsort)

void TDImp::BoneRemap()                                                     // 0x14c00
{
    // The bones that stay are numbered one after the other; a bad bone counts as its parent
    unsigned int* goodRemap = new unsigned int[m_pSkeleton->m_oBones.Count()];
    unsigned int numBones = 0;
    unsigned int numGoodBones = 0;
    TNodeList<TBone>& bones = m_pSkeleton->m_oBones;
    for (TNodeList<TBone>::Iterator it = bones.Begin(); it != bones.End();)
    {
        TBone* bone = it.Get();
        bone->SetIndex(numBones);
        ++it;
        if (!bone->IsBadBone())
        {
            goodRemap[numBones++] = numGoodBones++;
        }
        else
        {
            unsigned int parentIndex = NO_BONE;
            for (TNodeList<TBone>::Iterator parent = bones.Begin(); parent != it;)
            {
                TBone* other = parent.Get();
                ++parent;
                if (_stricmp(other->m_szName, bone->m_szParentName) == 0)
                {
                    parentIndex = goodRemap[other->GetIndex()];
                    break;
                }
            }
            goodRemap[numBones++] = parentIndex;
        }
    }
    for (unsigned int lod = 0; lod < m_uiLODCount; lod++)
    {
        for (TNodeList<TSkinMesh>::Iterator meshIt = m_aSkinMeshes[lod].Begin(); meshIt != m_aSkinMeshes[lod].End();)
        {
            TSkinMesh* mesh = meshIt.Get();
            ++meshIt;
            for (TNodeList<TSubMesh>::Iterator subMesh = mesh->m_oSubMeshes.Begin(); subMesh != mesh->m_oSubMeshes.End(); ++subMesh)
            {
                for (unsigned int i = 0; i < subMesh->m_uiNumBones; i++)
                {
                    if (subMesh->m_puiBones[i] != NO_BONE)
                        subMesh->m_puiBones[i] = goodRemap[subMesh->m_puiBones[i]];
                }
            }
        }
    }

    TNodeList<TBone>& allBones = m_pSkeleton->m_oBones;
    for (TNodeList<TBone>::Iterator badIt = allBones.Begin(); badIt != allBones.End();)
    {
        TBone* badBone = badIt.Get();
        ++badIt;
        if (badBone->IsBadBone())
        {
            allBones.Remove(badBone);
            delete badBone;
        }
    }
    delete[] goodRemap;
    BuildImpParentChildHierarchy();

    // Manual bones without children go behind the others and count as their parent
    unsigned int* remap = new unsigned int[numBones];
    numBones = 0;
    {
        TNodeList<TBone> manualBones;
        TNodeList<TBone>& goodBones = m_pSkeleton->m_oBones;
        for (TNodeList<TBone>::Iterator goodIt = goodBones.Begin(); goodIt != goodBones.End();)
        {
            TBone* goodBone = goodIt.Get();
            goodBone->SetIndex(numBones);
            ++goodIt;
            TVector4 translation;
            TQuaternion rotation;
            if (goodBone->ComputeManualAndHook(this, translation, rotation))
            {
                if (goodBone->IsBadBoneName() || goodBone->HasChildren())
                {
                    goodBone->SetManual(false);
                    goodBone->SetIndex2(numBones);
                    remap[numBones] = numBones;
                }
                else
                {
                    if (!goodBone->IsPathHook())
                        CollapseSequences(goodBone, translation, rotation);
                    int hookIndex = -1;
                    for (TNodeList<TBone>::Iterator hook = goodBones.Begin(); hook != goodIt;)
                    {
                        TBone* hookBone = hook.Get();
                        ++hook;
                        if (_stricmp(hookBone->m_szName, goodBone->m_szParentName) == 0)
                        {
                            hookIndex = hookBone->GetIndex2();
                            goodBone->SetIndex2(hookIndex);
                            remap[numBones] = hookIndex;
                            break;
                        }
                    }
                    if (hookIndex < 0)
                    {
                        goodBone->SetIndex2(numBones);
                        remap[numBones] = numBones;
                    }
                    goodBones.Remove(goodBone);
                    manualBones.InsertTail(goodBone);
                }
            }
            else
            {
                goodBone->SetIndex2(numBones);
                remap[numBones] = numBones;
            }
            numBones++;
        }
        m_uiManualCount = manualBones.Count();
        goodBones.Append(manualBones);
    }

    unsigned int* order = new unsigned int[numBones];
    m_puiManualRemapTable = new unsigned int[numBones];
    m_puiManualRemapTableInverse = new unsigned int[numBones];
    unsigned int count = 0;
    for (TNodeList<TBone>::Iterator orderIt = m_pSkeleton->m_oBones.Begin(); orderIt != m_pSkeleton->m_oBones.End(); ++orderIt)
        order[orderIt->GetIndex()] = count++;
    {
        // The key sequences follow the order in which the bones were read
        TNodeList<TBone> readOrder;
        for (unsigned int readIndex = 0; readIndex < count; readIndex++)
        {
            TNodeList<TBone>& unsorted = m_pSkeleton->m_oBones;
            for (TNodeList<TBone>::Iterator readIt = unsorted.Begin(); readIt != unsorted.End();)
            {
                TBone* readBone = readIt.Get();
                ++readIt;
                if (readBone->GetIndex() == readIndex)
                {
                    unsorted.Remove(readBone);
                    readOrder.InsertTail(readBone);
                }
            }
        }
        m_pSkeleton->m_oBones.Append(readOrder);
        ReorderAllKeySeqs();

        unsigned int j;
        for (j = 0; j < count; j++)
            m_puiManualRemapTable[order[j]] = j;
        qsort(m_puiManualRemapTable, count - m_uiManualCount, sizeof(unsigned int), CompareBoneIndices);
        for (j = 0; j < count; j++)
            m_puiManualRemapTableInverse[m_puiManualRemapTable[j]] = j;
        for (j = 0; j < count; j++)
            remap[j] = m_puiManualRemapTableInverse[remap[j]];

        // The bones themselves go into the order of the table
        TNodeList<TBone> tableOrder;
        unsigned int newIndex = 0;
        TNodeList<TBone>& readBones = m_pSkeleton->m_oBones;
        for (TNodeList<TBone>::Iterator indexIt = readBones.Begin(); indexIt != readBones.End();)
        {
            TBone* indexBone = indexIt.Get();
            ++indexIt;
            indexBone->SetIndex(newIndex++);
        }
        for (unsigned int tableIndex = 0; tableIndex < count; tableIndex++)
        {
            TNodeList<TBone>& remaining = m_pSkeleton->m_oBones;
            for (TNodeList<TBone>::Iterator tableIt = remaining.Begin(); tableIt != remaining.End();)
            {
                TBone* tableBone = tableIt.Get();
                ++tableIt;
                if (tableBone->GetIndex() == m_puiManualRemapTable[tableIndex])
                {
                    remaining.Remove(tableBone);
                    tableOrder.InsertTail(tableBone);
                }
            }
        }
        m_pSkeleton->m_oBones.Append(tableOrder);
    }
    for (unsigned int finalLod = 0; finalLod < m_uiLODCount; finalLod++)
    {
        for (TNodeList<TSkinMesh>::Iterator finalMeshIt = m_aSkinMeshes[finalLod].Begin(); finalMeshIt != m_aSkinMeshes[finalLod].End();)
        {
            TSkinMesh* mesh = finalMeshIt.Get();
            ++finalMeshIt;
            for (TNodeList<TSubMesh>::Iterator subMesh = mesh->m_oSubMeshes.Begin(); subMesh != mesh->m_oSubMeshes.End(); ++subMesh)
            {
                for (unsigned int i = 0; i < subMesh->m_uiNumBones; i++)
                {
                    if (subMesh->m_puiBones[i] != NO_BONE)
                        subMesh->m_puiBones[i] = remap[subMesh->m_puiBones[i]];
                }
            }
        }
    }
    delete[] remap;
    delete[] order;
}

} // namespace Toshi

// Z:\Toshi\Source\TKernel\TMemory.cpp - memory manager.
// A block of memory is a row of nodes, each with its size in front.  Free nodes (holes) are also in one of nine lists.
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TKernelMemory.h"
#include "TKernelThreads.h"
#include <new.h>
#include <stdlib.h>
#include <windows.h>

TOSHI_API void* tmalloc(int size, char* file, int line);

namespace Toshi {

// Index of the size-class free list: log2 of the rounded size via the float exponent, two classes per
// doubling folded into one, clamped to 8 (0 means 'no free list').
unsigned int __stdcall TMemory::MapSizeToFreeList(unsigned int size)
{
    float rounded = (float)(int)(((size + 3) & ~3) - 1);
    int exponent = *(int*)&rounded >> 23;
    unsigned int index = exponent - 0x7f;
    if (index & 1) {
        index = exponent - 0x7e;
    }
    index >>= 1;
    if (index >= 1) {
        index--;
        if (index >= 9) {
            index = 8;
        }
    }
    return index;
}

bool TMemory::m_bIsDebug;
bool TMemory::m_bInitialised;
static TMutex* s_pMutex;          // 0x10043040
static TMemory* s_pMemManager;
static TMemory::HALMemInfo s_oHALMemInfo;  // 0x100438A0

// name: guess; the node behind this one in memory
// inline: the original reads it in place in every caller
static inline TMemory::MemNode* GetNextNode(TMemory::MemNode* node, unsigned int size)
{
    return reinterpret_cast<TMemory::MemNode*>(reinterpret_cast<char*>(node + 1) + size);
}

void* TMemory::Alloc(unsigned int size, unsigned int alignment, MemBlock* block, char* file, int line)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    if (size < 8) {
        size = 8;
    }
    if (alignment < 4) {
        DebugPrintHALMemInfo("Out of Toshi memory");
        return 0;
    }
    if (block == 0) {
        block = GetGlobalBlock();
    }
    size = (size + 3) & ~3;
    // a rest smaller than this is not worth a hole of its own
    unsigned int splitSize = size + sizeof(MemHole);
    for (unsigned int list = MapSizeToFreeList(size); list < 9; list++) {
        for (MemHole* hole = block->m_apHoles[list]; hole != 0; hole = hole->m_pNextHole) {
            unsigned int data = ((unsigned int)hole + sizeof(MemNode) + alignment - 1) & ~(alignment - 1);
            unsigned int end = (unsigned int)hole + sizeof(MemNode) + GetNodeSize(hole);
            unsigned int space = end - data;
            if (end > data && space >= size) {
                MemNode* node = (MemNode*)data - 1;
                // the bytes lost to the alignment go to the node before
                if (hole->m_pPrevNode != 0) {
                    ExtendNodeSize(hole->m_pPrevNode, data - (unsigned int)hole->m_pPrevNode - 2 * sizeof(MemNode));
                } else if (node != hole) {
                    block->m_pFirstNode = node;
                }
                if (space <= splitSize) {
                    if (hole->m_pPrevHole != 0) {
                        hole->m_pPrevHole->m_pNextHole = hole->m_pNextHole;
                    } else {
                        block->m_apHoles[list] = hole->m_pNextHole;
                    }
                    if (hole->m_pNextHole != 0) {
                        hole->m_pNextHole->m_pPrevHole = hole->m_pPrevHole;
                    }
                    if (hole != node) {
                        unsigned int holeSize = GetNodeSize(hole);
                        node->m_pPrevNode = hole->m_pPrevNode;
                        GetNextNode(hole, holeSize)->m_pPrevNode = node;
                    }
                    SetProcess(block, node, space);
                    return (void*)data;
                }
                if (hole->m_pPrevHole != 0) {
                    hole->m_pPrevHole->m_pNextHole = hole->m_pNextHole;
                } else {
                    block->m_apHoles[list] = hole->m_pNextHole;
                }
                if (hole->m_pNextHole != 0) {
                    hole->m_pNextHole->m_pPrevHole = hole->m_pPrevHole;
                }
                if (hole != node) {
                    unsigned int holeSize = GetNodeSize(hole);
                    node->m_pPrevNode = hole->m_pPrevNode;
                    GetNextNode(hole, holeSize)->m_pPrevNode = node;
                }
                SetProcess(block, node, space);

                // the rest becomes a new hole
                MemHole* rest = (MemHole*)(data + size);
                SetHoleSize(rest, (unsigned int)node - (unsigned int)rest + GetNodeSize(node));
                SetProcess(block, node, (unsigned int)rest - (unsigned int)node - sizeof(MemNode));
                rest->m_pPrevNode = node;
                unsigned int restList = MapSizeToFreeList(GetNodeSize(rest));
                rest->m_pNextHole = block->m_apHoles[restList];
                if (rest->m_pNextHole != 0) {
                    rest->m_pNextHole->m_pPrevHole = rest;
                }
                rest->m_pPrevHole = 0;
                block->m_apHoles[restList] = rest;
                GetNextNode(rest, GetNodeSize(rest))->m_pPrevNode = rest;
                return (void*)data;
            }
        }
    }
    MemInfo info;
    GetMemInfo(info, block);
    DebugPrintHALMemInfo("Out of Toshi memory");
    return 0;
}

void* TMemory::Calloc(unsigned int size, unsigned int alignment, MemBlock* block, char* file, int line)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    void* memory = Alloc(size, alignment, block, 0, -1);
    if (memory != 0) {
        TSystem::MemSet(memory, 0, size);
    }
    return memory;
}

// The node becomes a hole, together with the holes before and behind it
bool TMemory::Free(void* address)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    if (((unsigned int)address & 3) != 0 || address == 0) {
        return false;
    }
    MemNode* node = (MemNode*)address - 1;
    MemBlock* block = GetProcessMemBlock(node);
    ConvertProcessToHole(node);
    unsigned int size = GetNodeSize(node);
    MemHole* next = (MemHole*)GetNextNode(node, size);
    MemHole* hole = (MemHole*)node;
    MemHole* previous = (MemHole*)node->m_pPrevNode;
    if (previous != 0 && !IsProcess(previous)) {
        unsigned int previousSize = GetNodeSize(previous);
        ExtendNodeSize(previous, previousSize + size + sizeof(MemNode));
        hole = previous;
        next->m_pPrevNode = previous;
        if (previous->m_pPrevHole != 0) {
            previous->m_pPrevHole->m_pNextHole = previous->m_pNextHole;
        } else {
            block->m_apHoles[MapSizeToFreeList(previousSize)] = previous->m_pNextHole;
        }
        if (previous->m_pNextHole != 0) {
            previous->m_pNextHole->m_pPrevHole = previous->m_pPrevHole;
        }
    }
    if (!IsProcess(next)) {
        if (next->m_pPrevHole != 0) {
            next->m_pPrevHole->m_pNextHole = next->m_pNextHole;
        } else {
            block->m_apHoles[MapSizeToFreeList(GetNodeSize(next))] = next->m_pNextHole;
        }
        if (next->m_pNextHole != 0) {
            next->m_pNextHole->m_pPrevHole = next->m_pPrevHole;
        }
        ExtendNodeSize(hole, GetNodeSize(hole) + GetNodeSize(next) + sizeof(MemNode));
        GetNextNode(next, GetNodeSize(next))->m_pPrevNode = hole;
    }
    unsigned int list = MapSizeToFreeList(GetNodeSize(hole));
    hole->m_pPrevHole = 0;
    hole->m_pNextHole = block->m_apHoles[list];
    if (hole->m_pNextHole != 0) {
        hole->m_pNextHole->m_pPrevHole = hole;
    }
    block->m_apHoles[list] = hole;
    return true;
}

void __stdcall TMemory::GetMemInfo(MemInfo& info, MemBlock* block)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    if (block == 0) {
        block = GetGlobalBlock();
    }
    info.m_uTotalSize = 0;
    info.m_uTotalFree = 0;
    info.m_uTotalUsed = 0;
    info.m_uHoles = 0;
    info.m_uProcesses = 0;
    info.m_uLargestHole = 0;
    info.m_uLargestProcess = 0;
    info.m_uSmallestHole = 0;
    info.m_uSmallestProcess = 0;
    info.m_uTotalSize = block->m_uSize;
    info.m_uSmallestProcess = 0xFFFFFFFF;
    info.m_uSmallestHole = 0xFFFFFFFF;
    info.m_uLargestProcess = 0;
    info.m_uLargestHole = 0;
    MemNode* node = block->m_pFirstNode;
    unsigned int size = GetNodeSize(node);
    while (size != 0) {
        if (IsProcess(node)) {
            info.m_uProcesses++;
            info.m_uTotalUsed += size;
            if (size > info.m_uLargestProcess) {
                info.m_uLargestProcess = size;
            }
            if (size < info.m_uSmallestProcess) {
                info.m_uSmallestProcess = size;
            }
        } else {
            info.m_uHoles++;
            info.m_uTotalFree += size;
            if (size > info.m_uLargestHole) {
                info.m_uLargestHole = size;
            }
            if (size < info.m_uSmallestHole) {
                info.m_uSmallestHole = size;
            }
        }
        node = GetNextNode(node, size);
        size = GetNodeSize(node);
    }
    if (info.m_uSmallestHole == 0xFFFFFFFF) {
        info.m_uSmallestHole = 0;
    }
}

// Checks the links of all nodes, and that the lists hold every hole
bool __stdcall TMemory::TestMemIntegrity(MemBlock* block)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    if (block == 0) {
        block = GetGlobalBlock();
    }
    // no block can have more nodes: a damaged list may never end
    unsigned int nodesLeft = block->m_uSize / sizeof(MemNode);
    unsigned int holes = 0;
    MemNode* node = block->m_pFirstNode;
    while (GetNodeSize(node) != 0) {
        if (IsProcess(node)) {
            if (GetProcessMemBlock(node) != block) {
                return false;
            }
            if (--nodesLeft == 0) {
                return false;
            }
        } else {
            holes++;
            if (--nodesLeft == 0) {
                return false;
            }
        }
        MemNode* previous = node;
        node = GetNextNode(node, GetNodeSize(node));
        if (node->m_pPrevNode != previous) {
            if (GetNodeSize(node) != 0) {
                return false;
            }
            return true;
        }
    }
    unsigned int listedHoles = 0;
    for (int list = 0; list < 9; list++) {
        unsigned int index = 0;
        for (MemHole* hole = block->m_apHoles[list]; hole != 0; hole = hole->m_pNextHole) {
            if (IsProcess(hole)) {
                return false;
            }
            if (index > 0) {
                if (hole->m_pPrevHole->m_pNextHole != hole) {
                    return false;
                }
            } else if (hole->m_pPrevHole != 0) {
                return false;
            }
            listedHoles++;
            index++;
            if (--nodesLeft == 0) {
                return false;
            }
        }
    }
    if (listedHoles != holes) {
        return false;
    }
    return true;
}

// Fills the memory with 200 allocations twice, and frees them from the last to the first and from the first to the last
bool __stdcall TMemory::DebugTestMemoryBlock(MemBlock* block)
{
    if (block == 0) {
        block = GetGlobalBlock();
    }
    void* allocations[200];
    MemInfo info;
    GetMemInfo(info, block);
    unsigned int size = info.m_uTotalFree / 150;
    int i;
    for (i = 0; i < 200; i++) {
        allocations[i] = tmalloc(size, 0, -1);
    }
    TestMemIntegrity(0);
    for (i = 199; i >= 0; i--) {
        void* allocation = allocations[i];
        GetMemManager().Free(allocation);
        allocations[i] = 0;
    }
    TestMemIntegrity(0);
    for (i = 0; i < 200; i++) {
        allocations[i] = tmalloc(size, 0, -1);
    }
    TestMemIntegrity(0);
    for (i = 0; i < 200; i++) {
        void* allocation = allocations[i];
        GetMemManager().Free(allocation);
        allocations[i] = 0;
    }
    TestMemIntegrity(0);
    return true;
}

bool __stdcall TMemory::Initialise()
{
    if (m_bInitialised == true) {
        return true;
    }
    TSystem::MemSet(&s_oHALMemInfo, 0, sizeof(s_oHALMemInfo));
    TMemory* manager = (TMemory*)malloc(sizeof(TMemory));
    new (manager) TMemory();
    s_pMemManager = manager;
    manager->m_pUnknown220 = 0;
    manager->m_pGlobalBlock = 0;
    manager->m_uGlobalFlags = 0;
    manager->m_uMarkedHALPhysical = 0;
    s_pMutex = (TMutex*)malloc(sizeof(TMutex));
    s_pMutex->Create();
    m_bInitialised = true;
    DumpSKUMemoryInfo();
    unsigned int size = GetFreePhysicalMemory();
    manager->m_pUnknown220 = malloc(size);
    manager->m_pGlobalBlock = manager->AllocMem(manager->m_pUnknown220, size, "ToshiGlobalBlock");
    DumpSKUMemoryInfo();
    return true;
}

void TMemory::Deinitialise()
{
    if (m_bInitialised == true) {
        m_bInitialised = false;
        FreeMem(s_pMemManager->m_pGlobalBlock);
        s_pMutex->Destroy();
        free(s_pMutex);
        s_pMutex = 0;
        free(s_pMemManager->m_pUnknown220);
        free(s_pMemManager);
    }
}

// Makes the memory a block of its own: the header, one hole and an empty node that ends the row
TMemory::MemBlock* TMemory::AllocMem(void* memory, unsigned int size, const char* name)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    // 1 byte to 128 MB
    if (size - 1 > 0x7FFFFFF) {
        return 0;
    }
    if (memory == 0 || size == 0 || m_oFreeSlots.IsEmpty()) {
        return 0;
    }
    unsigned int end = ((unsigned int)memory + size) & ~3;
    MemBlock* block = (MemBlock*)((unsigned int)memory & ~3);
    size = end - (unsigned int)block;
    if (block != 0) {
        block->m_pSlot = m_oFreeSlots.RemoveHead();
        m_oUsedSlots.InsertHead(block->m_pSlot);
        block->m_pSlot->m_pBlock = block;
    }
    if (size != 0) {
        MemHole* hole = (MemHole*)(block + 1);
        block->m_uSize = size;
        for (int i = 0; i < 9; i++) {
            block->m_apHoles[i] = 0;
        }
        block->m_pFirstNode = hole;
        hole->m_pNextHole = 0;
        hole->m_pPrevHole = 0;
        hole->m_pPrevNode = 0;
        SetHoleSize(hole, size - sizeof(MemBlock) - sizeof(MemNode) - sizeof(MemHole));
        block->m_apHoles[MapSizeToFreeList(GetNodeSize(hole))] = hole;
        MemHole* last = (MemHole*)((unsigned int)block + size) - 1;
        last->m_pNextHole = 0;
        last->m_pPrevHole = 0;
        last->m_pPrevNode = 0;
        SetProcess(block, last, 0);
        block->m_pUnk08 = block;
        block->m_uUnk0C = size;
        TSystem::StringCopy(block->m_szId, "#MB_uID", -1);
        TSystem::StringCopy(block->m_szName, name, -1);
    } else {
        block = 0;
    }
    return block;
}

bool TMemory::FreeMem(MemBlock* block)
{
    Initialise();
    TMutexLock lock(s_pMutex);
    block->m_pSlot->GetList()->Remove(block->m_pSlot);
    m_oFreeSlots.InsertHead(block->m_pSlot);
    AllocMem(block, block->m_uSize, "_unused");
    TSystem::StringCopy(block->m_szId, "xxxxxxx", -1);
    block->m_pSlot->GetList()->Remove(block->m_pSlot);
    m_oFreeSlots.InsertHead(block->m_pSlot);
    return true;
}

// Visits every allocation of the block; a block within the block is visited node by node
void __stdcall TMemory::MemRecurseR(void (__stdcall* nodeFunc)(MemNode*),
                                    void (__stdcall* blockFunc)(MemBlock*, MemInfo*, unsigned int),
                                    MemBlock* block,
                                    unsigned int depth)
{
    MemInfo info;
    GetMemInfo(info, block);
    blockFunc(block, &info, depth);
    MemNode* node = block->m_pFirstNode;
    while (GetNodeSize(node) != 0) {
        if (IsProcess(node)) {
            MemBlock* innerBlock = IsMemNodeMB(node);
            if (innerBlock != 0) {
                MemRecurseR(nodeFunc, blockFunc, innerBlock, depth + 1);
            } else {
                nodeFunc(node);
            }
            if (GetProcessMemBlock(node) != block) {
                break;
            }
        }
        MemNode* previous = node;
        node = GetNextNode(node, GetNodeSize(node));
        if (node->m_pPrevNode != previous) {
            break;
        }
    }
}

bool __stdcall TMemory::IsDebug()
{
    return m_bIsDebug;
}

bool __stdcall TMemory::IsInitialised()
{
    return m_bInitialised;
}

TMemory::TMemory()
{
    for (unsigned int i = 0; i < 32; i++) {
        m_aSlots[i].m_pBlock = 0;
        m_oFreeSlots.InsertTail(&m_aSlots[i]);
    }
}

TMemory::~TMemory()
{
}

unsigned int TMemory::GetSlotIndex(MemBlockSlot& slot)
{
    return &slot - m_aSlots;
}

void __stdcall TMemory::SetHoleSize(MemNode* node, unsigned int size)
{
    node->m_uFlags = size;
}

bool __stdcall TMemory::IsProcess(MemNode* node)
{
    if ((node->m_uFlags & 1) != 0) {
        return true;
    }
    return false;
}

void __stdcall TMemory::ExtendNodeSize(MemNode* node, unsigned int size)
{
    node->m_uFlags = (node->m_uFlags & 0xF8000003) | size;
}

unsigned int __stdcall TMemory::GetNodeSize(MemNode* node)
{
    return node->m_uFlags & 0x7FFFFFC;
}

void __stdcall TMemory::ConvertProcessToHole(MemNode* node)
{
    node->m_uFlags = node->m_uFlags & 0x7FFFFFC;
}

unsigned int TMemory::GetGlobalFlags()
{
    return m_uGlobalFlags;
}

TMemory::MemNode* __stdcall TMemory::GetMemNodeFromAddress(void* address)
{
    if (((unsigned int)address & 3) != 0 || address == 0) {
        return 0;
    }
    return (MemNode*)address - 1;
}

TMemory::MemBlock* __stdcall TMemory::IsMemNodeMB(MemNode* node)
{
    MemBlock* block = (MemBlock*)(node + 1);
    if (TSystem::StringCompare(block->m_szId, "#MB_uID", -1) == 0) {
        return block;
    }
    return 0;
}

TMemory::MemNode* __stdcall TMemory::IsAllocMB(void* address)
{
    MemBlock* block = (MemBlock*)address;
    if (TSystem::StringCompare(block->m_szId, "#MB_uID", -1) == 0) {
        return (MemNode*)address - 1;
    }
    return 0;
}

void* __stdcall TMemory::SysAlloc(unsigned int size)
{
    return GlobalAlloc(GPTR, size);
}

void __stdcall TMemory::SysFree(void* address)
{
    GlobalFree(address);
}

TMemory& __stdcall TMemory::GetMemManager()
{
    Initialise();
    return *s_pMemManager;
}

TMemory::MemBlock* __stdcall TMemory::GetGlobalBlock()
{
    Initialise();
    return s_pMemManager->m_pGlobalBlock;
}

unsigned int __stdcall TMemory::GetMarkedHALPhysical()
{
    Initialise();
    return s_pMemManager->m_uMarkedHALPhysical;
}

void __stdcall TMemory::MarkHALPhysical()
{
    Initialise();
}

void* TMemory::Realloc(void* address, unsigned int size, MemBlock* block)
{
    return 0;
}

void* TMemory::Recalloc(void* address, unsigned int size, MemBlock* block)
{
    return 0;
}

// Walks every memory block with the process mutex held.
void __stdcall TMemory::MemRecurse(void (__stdcall* nodeFunc)(MemNode*),
                                   void (__stdcall* blockFunc)(MemBlock*, MemInfo*, unsigned int),
                                   MemBlock* block)
{
    TMutexLock lock(s_pMutex);
    MemRecurseR(nodeFunc, blockFunc, block, 0);
}

} // namespace Toshi

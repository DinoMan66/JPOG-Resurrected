// NNOutputs: how strongly a unit of each kind acts on each drive (AUnitNNManager::LoadUnitOutput).
#ifndef NNOUTPUTS_H
#define NNOUTPUTS_H

struct NNOutputs                        // 0xC8
{
    /* 0x00 */ float m_afOutputs[10][5];                // name: guess
};

#endif

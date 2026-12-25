// ANeuralNetFile: destructor, which calls Clear of ANeuralNetFileClear.cpp out of line.
#include "ANeuralNetFile.h"
#include "TNewDelete.h"

ANeuralNetFile::~ANeuralNetFile()
{
    Clear();
}

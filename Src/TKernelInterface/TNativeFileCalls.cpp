// TNativeFile: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include <stdio.h>
#include "TNewDelete.h"
#include <string.h>
#include "TKernelMisc.h"
#include "TKernelFiles.h"
#include "TKernelFileManager.h"
#include "TMemory.h"
#include <windows.h>

namespace Toshi {

int TNativeFile::Write(const void* buffer, int size)
{
    if (m_iPosition != m_iFilePointer) {
        DWORD pointer = SetFilePointer(m_hFile, m_iPosition, 0, FILE_BEGIN);
        m_iFilePointer = pointer;
        if (pointer == -1) {
            if (GetLastError() != 0) {
                return 0;
            }
            pointer = m_iFilePointer;
        }
        m_iPosition = pointer;
    }
    if (m_bBuffered) {
        if (m_iWriteLength + size >= 0x800) {
            FlushWriteBuffer();
        }
        if (size >= 0x800) {
            DWORD directBytesWritten;
            if (!WriteFile(m_hFile, buffer, size, &directBytesWritten, 0)) {
                return 0;
            }
            m_iFilePointer += directBytesWritten;
            m_iPosition = m_iFilePointer;
            return directBytesWritten;
        }
        memcpy(m_pWriteBuffer + m_iWriteLength, buffer, size);
        m_iWriteLength += size;
        return size;
    }
    else {
        DWORD bytesWritten;
        if (!WriteFile(m_hFile, buffer, size, &bytesWritten, 0)) {
            return 0;
        }
        m_iFilePointer += bytesWritten;
        m_iPosition = m_iFilePointer;
        return bytesWritten;
    }
}

} // namespace Toshi

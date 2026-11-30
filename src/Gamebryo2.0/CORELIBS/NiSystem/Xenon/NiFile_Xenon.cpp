// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nisystem/xenon/nifile_xenon.cpp).
// The Xbox NiFile reads through a FILE* or a HANDLE, optionally double-buffered with overlapped reads
// (ms_uiFileMethodFlags picks the method when a file opens).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// GLOBAL PC1.2.1 ? XB1.2.1 0x82A4FF4C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 2.3.0.1
DWORD NiFile::ms_dwMoveMethods[3][2] =
{
    { FILE_BEGIN, FILE_BEGIN },
    { FILE_CURRENT, FILE_CURRENT },
    { FILE_END, FILE_END }
};
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A4FF64 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 2.3.0.1
UInt32 NiFile::ms_uiFileMethodFlags = FILE_USE_HANDLE;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A85B3C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
NiFile::READERRORFUNC NiFile::ms_pfnFileReadErrorFunc = NULL;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DA38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiFile::SetFileReadErrorFunc(READERRORFUNC apfnFunc)
{
    ms_pfnFileReadErrorFunc = apfnFunc;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DA48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiFile::InvokeReadErrorFunc(NiFile* apFile)
{
    if ((!apFile || !apFile->GetDevice()) && ms_pfnFileReadErrorFunc)
        ms_pfnFileReadErrorFunc();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DAC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiFile::GetIsDDX()
{
    return bIsDDX;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiFile::SetIsDDX(bool bDDX)
{
    bIsDDX = bDDX;
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DAD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiFile::DiskWrite(const void* pBuffer, UInt32 uiBytes)
{
    if (m_eFileMethod == FILE_USE_POINTER)
        return fwrite(pBuffer, 1, uiBytes, m_pFile);

    if (!m_bUseDoubleBuffer)
    {
        DWORD dwBytesWritten;
        if (WriteFile(m_hFile, pBuffer, uiBytes, &dwBytesWritten, NULL))
            return dwBytesWritten;
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DE90 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiFile::NiFile(const char* pcName, OpenMode eMode, UInt32 uiBufferSize) throw()
{
    m_eFileMethod = (FileMethod)(ms_uiFileMethodFlags & FILE_USE_MASK);
    m_bUseDoubleBuffer = (ms_uiFileMethodFlags & FILE_USE_DOUBLEBUFFER) != 0;
    // Double buffering only reads.
    if (eMode == WRITE_ONLY || eMode == APPEND_ONLY)
        m_bUseDoubleBuffer = false;
    m_pBuffer = NULL;
    m_eMode = eMode;
    SetEndianSwap(false);

    if (m_eFileMethod == FILE_USE_POINTER)
    {
        const char* pcMode = m_eMode == READ_ONLY ? "rb" :
            (m_eMode == WRITE_ONLY ? "wb" : "ab");
        m_pFile = fopen(pcName, pcMode);
        // Buffers are whole 2 KB sectors.
        m_uiBufferAllocSize = (uiBufferSize + 0x7FF) & ~0x7FF;
        m_uiBufferReadSize = 0;
        m_uiPos = 0;
        m_bGood = m_pFile != NULL;
        if (m_bGood && uiBufferSize > 0)
            m_pBuffer = new char[m_uiBufferAllocSize];
        else
            m_pBuffer = NULL;
    }
    else
    {
        DWORD dwAccess;
        DWORD dwCreation = OPEN_EXISTING;
        if (m_eMode == READ_ONLY)
            dwAccess = GENERIC_READ;
        else if (m_eMode == APPEND_ONLY)
            dwAccess = GENERIC_WRITE;
        else
        {
            dwAccess = GENERIC_WRITE;
            dwCreation = OPEN_ALWAYS;
        }

        DWORD dwFlags = FILE_FLAG_NO_BUFFERING | FILE_FLAG_SEQUENTIAL_SCAN;
        if (m_bUseDoubleBuffer)
            dwFlags |= FILE_FLAG_OVERLAPPED;
        if (dwAccess == GENERIC_WRITE)
            dwFlags &= ~FILE_FLAG_NO_BUFFERING;

        m_hFile = CreateFile(pcName, dwAccess, 0, NULL, dwCreation, dwFlags, NULL);
        m_bGood = m_hFile != INVALID_HANDLE_VALUE;
        if (m_eMode == APPEND_ONLY && m_bGood)
        {
            if (SetFilePointer(m_hFile, 0, NULL, ms_dwMoveMethods[SEEK_END][ms_uiFileMethodFlags])
                == INVALID_SET_FILE_POINTER && GetLastError() != NO_ERROR)
            {
                m_bGood = false;
            }
        }

        m_uiBufferAllocSize = (uiBufferSize + 0x7FF) & ~0x7FF;
        m_uiBufferReadSize = 0;
        m_uiPos = 0;
        m_uiDiskReads = 0;
        if (m_bUseDoubleBuffer)
        {
            m_uiStreamBuffer = 0;
            m_uiReadBuffer = 0;
            if (m_bGood)
            {
                m_apBuffers[0] = new UInt8[m_uiBufferAllocSize * NIFILE_BUFFER_COUNT];
                m_apBuffers[1] = m_apBuffers[0] + m_uiBufferAllocSize;
                m_kOLContext.m_uiBytesExpected = 0;
                m_kOLContext.m_uiFilePointer = 0;
                m_kOLContext.m_bIOPending = false;
                memset(&m_kOLContext.m_kOverlapped, 0, sizeof(OVERLAPPED));
                StartDiskRead();
            }
            else
            {
                m_apBuffers[0] = NULL;
                m_apBuffers[1] = NULL;
            }
        }
        else if (m_bGood && uiBufferSize > 0)
            m_pBuffer = new char[m_uiBufferAllocSize];
        else
            m_pBuffer = NULL;
    }

    bIsDDX = false;
    if (!m_bGood)
        InvokeReadErrorFunc(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263E150 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiFile::~NiFile()
{
    if (m_eFileMethod == FILE_USE_POINTER)
    {
        if (m_bGood)
        {
            Flush();
            fclose(m_pFile);
        }
        delete[] m_pBuffer;
    }
    else
    {
        if (m_bGood)
        {
            if (m_bUseDoubleBuffer && m_kOLContext.m_bIOPending)
            {
                // Finish the outstanding read before closing the handle.
                DWORD dwBytesRead;
                GetOverlappedResult(m_hFile, &m_kOLContext.m_kOverlapped, &dwBytesRead, TRUE);
                m_kOLContext.m_bIOPending = false;
                m_kOLContext.m_uiBytesExpected = 0;
                m_kOLContext.m_uiFilePointer += dwBytesRead;
            }
            Flush();
            CloseHandle(m_hFile);
        }
        if (m_bUseDoubleBuffer)
        {
            delete[] m_apBuffers[0];
            m_apBuffers[0] = NULL;
            m_apBuffers[1] = NULL;
        }
        else
        {
            delete[] m_pBuffer;
        }
    }
    bIsDDX = false;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263E248 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiFile::Seek(SInt32 iOffset, SInt32 iWhence)
{
    if (m_eFileMethod == FILE_USE_POINTER)
    {
        if (m_bGood)
        {
            if (iWhence == SEEK_CUR)
            {
                SInt32 iNewPos = m_uiPos + iOffset;
                if (iNewPos >= 0 && iNewPos < (SInt32)m_uiBufferReadSize)
                {
                    m_uiPos = iNewPos;
                    return;
                }
                iOffset += m_uiPos - m_uiBufferReadSize;
            }
            Flush();
            m_bGood = fseek(m_pFile, iOffset, iWhence) == 0;
        }
    }
    else
    {
        if (m_bGood)
        {
            if (iWhence == SEEK_CUR)
            {
                SInt32 iNewPos = m_uiPos + iOffset;
                if (iNewPos >= 0 && iNewPos < (SInt32)m_uiBufferReadSize)
                {
                    m_uiPos = iNewPos;
                    return;
                }
                iOffset += m_uiPos - m_uiBufferReadSize;
            }
            Flush();
            if (SetFilePointer(m_hFile, iOffset, NULL, ms_dwMoveMethods[iWhence][ms_uiFileMethodFlags])
                == INVALID_SET_FILE_POINTER && GetLastError() != NO_ERROR)
            {
                m_bGood = false;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263E378 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiFile::FileRead(void* pBuffer, UInt32 bytes)
{
    UInt8* buffer = (UInt8*)pBuffer;
    if (!m_bGood)
        return 0;

    if (m_eFileMethod == FILE_USE_POINTER)
    {
        UInt32 uiAvailBufferBytes = m_uiBufferReadSize - m_uiPos;
        UInt32 uiRead = 0;
        if (bytes > uiAvailBufferBytes)
        {
            if (!m_pBuffer)
                return DiskRead(buffer, bytes);
            if (uiAvailBufferBytes > 0)
            {
                memcpy(buffer, &m_pBuffer[m_uiPos], uiAvailBufferBytes);
                buffer = &buffer[uiAvailBufferBytes];
                bytes -= uiAvailBufferBytes;
                uiRead = uiAvailBufferBytes;
            }
            Flush();
            if (bytes > m_uiBufferAllocSize)
            {
                // Read the whole buffers straight into the destination.
                UInt32 uiDirect = (bytes / m_uiBufferAllocSize) * m_uiBufferAllocSize;
                uiRead += DiskRead(buffer, uiDirect);
                buffer = &buffer[uiDirect];
                bytes -= uiDirect;
                m_uiBufferReadSize = DiskRead(m_pBuffer, m_uiBufferAllocSize);
                if (m_uiBufferReadSize < bytes)
                    bytes = m_uiBufferReadSize;
                memcpy(buffer, &m_pBuffer[m_uiPos], bytes);
                m_uiPos += bytes;
                return bytes + uiRead;
            }
            else
            {
                m_uiBufferReadSize = DiskRead(m_pBuffer, m_uiBufferAllocSize);
                if (m_uiBufferReadSize < bytes)
                    bytes = m_uiBufferReadSize;
            }
        }
        memcpy(buffer, &m_pBuffer[m_uiPos], bytes);
        m_uiPos += bytes;
        return uiRead + bytes;
    }

    UInt32 uiAvailBufferBytes = m_uiBufferReadSize - m_uiPos;
    UInt32 uiRead = 0;
    if (m_bUseDoubleBuffer)
    {
        UInt32 uiRequested = bytes;
        if (bytes > uiAvailBufferBytes)
        {
            if (uiAvailBufferBytes > 0)
            {
                memcpy(buffer, &m_apBuffers[m_uiReadBuffer][m_uiPos], uiAvailBufferBytes);
                m_uiPos += uiAvailBufferBytes;
                m_uiReadBuffer ^= 1;
                buffer = &buffer[uiAvailBufferBytes];
                bytes -= uiAvailBufferBytes;
                uiRead = uiAvailBufferBytes;
            }
            while (bytes)
            {
                if (!CompleteDiskRead())
                    return uiRead;
                UInt8* pSrc = &m_apBuffers[m_uiReadBuffer][m_uiPos];
                if (bytes > m_uiBufferReadSize)
                {
                    bytes -= m_uiBufferReadSize;
                    uiRead += m_uiBufferReadSize;
                    memcpy(buffer, pSrc, m_uiBufferReadSize);
                    m_uiReadBuffer ^= 1;
                    buffer = &buffer[m_uiBufferReadSize];
                }
                else
                {
                    memcpy(buffer, pSrc, bytes);
                    uiRead += bytes;
                    m_uiPos += bytes;
                    bytes = 0;
                    if (m_uiPos == m_uiBufferReadSize)
                        m_uiReadBuffer ^= 1;
                }
            }
        }
        else
        {
            memcpy(buffer, &m_apBuffers[m_uiReadBuffer][m_uiPos], bytes);
            if (bytes >= uiAvailBufferBytes)
                m_uiReadBuffer ^= 1;
            m_uiPos += bytes;
            uiRead = bytes;
            bytes = 0;
        }

        if (uiRequested != uiRead)
        {
            char acMsg[256];
            sprintf(acMsg, "Read> Orig = %8d --- Read = %8d\n", uiRequested, uiRead);
            OutputDebugString(acMsg);
        }
        return uiRead + bytes;
    }

    if (bytes > uiAvailBufferBytes)
    {
        if (!m_pBuffer)
            return DiskRead(buffer, bytes);
        if (uiAvailBufferBytes > 0)
        {
            memcpy(buffer, &m_pBuffer[m_uiPos], uiAvailBufferBytes);
            buffer = &buffer[uiAvailBufferBytes];
            bytes -= uiAvailBufferBytes;
            uiRead = uiAvailBufferBytes;
        }
        Flush();
        while (bytes)
        {
            m_uiBufferReadSize = DiskRead(m_pBuffer, m_uiBufferAllocSize);
            if (!m_uiBufferReadSize)
                break;
            if (bytes <= m_uiBufferReadSize)
            {
                memcpy(buffer, m_pBuffer, bytes);
                uiRead += bytes;
                m_uiPos = bytes;
                break;
            }
            bytes -= m_uiBufferReadSize;
            uiRead += m_uiBufferReadSize;
            memcpy(buffer, m_pBuffer, m_uiBufferReadSize);
            buffer = &buffer[m_uiBufferReadSize];
        }
        return uiRead;
    }
    memcpy(buffer, &m_pBuffer[m_uiPos], bytes);
    m_uiPos += bytes;
    return bytes;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263E770 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiFile::FileWrite(const void* pBuffer, UInt32 bytes)
{
    const UInt8* buffer = (const UInt8*)pBuffer;
    if (!m_bGood)
        return 0;

    UInt32 uiAvailBufferBytes = m_uiBufferAllocSize - m_uiPos;
    UInt32 uiWrite = 0;
    if (bytes > uiAvailBufferBytes)
    {
        if (uiAvailBufferBytes > 0)
        {
            memcpy(&m_pBuffer[m_uiPos], buffer, uiAvailBufferBytes);
            buffer = &buffer[uiAvailBufferBytes];
            bytes -= uiAvailBufferBytes;
            uiWrite = uiAvailBufferBytes;
            m_uiPos = m_uiBufferAllocSize;
        }
        if (!Flush())
            return 0;
        if (bytes >= m_uiBufferAllocSize)
            return uiWrite + DiskWrite(buffer, bytes);
    }
    memcpy(&m_pBuffer[m_uiPos], buffer, bytes);
    m_uiPos += bytes;
    return uiWrite + bytes;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DB58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiFile::DiskRead(void* pBuffer, UInt32 uiBytes)
{
    if (m_eFileMethod == FILE_USE_POINTER)
        return fread(pBuffer, 1, uiBytes, m_pFile);

    if (!m_bUseDoubleBuffer)
    {
        DWORD dwBytesRead;
        if (ReadFile(m_hFile, pBuffer, uiBytes, &dwBytesRead, NULL))
            return dwBytesRead;
        InvokeReadErrorFunc(this);
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DC00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiFile::GetFileSize() const
{
    if (m_bGood)
    {
        if (m_eFileMethod == FILE_USE_POINTER)
        {
            int iCurrent = ftell(m_pFile);
            if (iCurrent >= 0)
            {
                fseek(m_pFile, 0, SEEK_END);
                int iSize = ftell(m_pFile);
                fseek(m_pFile, iCurrent, SEEK_SET);
                if (iSize >= 0)
                    return (unsigned int)iSize;
            }
        }
        else
        {
            DWORD dwSize = ::GetFileSize(m_hFile, NULL);
            if (dwSize != INVALID_FILE_SIZE)
                return dwSize;
        }
    }
    return 0;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DCB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiFile::StartDiskRead()
{
    m_kOLContext.m_kOverlapped.Offset = m_kOLContext.m_uiFilePointer;
    if (!ReadFile(m_hFile, m_apBuffers[m_uiStreamBuffer], m_uiBufferAllocSize, NULL,
        &m_kOLContext.m_kOverlapped))
    {
        DWORD dwError = GetLastError();
        if (dwError != ERROR_IO_PENDING)
        {
            if (dwError == ERROR_INVALID_HANDLE)
                OutputDebugString("ERROR_INVALID_HANDLE\n");
        }
        else
        {
            m_kOLContext.m_uiBytesExpected = m_uiBufferAllocSize;
            m_kOLContext.m_bIOPending = true;
        }
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DD50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiFile::CompleteDiskRead()
{
    if (m_kOLContext.m_bIOPending)
    {
        DWORD dwBytesRead;
        if (GetOverlappedResult(m_hFile, &m_kOLContext.m_kOverlapped, &dwBytesRead, TRUE))
        {
            m_kOLContext.m_bIOPending = false;
            m_uiPos = 0;
            m_uiBufferReadSize = dwBytesRead;
            m_uiDiskReads++;
            m_kOLContext.m_uiFilePointer += dwBytesRead;
            m_uiStreamBuffer ^= 1;
        }
        else
        {
            GetLastError();
            return false;
        }
    }
    else
    {
        m_uiPos = 0;
    }
    StartDiskRead();
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263DE10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiFile::Flush() throw()
{
    if (m_eMode == READ_ONLY)
        m_uiBufferReadSize = 0;
    else if (m_uiPos > 0)
    {
        if (DiskWrite(m_pBuffer, m_uiPos) != m_uiPos)
        {
            m_bGood = false;
            return false;
        }
    }
    m_uiPos = 0;
    return true;
}

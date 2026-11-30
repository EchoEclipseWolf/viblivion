// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HavokError.h).
#ifndef TESSHARED_HAVOKERROR_H
#define TESSHARED_HAVOKERROR_H

#include <hkbase/error/hkError.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/stream/hkStreamReader.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/string/hkString.h>
#include "Types.h"
#include <stdlib.h>
#include <string.h>

// Unnamed fixed-buffer string helpers used by the assertion handler. Name src: inferred
// Name src: inferred.
// FUNCTION PC1.2.1 0x00412DC0 XB1.2.1 ? PC1.2 0x00412DC0 PC1.1 0x00412570 PC1.0 0x00412770 XB1.0 ?.
char* HK_CALL AppendStringToBuffer(char* pcDestination, const char* pcSource);
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
int HK_CALL ShowAssertionDialog(const char* pcMessage, const char* pcSourcePath, int iFlags);

// Type location src: OR PDB.
// CLASS HavokError. Name src: EXE
class HavokError : public hkError
{
public:
    // One disabled (file, line) assertion record.
    // Type location src: inferred.
    // CLASS HavokError::hkFileLine. Name src: OR PDB
    struct hkFileLine
    {
        const char* m_file;  // 0x00. Name src: OR PDB
        int m_line;          // 0x04. Name src: OR PDB
    };

    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    // FUNCTION PC1.2.1 0x00534430 XB1.2.1 0x82288188 PC1.2 0x00534340 PC1.1 0x00528ED0 PC1.0 0x00529420 XB1.0 ?.
    HavokError();
    // FUNCTION PC1.2.1 0x00535010 XB1.2.1 0x82288E60 PC1.2 0x00534F20 PC1.1 0x00529A50 PC1.0 0x00529FA0 XB1.0 ?.
    virtual ~HavokError();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534F40 XB1.2.1 0x82288F28 PC1.2 0x00534E50 PC1.1 0x00529890 PC1.0 0x00529DE0 XB1.0 ?.
    virtual void message(hkError::Message m, int id, const char* description, const char* file, int line)
    {
        if (id == -1)
        {
            if (!isReportEnabled(file, line))
                return;
        }
        else if (!isEnabled(id))
        {
            return;
        }

        switch (m)
        {
        case 0:
            warningMessage("Report", id, description, file, line);
            break;
        case 1:
            warningMessage("Warning", id, description, file, line);
            break;
        case 2:
        case 3:
            assertMessage("Assert", id, description, file, line);
            break;
        default:
            errorMessage("Error", id, description, file, line);
            break;
        }
    }
    // Name & args src: OR PDB. File src: OR PDB (inline in HavokError.h).
    // FUNCTION PC1.2.1 0x005340C0 XB1.2.1 0x82288DC8 PC1.2 0x00533F80 PC1.1 0x00528B50 PC1.0 0x00529070 XB1.0 ?.
    virtual void setEnabled(int id, hkBool enabled)
    {
        if (enabled)
            m_disabledAssertIds.remove(id);
        else
            m_disabledAssertIds.insert(id, 1);
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534D00 XB1.2.1 0x82289118 PC1.2 0x00534C10 PC1.1 0x00529780 PC1.0 0x00529CD0 XB1.0 ?.
    virtual hkBool isEnabled(int id)
    {
        return m_disabledAssertIds.getWithDefault(id, 0) == 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00534D20 XB1.2.1 0x82289168 PC1.2 0x00534C30 PC1.1 0x005297A0 PC1.0 0x00529CF0 XB1.0 ?.
    virtual void enableAll()
    {
        m_disabledAssertIds.clear();
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void sectionBegin(int iId, const char* pcSectionName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void sectionEnd();
    // Disables the assertion at a (file, line).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005340F0 XB1.2.1 0x82288CF0 PC1.2 0x00533FB0 PC1.1 0x00528CD0 PC1.0 0x00529220 XB1.0 ?.
    virtual void disableReport(const char* apFile, int aiLine)
    {
        char pext[32];
        char pfile[128];

        _splitpath(apFile, 0, 0, pfile, pext);
        strcat(pfile, pext);
        hkFileLine ap;
        ap.m_file = hkString::strDup(pfile);
        ap.m_line = aiLine;
        m_disabledReports.pushBack(ap);
    }
    // Re-enables the assertion at a (file, line).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00534E50 XB1.2.1 0x82289170 PC1.2 0x00534D60 PC1.1 0x005297B0 PC1.0 0x00529D00 XB1.0 ?.
    virtual void enableReport(const char* apFile, int aiLine)
    {
        char pext[32];
        char pfile[128];

        _splitpath(apFile, 0, 0, pfile, pext);
        strcat(pfile, pext);
        for (int i = 0; i < m_disabledReports.getSize(); i++)
        {
            hkFileLine ap = m_disabledReports[i];
            if (hkString::strCasecmp(pfile, ap.m_file) == 0 && aiLine == ap.m_line)
            {
                hkDeallocate(const_cast<char*>(ap.m_file));
                m_disabledReports.removeAt(i);
                break;
            }
        }
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005346A0 XB1.2.1 0x82289288 PC1.2 0x005345B0 PC1.1 0x00529130 PC1.0 0x00529680 XB1.0 ?.
    virtual void assertMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534860 XB1.2.1 0x822894D8 PC1.2 0x00534770 PC1.1 0x005292E0 PC1.0 0x00529830 XB1.0 ?.
    virtual void errorMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534A40 XB1.2.1 ? PC1.2 0x00534950 PC1.1 0x005294C0 PC1.0 0x00529A10 XB1.0 ?.
    virtual void warningMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534C20 XB1.2.1 0x82289770 PC1.2 0x00534B30 PC1.1 0x005296A0 PC1.0 0x00529BF0 XB1.0 ?.
    virtual void showString(const char* apStr);
    // Strips the directories from a path.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534CD0 XB1.2.1 0x82289828 PC1.2 0x00534BE0 PC1.1 0x00529750 PC1.0 0x00529CA0 XB1.0 ?.
    virtual const char* hkGetFileBaseName(const char* apPath)
    {
        for (int i = 0; i < 2; i++)
        {
            apPath = hkString::strRchr(apPath, "/\\"[i]);
            if (apPath)
                apPath++;
        }
        return apPath;
    }

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00534D70 XB1.2.1 0x82289040 PC1.2 0x00534C80 PC1.1 0x00529950 PC1.0 0x00529EA0 XB1.0 ?.
    bool isReportEnabled(const char* pcFile, int iLine);
    // Frees the file names of the records.
    void KillArray(hkArray<hkFileLine>& arRecords);

public:
protected:
    hkArray<hkFileLine> m_disabledReports;     // 0x08. Name src: OR PDB
public:
protected:
    hkPointerMap<int, int> m_disabledAssertIds;    // 0x14. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRootDir(const char* apRoot);
protected:
    char pRootDir[260];        // 0x20. Name src: OR PDB
};

#endif

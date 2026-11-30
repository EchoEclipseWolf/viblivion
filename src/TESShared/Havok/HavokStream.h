// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HavokStream.h).
#ifndef TESSHARED_HAVOKSTREAM_H
#define TESSHARED_HAVOKSTREAM_H

#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkStreamReader.h>
#include <hkbase/stream/hkStreamWriter.h>
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/MessageHandler.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS HavokFileStreambufReader. Name src: EXE
class HavokFileStreambufReader : public hkStreamReader
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HavokFileStreambufReader();
    // FUNCTION PC1.2.1 0x00533E70 XB1.2.1 0x82288738 PC1.2 0x00533D30 PC1.1 0x005288B0 PC1.0 0x00528DD0 XB1.0 ?.
    virtual ~HavokFileStreambufReader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00534000 XB1.2.1 0x822889A0 PC1.2 0x00533EC0 PC1.1 0x00528A70 PC1.0 0x00528E80 XB1.0 ?.
    virtual hkBool isOk() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00534280 XB1.2.1 0x822887A8 PC1.2 0x00534190 PC1.1 0x00528C40 PC1.0 0x00529150 XB1.0 ?.
    virtual int read(void* pvBuffer, int iByteCount);
    // Slots 0B-0D are the reader's own (setMark/rewindToMark/seek keep the hkStreamReader defaults).
    // Seek and tell of the backing stream (slots 0B and 0C); new slots, not hkStreamReader overrides.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00533D00 XB1.2.1 0x822887E8 PC1.2 0x00533BC0 PC1.1 0x00528910 PC1.0 0x00528E30 XB1.0 ?.
    virtual UInt32 seek(UInt32 aiOffset, UInt32 aeWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533FE0 XB1.2.1 0x82288830 PC1.2 0x00533DA0 PC1.1 0x00528A50 PC1.0 0x00528F90 XB1.0 ?.
    virtual SInt32 tell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533CE0 XB1.2.1 0x82288858 PC1.2 0x00533BA0 PC1.1 0x00528940 PC1.0 0x00528E60 XB1.0 ?.
    virtual SInt32 sysGetFileSize();

protected:
    BSFile* pFile;  // 0x08 Name src: OR PDB
    bool bOwned;    // 0x0C Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS HavokFileStreambufWriter. Name src: EXE
class HavokFileStreambufWriter : public hkStreamWriter
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00533EE0 XB1.2.1 ? PC1.2 0x00533DC0 PC1.1 0x00528960 PC1.0 0x00528EA0 XB1.0 ?.
    HavokFileStreambufWriter(const char* apName);
    // FUNCTION PC1.2.1 0x00533F70 XB1.2.1 0x822888F0 PC1.2 0x00533E50 PC1.1 0x005289F0 PC1.0 0x00528F30 XB1.0 ?.
    virtual ~HavokFileStreambufWriter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00534000 XB1.2.1 ? PC1.2 F0x00533EC0 PC1.1 F0x00528A70 PC1.0 F0x00528E80 XB1.0 ?.
    virtual hkBool isOk() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005342E0 XB1.2.1 0x82288960 PC1.2 0x005341F0 PC1.1 0x00528CA0 PC1.0 0x005291B0 XB1.0 ?.
    virtual int write(const void* pvBuffer, int iByteCount);
    // Seek and tell of the backing stream (slots 08 and 09); new slots, not hkStreamWriter overrides.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00533D00 XB1.2.1 ? PC1.2 F0x00533BC0 PC1.1 F0x00528910 PC1.0 F0x00528E30 XB1.0 ?.
    virtual UInt32 seek(UInt32 aiOffset, UInt32 aeWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00533FE0 XB1.2.1 ? PC1.2 F0x00533DA0 PC1.1 F0x00528A50 PC1.0 F0x00528F90 XB1.0 ?.
    virtual SInt32 tell();

protected:
    BSFile* pFile;  // 0x08 Name src: OR PDB
    bool bOwned;    // 0x0C Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS HavokStreambufWriter. Name src: EXE
class HavokStreambufWriter : public hkStreamWriter
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetType(TES_MESSAGE_TYPES a) { eType = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533E60 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isOk() const;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HavokStreambufWriter(TES_MESSAGE_TYPES aeType);
    // FUNCTION PC1.2.1 0x005341D0 XB1.2.1 ? PC1.2 0x005340E0 PC1.1 0x00528B90 PC1.0 0x005290A0 XB1.0 ?.
    virtual ~HavokStreambufWriter();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00533DA0 XB1.2.1 0x82288698 PC1.2 0x00533C60 PC1.1 0x005287F0 PC1.0 0x00528D10 XB1.0 ?.
    virtual int write(const void* pvBuffer, int iByteCount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533E20 XB1.2.1 0x822886B0 PC1.2 0x00533CE0 PC1.1 0x00528870 PC1.0 0x00528D90 XB1.0 ?.
    virtual void flush();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005341C0 XB1.2.1 ? PC1.2 0x005340D0 PC1.1 0x00528B80 PC1.0 F0x00758ED0 XB1.0 ?.
    virtual UInt32 seek(UInt32 aiOffset, UInt32 aeWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 tell() { return 0; }

protected:
    TES_MESSAGE_TYPES eType;  // 0x08. Name src: OR PDB
    bool bToFlush;   // 0x0C. Name src: OR PDB
};

#endif

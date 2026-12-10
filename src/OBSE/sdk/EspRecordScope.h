#pragma once
#include "NativeMods/EspRecords.h"
#include <memory>
class TESFile;

class EspRecordScope {
public:
    explicit EspRecordScope(TESFile* file);
    ~EspRecordScope();
    static const NativeMods::EspEdits* Current(const TESFile* file);
private:
    static thread_local EspRecordScope* current;
    EspRecordScope* previous;
    TESFile* file;
    std::unique_ptr<NativeMods::EspEdits> edits;
};

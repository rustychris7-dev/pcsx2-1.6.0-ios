/*  PCSX2 iOS stub: MemoryCardFile.h */
#pragma once
#include <wx/string.h>
#include <cstddef>
#include <cstdint>

class MemoryCardFile
{
public:
    MemoryCardFile() = default;
    virtual ~MemoryCardFile() = default;
    bool IsEnabled() const { return false; }
    bool IsPresent() const { return false; }
    const wxString& GetFilename() const { static wxString s; return s; }
};

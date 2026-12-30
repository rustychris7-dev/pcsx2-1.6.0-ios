/*  PCSX2 iOS headless shim: wx/zipstrm.h */
#pragma once
#include <wx/stream.h>
#include <wx/string.h>
#include <memory>

class wxZipEntry {
public:
    wxString GetName() const { return wxString(); }
    bool IsDir() const { return false; }
};

class wxZipInputStream : public wxInputStream {
    std::unique_ptr<wxZipEntry> m_entry;
public:
    explicit wxZipInputStream(wxInputStream*) {}
    explicit wxZipInputStream(wxInputStream&) {}
    // PCSX2 1.6 expects raw pointer ownership transfer.
    wxZipEntry* GetNextEntry() { return nullptr; }
    bool OpenEntry(wxZipEntry&) { return false; }
    void CloseEntry() {}
};

class wxZipOutputStream : public wxOutputStream {
public:
    explicit wxZipOutputStream(wxOutputStream*) {}
};

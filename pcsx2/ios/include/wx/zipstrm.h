/*  PCSX2 iOS headless shim: wx/zipstrm.h */
#pragma once
#include <wx/stream.h>
#include <wx/string.h>
#include <memory>

class wxZipEntry { public: wxString GetName() const { return wxString(); } bool IsDir() const { return false; } };
class wxZipInputStream : public wxInputStream {
public:
    explicit wxZipInputStream(wxInputStream*) {}
    explicit wxZipInputStream(wxInputStream&) {}
    std::unique_ptr<wxZipEntry> GetNextEntry() { return nullptr; }
    bool OpenEntry(wxZipEntry&) { return false; }
    void CloseEntry() {}
};
class wxZipOutputStream : public wxOutputStream {
public:
    explicit wxZipOutputStream(wxOutputStream*) {}
};
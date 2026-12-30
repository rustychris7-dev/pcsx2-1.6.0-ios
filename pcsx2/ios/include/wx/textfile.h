#pragma once
#include <wx/string.h>
#include <vector>

class wxTextFile {
public:
    bool Open(const wxString&) { return false; }
    bool Exists() const { return false; }
    bool Create() { return false; }
    bool Create(const wxString&) { return false; }
    void Clear() {}
    void AddLine(const wxString&) {}
    bool Write() { return false; }
    void Close() {}
    size_t GetLineCount() const { return 0; }
    wxString GetLine(size_t) const { return wxString(); }
};

#pragma once
#include <wx/string.h>
#include <vector>

class wxTextFile {
    std::vector<wxString> m_lines;
public:
    bool Open(const wxString&) { return false; }
    bool Exists() const { return false; }
    bool Create() { return false; }
    bool Create(const wxString&) { return false; }
    void Clear() { m_lines.clear(); }
    void AddLine(const wxString& l) { m_lines.push_back(l); }
    bool Write() { return false; }
    void Close() {}
    size_t GetLineCount() const { return m_lines.size(); }
    wxString& GetLine(size_t i) { static wxString e; return i<m_lines.size()?m_lines[i]:e; }
    const wxString& GetLine(size_t i) const { static wxString e; return i<m_lines.size()?m_lines[i]:e; }
    wxString& operator[](size_t i) { return GetLine(i); }
    const wxString& operator[](size_t i) const { return GetLine(i); }
};

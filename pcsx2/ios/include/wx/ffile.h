/*  PCSX2 iOS headless shim: wx/ffile.h */
#pragma once
#include <wx/file.h>
#include <cstdio>
#include <cstdarg>

class wxFFile {
    FILE* m_fp = nullptr;
public:
    wxFFile() = default;
    wxFFile(const wxString& filename, const wxString& mode = wxString("rb")) { Open(filename, mode); }`n    wxFFile(const char* filename, const char* mode = "rb") { Open(wxString(filename), wxString(mode)); }
    ~wxFFile() { Close(); }
    bool Open(const wxString& filename, const wxString& mode = wxString("rb")) {
        Close();
        m_fp = std::fopen(filename.ToUTF8().data(), mode.ToUTF8().data());
        return m_fp != nullptr;
    }
    void Close() { if (m_fp) { std::fclose(m_fp); m_fp = nullptr; } }
    bool IsOpened() const { return m_fp != nullptr; }
    bool Eof() const { return !m_fp || std::feof(m_fp); }
    size_t Read(void* buf, size_t count) { return m_fp ? std::fread(buf, 1, count, m_fp) : 0; }
    size_t Write(const void* buf, size_t count) { return m_fp ? std::fwrite(buf, 1, count, m_fp) : 0; }
    bool Write(const wxString& s) { auto b = s.ToUTF8(); return Write(b.data(), b.length()) == b.length(); }
    bool Flush() { return m_fp ? std::fflush(m_fp) == 0 : false; }
    bool Seek(long ofs, int whence = SEEK_SET) { return m_fp ? std::fseek(m_fp, ofs, whence) == 0 : false; }
    long Tell() const { return m_fp ? std::ftell(m_fp) : -1; }
    FILE* fp() const { return m_fp; }
};


/*  PCSX2 iOS headless shim: wx/wfstream.h */
#pragma once
#include <wx/stream.h>
#include <wx/file.h>
#include <wx/filename.h>
#include <wx/string.h>

#define wxSTREAM_WRITE_ERROR 0x0001

class wxFileOutputStream : public wxOutputStream {
    wxFile m_file;
    bool m_ok = false;
public:
    wxFileOutputStream(const wxString& name = wxString()) { m_ok = m_file.Open(name, wxFile::write); }
    ~wxFileOutputStream() override { Close(); }
    bool IsOk() const override { return m_ok && m_file.IsOpened(); }
    void Write(const void* buf, size_t n) override { if (IsOk()) { m_file.Write(buf, n); m_lastWrite = n; } }
    void Close() override { if (m_file.IsOpened()) m_file.Close(); }
    int GetLastError() const { return 0; }
};
class wxFileInputStream : public wxInputStream {
    wxFile m_file;
    bool m_ok = false;
public:
    wxFileInputStream(const wxString& name = wxString()) { m_ok = m_file.Open(name, wxFile::read); }
    bool IsOk() const override { return m_ok && m_file.IsOpened(); }
    bool Eof() const override { return !IsOk() || m_file.Eof(); }
    wxInputStream& Read(void* buf, size_t n) override { m_lastRead = IsOk() ? (size_t)m_file.Read(buf, n) : 0; return *this; }
    wxFileOffset GetLength() const { return const_cast<wxFile&>(m_file).Length(); }
};

class wxFFileOutputStream : public wxOutputStream {
public:
    wxFFileOutputStream(const wxString& = wxString()) {}
    int GetLastError() const { return 0; }
};
class wxFFileInputStream : public wxInputStream {
public:
    wxFFileInputStream(const wxString& = wxString()) {}
    wxFileOffset GetLength() const { return 0; }
};

class wxArchiveOutputStream : public wxOutputStream {
public:
    virtual ~wxArchiveOutputStream() = default;
    virtual bool PutNextEntry(const wxString&, time_t = 0) { return false; }
    virtual void CloseEntry() {}
};

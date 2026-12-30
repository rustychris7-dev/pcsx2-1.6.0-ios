/*  PCSX2 iOS headless shim: wx/stream.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>
#include <cstddef>
#include <cstdint>

enum wxStreamError { wxSTREAM_NO_ERROR=0, wxSTREAM_EOF=1, wxSTREAM_WRITE_ERROR_=2 };
class wxStreamBase {
public:
    virtual ~wxStreamBase() = default;
    virtual bool IsOk() const { return true; }
    virtual bool Ok() const { return IsOk(); }
    virtual bool Good() const { return IsOk(); }
};

class wxOutputStream : public wxStreamBase {
protected:
    size_t m_lastWrite = 0;
public:
    virtual ~wxOutputStream() = default;
    virtual size_t LastWrite() const { return m_lastWrite; }
    virtual void Write(const void*, size_t n) { m_lastWrite = n; }
    virtual wxOutputStream& SeekO(wxFileOffset, int = wxFromStart) { return *this; }
    virtual wxFileOffset TellO() const { return 0; }
    virtual void Close() {}
    virtual bool CloseOutput() { Close(); return true; }
    virtual void PutC(char) {}
};

class wxInputStream : public wxStreamBase {
protected:
    size_t m_lastRead = 0;
public:
    virtual ~wxInputStream() = default;
    virtual bool Eof() const { return false; }
    virtual size_t LastRead() const { return m_lastRead; }
    virtual wxInputStream& Read(void*, size_t) { m_lastRead = 0; return *this; }
    virtual wxInputStream& SeekI(wxFileOffset, int = wxFromStart) { return *this; }
    virtual wxFileOffset TellI() const { return 0; }
    virtual char GetC() { return 0; }
    virtual bool CanRead() const { return true; }
};

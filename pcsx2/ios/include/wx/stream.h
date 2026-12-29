/*  PCSX2 iOS headless shim: wx/stream.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>
#include <cstddef>

class wxOutputStream {
public:
    virtual ~wxOutputStream() = default;
    virtual bool Ok() const { return true; }
    virtual void Write(const void*, size_t) {}
    virtual void Close() {}
};

class wxInputStream {
public:
    virtual ~wxInputStream() = default;
    virtual bool Ok() const { return true; }
    virtual bool Eof() const { return true; }
    virtual wxInputStream& Read(void*, size_t) { return *this; }
};

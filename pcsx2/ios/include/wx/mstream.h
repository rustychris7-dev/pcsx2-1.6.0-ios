#pragma once
#include <wx/string.h>
#include <wx/stream.h>
class wxMemoryOutputStream : public wxOutputStream {
public:
    wxMemoryOutputStream(void* = nullptr, size_t = 0) {}
};
class wxMemoryInputStream : public wxInputStream {
public:
    wxMemoryInputStream(const void*, size_t) {}
    wxMemoryInputStream(const wxMemoryOutputStream&) {}
};

/*  PCSX2 iOS headless shim: wx/stream.h */

#pragma once

#include <cstddef>
#include <cstdio>

class wxStreamBase
{
public:
    virtual ~wxStreamBase() = default;
    virtual size_t GetSize() const { return 0; }
    bool IsOk() const { return true; }
};

class wxInputStream : public wxStreamBase
{
public:
    virtual ~wxInputStream() = default;
    virtual size_t Read(void* buffer, size_t size)
    {
        if (!buffer || size == 0)
            return 0;
        return std::fread(buffer, 1, size, stdin);
    }
    int GetC() { return std::fgetc(stdin); }
    bool Eof() const { return std::feof(stdin) != 0; }
};

class wxOutputStream : public wxStreamBase
{
public:
    virtual ~wxOutputStream() = default;
    virtual size_t Write(const void* buffer, size_t size)
    {
        if (!buffer || size == 0)
            return 0;
        return std::fwrite(buffer, 1, size, stdout);
    }
    bool PutC(int c) { return std::fputc(c, stdout) != EOF; }
};

class wxFileInputStream : public wxInputStream {};
class wxFileOutputStream : public wxOutputStream {};
class wxFFileInputStream : public wxInputStream {};
class wxFFileOutputStream : public wxOutputStream {};

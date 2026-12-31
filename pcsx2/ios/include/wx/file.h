/*  PCSX2 iOS headless shim: wx/file.h
 *  POSIX-backed wxFile / wxTempFile sufficient for headless PCSX2 core.
 */

#pragma once

#include <wx/defs.h>
#include <wx/filefn.h>
#include <wx/string.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

#ifndef wxFILE_OK_ONLY
#define wxFILE_OK_ONLY 0
#endif
#ifndef wxFILE_OK_RW
#define wxFILE_OK_RW 1
#endif
#ifndef wxFILE_EXISTS
#define wxFILE_EXISTS 2
#endif

// wxSeekMode / wxFrom* are defined in wx/defs.h for the shim build.

enum wxFileKind { wxFILE_KIND_UNKNOWN, wxFILE_KIND_DISK, wxFILE_KIND_TERMINAL };

class wxFile
{
public:
    enum OpenMode { read, write, read_write, append, write_append, write_excl };

    wxFile() : m_fd(-1) {}
    wxFile(const wxString& filename, OpenMode mode = read) : m_fd(-1) { Open(filename, mode); }
    wxFile(const char* filename, OpenMode mode = read) : m_fd(-1) { Open(wxString(filename), mode); }
    ~wxFile() { Close(); }

    wxFile(const wxFile&) = delete;
    wxFile& operator=(const wxFile&) = delete;

    bool Open(const wxString& filename, OpenMode mode = read)
    {
        Close();
        int flags = O_CLOEXEC;
        switch (mode) {
            case read:         flags |= O_RDONLY; break;
            case write:        flags |= O_WRONLY | O_CREAT | O_TRUNC; break;
            case read_write:   flags |= O_RDWR | O_CREAT; break;
            case append:
            case write_append: flags |= O_WRONLY | O_CREAT | O_APPEND; break;
            case write_excl:   flags |= O_WRONLY | O_CREAT | O_EXCL; break;
        }
        m_fd = ::open(filename.c_str(), flags, 0666);
        return m_fd >= 0;
    }

    bool IsOpened() const { return m_fd >= 0; }
    int fd() const { return m_fd; }

    void Close()
    {
        if (m_fd >= 0) {
            ::close(m_fd);
            m_fd = -1;
        }
    }

    off_t Length() const
    {
        struct stat st;
        return (m_fd >= 0 && ::fstat(m_fd, &st) == 0) ? st.st_size : 0;
    }

    ssize_t Read(void* buffer, size_t count)
    {
        return m_fd >= 0 ? ::read(m_fd, buffer, count) : -1;
    }

    size_t Write(const void* buffer, size_t count)
    {
        if (m_fd < 0)
            return 0;
        ssize_t written = ::write(m_fd, buffer, count);
        return written > 0 ? static_cast<size_t>(written) : 0;
    }

    bool Seek(off_t offset, int mode = wxFromStart)
    {
        return m_fd >= 0 && ::lseek(m_fd, offset, mode) != static_cast<off_t>(-1);
    }

    off_t Tell() const
    {
        return m_fd >= 0 ? ::lseek(m_fd, 0, SEEK_CUR) : static_cast<off_t>(-1);
    }

    bool Eof() const { return Tell() >= Length(); }
    bool Flush() const { return m_fd >= 0 && ::fsync(m_fd) == 0; }
    bool Error() const { return m_fd < 0; }
    int GetLastError() const { return errno; }
    bool IsOk() const { return IsOpened(); }
    size_t LastRead() const { return 0; }
    bool ReadAll(void* buffer, size_t count) { return Read(buffer, count) == (ssize_t)count; }
    wxFileOffset Length() { struct stat st; return (m_fd>=0 && ::fstat(m_fd,&st)==0)?st.st_size:0; }

    static bool Exists(const wxString& filename)
    {
        return !filename.IsEmpty() && ::access(filename.c_str(), F_OK) == 0;
    }
    static bool Exists(const char* filename)
    {
        return filename && ::access(filename, F_OK) == 0;
    }
    static bool Access(const wxString& filename, OpenMode mode)
    {
        int amode = F_OK;
        switch (mode) {
            case read: amode = R_OK; break;
            case write:
            case append:
            case write_append:
            case write_excl: amode = W_OK; break;
            case read_write: amode = R_OK | W_OK; break;
        }
        return ::access(filename.c_str(), amode) == 0;
    }
    static wxFileKind GetKind(const wxString& filename)
    {
        struct stat st;
        if (::stat(filename.c_str(), &st) != 0)
            return wxFILE_KIND_UNKNOWN;
        return S_ISCHR(st.st_mode) ? wxFILE_KIND_TERMINAL : wxFILE_KIND_DISK;
    }

private:
    int m_fd;
};

class wxTempFile
{
    wxString m_target;
    wxString m_temp;
    int m_fd;

public:
    explicit wxTempFile(const wxString& name) : m_target(name), m_fd(-1) { Open(name); }
    ~wxTempFile() { Discard(); }

    bool Open(const wxString& name)
    {
        Discard();
        m_target = name;
        m_temp = name + wxString(".tmp.XXXXXX");
        std::vector<char> pattern(m_temp.ToStdString().begin(), m_temp.ToStdString().end());
        pattern.push_back('\0');
        m_fd = ::mkstemp(pattern.data());
        if (m_fd < 0)
            return false;
        m_temp = wxString(pattern.data());
        return true;
    }

    bool IsOpened() const { return m_fd >= 0; }
    const wxString& GetName() const { return m_target; }

    size_t Write(const void* buffer, size_t count)
    {
        if (m_fd < 0)
            return 0;
        ssize_t written = ::write(m_fd, buffer, count);
        return written > 0 ? static_cast<size_t>(written) : 0;
    }

    bool Commit()
    {
        if (m_fd < 0)
            return false;
        ::close(m_fd);
        m_fd = -1;
        bool ok = ::rename(m_temp.c_str(), m_target.c_str()) == 0;
        if (!ok)
            ::unlink(m_temp.c_str());
        return ok;
    }

    void Discard()
    {
        if (m_fd >= 0) {
            ::close(m_fd);
            m_fd = -1;
        }
        if (!m_temp.IsEmpty()) {
            ::unlink(m_temp.c_str());
            m_temp.Clear();
        }
    }
};

class wxFFile : public wxFile {
public:
wxFFile() = default;
wxFFile(const wxString& path, const wchar_t* mode = L"rb") {
Open(path, (mode && mode[0] == L'w') ? wxFile::write : wxFile::read);
}
wxFFile(const wxString& path, const char* mode) {
Open(path, (mode && mode[0] == 'w') ? wxFile::write : wxFile::read);
}
};

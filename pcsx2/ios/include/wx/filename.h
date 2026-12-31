#include <unistd.h>
/*  PCSX2 iOS headless shim: wx/filename.h
 *  POSIX-backed subset of wxFileName sufficient for headless PCSX2 core.
 */

#pragma once

#include <wx/string.h>
#include <wx/filefn.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cerrno>
#include <climits>
#include <vector>

#define wxPATH_NORM_ALL 0x003f
#define wxPATH_NORM_CASE 0x0001
#define wxPATH_NORM_ABSOLUTE 0x0002
#define wxPATH_NORM_LONG 0x0004
#define wxPATH_NORM_SHORTCUT 0x0008
#define wxPATH_NORM_TILDE 0x0010
#define wxPATH_NORM_DOTS 0x0020
#define wxPATH_NORM_ENV_VARS 0x0040
#define wxPATH_MKDIR_FULL 0x0008
#define wxPATH_DOS 0x0001

class wxLongLong
{
    long long m_value;

public:
    wxLongLong(long long value = 0) : m_value(value) {}
    long long GetValue() const { return m_value; }
    long long ToLong() const { return m_value; }
    operator long long() const { return m_value; }
};

class wxFileName
{
    wxString m_fullPath;

    static wxString NormalizeSeparators(const wxString& p)
    {
        wxString out(p);
        out.Replace(wxString("\\"), wxString("/"));
        return out;
    }

    std::vector<wxString> SplitDirs() const
    {
        std::vector<wxString> dirs;
        const std::string& s = m_fullPath.ToStdString();
        size_t start = (s.size() > 0 && s[0] == '/') ? 1 : 0;
        size_t p = start;
        while (p < s.size()) {
            size_t e = s.find('/', p);
            if (e == std::string::npos)
                e = s.size();
            if (e > p && s.substr(p, e - p) != ".")
                dirs.push_back(wxString(s.substr(p, e - p)));
            p = e + 1;
        }
        return dirs;
    }

public:
 wxFileName(const wxString& fullpath, int) : wxFileName(fullpath) {}
 static bool Rmdir(const wxString& dir, int = 0) { return rmdir((const char*)dir.mb_str()) == 0; }
    wxFileName() = default;
    wxFileName(const wxString& fullpath) { Assign(fullpath); }
    wxFileName(const wxString& path, const wxString& name) { Assign(path, name); }
    wxFileName(const wxString& volume, const wxString& path, const wxString& name)
    {
        Assign(volume, path, name);
    }
    wxFileName(const wxFileName&) = default;

    void Assign(const wxString& fullpath) { m_fullPath = NormalizeSeparators(fullpath); }
    void Assign(const wxString& volume, const wxString& path, const wxString& name)
    {
        wxString p = path;
        if (!p.IsEmpty() && !p.EndsWith(wxString("/")))
            p += wxString("/");
        m_fullPath = NormalizeSeparators(volume + p + name);
    }
    void Assign(const wxString& path, const wxString& name)
    {
        wxString p = path;
        if (!p.IsEmpty() && !p.EndsWith(wxString("/")))
            p += wxString("/");
        m_fullPath = NormalizeSeparators(p + name);
    }
    void Assign(const wxFileName& other) { m_fullPath = other.m_fullPath; }
    void AssignCwd(const wxString& = wxEmptyString)
    {
        char buf[PATH_MAX];
        m_fullPath = getcwd(buf, sizeof(buf)) ? wxString(buf) : wxString();
    }
    void Clear() { m_fullPath.Clear(); }

    static bool IsCaseSensitive() { return true; }
    bool IsOk() const { return !m_fullPath.IsEmpty(); }
    bool IsRelative() const { return m_fullPath.IsEmpty() || m_fullPath.GetChar(0) != '/'; }
    bool IsAbsolute() const { return !IsRelative(); }
    bool HasVolume() const { return false; }
    wxString GetVolume() const { return wxString(); }

    wxString GetPath() const
    {
        std::string s = m_fullPath.ToStdString();
        size_t slash = s.rfind('/');
        return slash == std::string::npos ? wxString() : wxString(s.substr(0, slash));
    }
    wxString GetFullPath() const { return m_fullPath; }
    wxString GetAbsolutePath() const
    {
        if (IsAbsolute())
            return m_fullPath;
        char buf[PATH_MAX];
        if (!getcwd(buf, sizeof(buf)))
            return m_fullPath;
        return wxString(buf) + wxString("/") + m_fullPath;
    }
    wxString GetName() const
    {
        std::string s = m_fullPath.ToStdString();
        size_t slash = s.rfind('/');
        std::string base = slash == std::string::npos ? s : s.substr(slash + 1);
        size_t dot = base.rfind('.');
        return dot == std::string::npos ? wxString(base) : wxString(base.substr(0, dot));
    }
    wxString GetExt() const
    {
        std::string s = m_fullPath.ToStdString();
        size_t slash = s.rfind('/');
        std::string base = slash == std::string::npos ? s : s.substr(slash + 1);
        size_t dot = base.rfind('.');
        return dot == std::string::npos ? wxString() : wxString(base.substr(dot + 1));
    }
    wxString GetFullName() const
    {
        std::string s = m_fullPath.ToStdString();
        size_t slash = s.rfind('/');
        return slash == std::string::npos ? wxString(s) : wxString(s.substr(slash + 1));
    }
    size_t GetDirCount() const { return SplitDirs().size(); }
    wxString GetDir(size_t n) const
    {
        auto dirs = SplitDirs();
        return n < dirs.size() ? dirs[n] : wxString();
    }
    wxString GetDirs() const { return GetPath(); }

    void SetPath(const wxString& path) { Assign(path); }
    void SetVolume(const wxString&) {}
    bool IsDir() const { return DirExists(); }
    void SetFullName(const wxString& name)
    {
        wxString base = GetPath();
        if (!base.IsEmpty())
            base += wxString("/");
        m_fullPath = base + name;
    }
    void SetName(const wxString& name) { Assign(GetPath() + wxString("/") + name + wxString(".") + GetExt()); }
    void SetExt(const wxString& ext)
    {
        wxString base = GetPath();
        if (!base.IsEmpty())
            base += wxString("/");
        base += GetName();
        if (!ext.IsEmpty())
            base += wxString(".") + ext;
        m_fullPath = base;
    }

    bool RemoveLastDir()
    {
        auto dirs = SplitDirs();
        if (dirs.empty())
            return false;
        dirs.pop_back();
        wxString out(IsAbsolute() ? "/" : "");
        for (size_t i = 0; i < dirs.size(); ++i) {
            if (i)
                out += wxString("/");
            out += dirs[i];
        }
        m_fullPath = out;
        return true;
    }
    bool RemoveDir(size_t n)
    {
        auto dirs = SplitDirs();
        if (n >= dirs.size())
            return false;
        dirs.erase(dirs.begin() + static_cast<ptrdiff_t>(n));
        wxString out(IsAbsolute() ? "/" : "");
        for (size_t i = 0; i < dirs.size(); ++i) {
            if (i)
                out += wxString("/");
            out += dirs[i];
        }
        m_fullPath = out;
        return true;
    }

    bool Normalize(int = wxPATH_NORM_ALL, const wxString& = wxEmptyString)
    {
        auto dirs = SplitDirs();
        std::vector<wxString> resolved;
        for (const auto& d : dirs) {
            if (d == wxString("..")) {
                if (!resolved.empty() && resolved.back() != "..")
                    resolved.pop_back();
                else if (!IsAbsolute())
                    resolved.push_back(d);
            } else {
                resolved.push_back(d);
            }
        }
        wxString out(IsAbsolute() ? "/" : "");
        for (size_t i = 0; i < resolved.size(); ++i) {
            if (i)
                out += wxString("/");
            out += resolved[i];
        }
        m_fullPath = out;
        return true;
    }
    bool MakeRelativeTo(const wxString& pathBase = wxEmptyString)
    {
        if (pathBase.IsEmpty() || IsRelative())
            return false;
        wxString base = pathBase;
        while (base.EndsWith(wxString("/")))
            base = base.BeforeLast('/');
        if (m_fullPath.StartsWith(base + wxString("/"))) {
            m_fullPath = m_fullPath.Mid(base.Len() + 1);
            return true;
        }
        return false;
    }
    bool MakeAbsolute(const wxString& cwd = wxEmptyString)
    {
        if (IsAbsolute())
            return true;
        wxString base = cwd;
        if (base.IsEmpty()) {
            char buf[PATH_MAX];
            if (!getcwd(buf, sizeof(buf)))
                return false;
            base = wxString(buf);
        }
        m_fullPath = base + wxString("/") + m_fullPath;
        Normalize();
        return true;
    }
    static bool SplitVolume(const wxString& fullpath, wxString* volume, wxString* path)
    {
        if (volume)
            *volume = wxString();
        if (path)
            *path = fullpath;
        return true;
    }

    static bool FileExists(const wxString& path) { return ::access(path.ToUTF8().data(), F_OK) == 0; }
    static bool DirExists(const wxString& path) { struct stat st; return ::stat(path.ToUTF8().data(), &st)==0 && S_ISDIR(st.st_mode); }
    bool FileExists() const
    {
        struct stat st;
        return !m_fullPath.IsEmpty() && stat(m_fullPath.c_str(), &st) == 0 && S_ISREG(st.st_mode);
    }
    bool DirExists() const
    {
        struct stat st;
        return !m_fullPath.IsEmpty() && stat(m_fullPath.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
    }
    bool Exists() const
    {
        struct stat st;
        return !m_fullPath.IsEmpty() && stat(m_fullPath.c_str(), &st) == 0;
    }
    bool IsDirWritable() const { return access(m_fullPath.c_str(), W_OK) == 0; }
    bool IsDirReadable() const { return access(m_fullPath.c_str(), R_OK) == 0; }
    bool SetCwd() const { return chdir(m_fullPath.c_str()) == 0; }
    bool Mkdir(int perm = 0777, int flags = 0) const
    {
        wxString path = GetPath();
        if ((flags & wxPATH_MKDIR_FULL) && !path.IsEmpty() && path != "/") {
            wxFileName parent(path);
            if (!parent.DirExists() && !parent.Mkdir(perm, flags))
                return false;
        }
        return mkdir(m_fullPath.c_str(), static_cast<mode_t>(perm)) == 0 || errno == EEXIST;
    }
    bool Rmdir() const { return rmdir(m_fullPath.c_str()) == 0; }

    static wxLongLong GetSize(const wxString& path)
    {
        struct stat st;
        return (stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode))
                   ? wxLongLong(static_cast<long long>(st.st_size))
                   : wxLongLong(-1);
    }
    static const wxString& GetPathSeparators()
    {
        static const wxString sep("/");
        return sep;
    }

    bool SameAs(const wxFileName& other) const
    {
        return m_fullPath.ToStdString() == other.m_fullPath.ToStdString();
    }
    wxCharBuffer ToUTF8() const { return m_fullPath.ToUTF8(); }
    wxCharBuffer ToAscii() const { return m_fullPath.ToAscii(); }

    bool operator==(const wxFileName& o) const { return SameAs(o); }
    bool operator!=(const wxFileName& o) const { return !SameAs(o); }
};

#ifndef wxDIR_FILES
#define wxDIR_FILES 0x0001
#endif
#ifndef wxDIR_DIRS
#define wxDIR_DIRS  0x0002
#endif
#ifndef wxDIR_HIDDEN
#define wxDIR_HIDDEN 0x0004
#endif

inline bool wxCopyFile(const wxString& src, const wxString& dst, bool overwrite = true) {
    if (!overwrite && wxFileExists(dst)) return false;
    FILE* in = std::fopen(src.ToUTF8().data(), "rb");
    if (!in) return false;
    FILE* out = std::fopen(dst.ToUTF8().data(), "wb");
    if (!out) { std::fclose(in); return false; }
    char buf[4096]; size_t n; bool ok=true;
    while ((n=fread(buf,1,sizeof(buf),in))>0) { if (fwrite(buf,1,n,out)!=n) { ok=false; break; } }
    std::fclose(in); std::fclose(out);
    return ok;
}
inline bool wxRenameFile(const wxString& src, const wxString& dst, bool overwrite = true) {
    if (!overwrite && wxFileExists(dst)) return false;
    if (overwrite) ::remove(dst.ToUTF8().data());
    return ::rename(src.ToUTF8().data(), dst.ToUTF8().data()) == 0;
}
inline FILE* wxFopen(const wxFileName& fn, const char* mode) { return std::fopen(fn.GetFullPath().ToUTF8().data(), mode); }
inline wxString wxGetCwd() { wxFileName cwd; cwd.AssignCwd(); return cwd.GetFullPath(); }

/*  PCSX2 iOS headless shim: wx/config.h
 *  In-memory config replacement; no files or wxWidgets dependency.
 */

#pragma once

#include <wx/string.h>
#include <map>

class wxConfigBase
{
    std::map<wxString, wxString> m_entries;
    wxString m_path;

public:
    virtual ~wxConfigBase() = default;

    void SetPath(const wxString& path) { m_path = path; }
    wxString GetPath() const { return m_path; }
    bool HasGroup(const wxString&) const { return false; }
    bool HasEntry(const wxString& key) const { return m_entries.count(Key(key)) != 0; }
    bool DeleteEntry(const wxString& key) { return m_entries.erase(Key(key)) != 0; }
    bool Flush() { return true; }

    bool Read(const wxString& key, wxString* val) const
    {
        auto it = m_entries.find(Key(key));
        if (it == m_entries.end())
            return false;
        if (val)
            *val = it->second;
        return true;
    }
    bool Read(const wxString& key, wxString* val, const wxString& def) const
    {
        if (!Read(key, val) && val)
            *val = def;
        return false;
    }
    wxString Read(const wxString& key, const wxString& def = wxString()) const
    {
        wxString out;
        Read(key, &out, def);
        return out;
    }
    bool Read(const wxString& key, long* val, long def = 0) const
    {
        wxString s;
        if (!Read(key, &s))
            return false;
        return s.ToLong(val);
    }
    bool Read(const wxString& key, int* val, int def = 0) const
    {
        wxString s;
        if (!Read(key, &s))
            return false;
        return s.ToInt(val);
    }
    bool Read(const wxString& key, bool* val, bool def = false) const
    {
        wxString s;
        if (!Read(key, &s))
            return false;
        int iv = 0; *val = (s.ToInt(&iv) && iv != 0);
        return true;
    }
    bool Write(const wxString& key, const wxString& val)
    {
        m_entries[Key(key)] = val;
        return true;
    }
    bool Write(const wxString& key, long val) { return Write(key, wxString::Format(wxT("%ld"), val)); }
    bool Write(const wxString& key, int val) { return Write(key, wxString::Format(wxT("%d"), val)); }
    bool Write(const wxString& key, bool val) { return Write(key, wxString::Format(wxT("%d"), val ? 1 : 0)); }

    static wxConfigBase* Get() { return nullptr; }
    static wxConfigBase* Set(wxConfigBase*) { return nullptr; }

private:
    wxString Key(const wxString& key) const { return m_path + wxString("/") + key; }
};

class wxFileConfig : public wxConfigBase
{
public:
    wxFileConfig() = default;
    wxFileConfig(const wxString&, const wxString& = wxString(),
                 const wxString& = wxString(), const wxString& = wxString()) {}
};

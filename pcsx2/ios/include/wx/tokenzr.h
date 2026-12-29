/*  PCSX2 iOS headless shim: wx/tokenzr.h */

#pragma once

#include <wx/string.h>
#include <vector>

enum wxStringTokenizerMode
{
    wxTOKEN_INVALID = -1,
    wxTOKEN_DEFAULT = 0,
    wxTOKEN_STRTOK,
    wxTOKEN_RET_EMPTY,
    wxTOKEN_RET_EMPTY_ALL,
    wxTOKEN_RET_DELIMS
};

class wxStringTokenizer
{
    wxString m_string;
    wxString m_delims;
    wxStringTokenizerMode m_mode;
    size_t m_pos;
    bool m_hasMore;

public:
    wxStringTokenizer(const wxString& str = wxString(),
                      const wxString& delims = wxT(" \t\r\n"),
                      wxStringTokenizerMode mode = wxTOKEN_DEFAULT)
        : m_string(str), m_delims(delims), m_mode(mode), m_pos(0), m_hasMore(true)
    {
        if (m_mode == wxTOKEN_STRTOK)
            m_mode = wxTOKEN_DEFAULT;
    }

    void SetString(const wxString& str, const wxString& delims = wxString())
    {
        m_string = str;
        if (!delims.IsEmpty())
            m_delims = delims;
        m_pos = 0;
        m_hasMore = true;
    }

    bool HasMoreTokens() const { return m_hasMore; }

    wxString GetNextToken()
    {
        if (!m_hasMore)
            return wxString();
        const std::string& s = m_string.ToStdString();
        const std::string& d = m_delims.ToStdString();
        size_t begin = s.find_first_not_of(d, m_pos);
        if (begin == std::string::npos) {
            m_hasMore = false;
            return wxString();
        }
        size_t end = s.find_first_of(d, begin);
        if (end == std::string::npos) {
            m_pos = s.size();
            m_hasMore = false;
            return wxString(s.substr(begin));
        }
        m_pos = end + 1;
        return wxString(s.substr(begin, end - begin));
    }

    wxString GetString() const { return m_string; }
    size_t CountTokens() const
    {
        wxStringTokenizer tmp(*this);
        size_t n = 0;
        while (tmp.HasMoreTokens()) {
            tmp.GetNextToken();
            ++n;
        }
        return n;
    }
};

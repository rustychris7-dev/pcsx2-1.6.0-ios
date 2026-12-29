/*  PCSX2 iOS headless shim: wx/gdicmn.h */

#pragma once

class wxPoint
{
public:
    int x, y;
    wxPoint(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    bool operator==(const wxPoint& o) const { return x == o.x && y == o.y; }
    bool operator!=(const wxPoint& o) const { return !(*this == o); }
};

class wxSize
{
public:
    int x, y;
    wxSize(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    int GetWidth() const { return x; }
    int GetHeight() const { return y; }
    bool operator==(const wxSize& o) const { return x == o.x && y == o.y; }
    bool operator!=(const wxSize& o) const { return !(*this == o); }
};

class wxRect
{
public:
    int x, y, width, height;
    wxRect(int x_ = 0, int y_ = 0, int w = 0, int h = 0) : x(x_), y(y_), width(w), height(h) {}
    wxRect(const wxPoint& pos, const wxSize& size)
        : x(pos.x), y(pos.y), width(size.x), height(size.y) {}
    int GetX() const { return x; }
    int GetY() const { return y; }
    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
    bool IsEmpty() const { return width <= 0 || height <= 0; }
    bool operator==(const wxRect& o) const
    {
        return x == o.x && y == o.y && width == o.width && height == o.height;
    }
    bool operator!=(const wxRect& o) const { return !(*this == o); }
};

extern const wxPoint wxDefaultPosition;
extern const wxSize wxDefaultSize;
extern const wxRect wxDefaultRect;

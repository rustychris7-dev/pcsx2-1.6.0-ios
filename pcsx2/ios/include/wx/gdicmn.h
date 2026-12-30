/*  PCSX2 iOS headless shim: wx/gdicmn.h */

#pragma once

#include <wx/defs.h>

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
    void SetWidth(int w) { x = w; }
    void SetHeight(int h) { y = h; }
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
    int GetLeft() const { return x; }
    int GetTop() const { return y; }
    int GetRight() const { return x + width - 1; }
    int GetBottom() const { return y + height - 1; }
    wxPoint GetPosition() const { return wxPoint(x, y); }
    wxPoint GetLeftTop() const { return wxPoint(x, y); }
    wxSize GetSize() const { return wxSize(width, height); }
    void SetX(int v) { x = v; }
    void SetY(int v) { y = v; }
    void SetWidth(int v) { width = v; }
    void SetHeight(int v) { height = v; }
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

class wxColour {
public:
    unsigned char r=0,g=0,b=0,a=255;
    wxColour() = default;
    wxColour(unsigned char R,unsigned char G,unsigned char B,unsigned char A=255):r(R),g(G),b(B),a(A){}
};
typedef wxColour wxColor;

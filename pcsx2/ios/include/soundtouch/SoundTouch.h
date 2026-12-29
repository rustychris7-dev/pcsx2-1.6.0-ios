/*  PCSX2 iOS stub: SoundTouch.h */
#pragma once
#include <cstddef>
namespace soundtouch {
class SoundTouch {
public:
    SoundTouch() = default;
    void setSampleRate(unsigned int) {}
    void setChannels(unsigned int) {}
    void setTempo(double) {}
    void setPitch(double) {}
    void setRate(double) {}
    void setSetting(int, int) {}
    void putSamples(const short*, unsigned int) {}
    unsigned int receiveSamples(short*, unsigned int) { return 0; }
    unsigned int numUnprocessedSamples() const { return 0; }
    void clear() {}
    void flush() {}
};
}
using namespace soundtouch;

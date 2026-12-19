// native/wave_quad.hpp: the reference against the wave reads it replaces, written with the
// SDK's q31 multiply, over random waves (any value and slope), phases, increments and
// balances, including both balance ends and 0.
// The routines (native/*.s) were matched against these references sample for sample on
// the BF707 functional simulator; a host build, as here, runs the references.
#include "native/wave_quad.hpp"
#include <opxy/math/q31.hpp>
using namespace opxy;
static u32 r = 99;
static u32 next() { r = r * 1664525u + 1013904223u; return r ^ (r >> 13); }
static i16 read(const u32* w, u32 p) {
    const u32 pair = w[p >> 24];
    return static_cast<i16>(static_cast<i16>(pair) + q31::multiply((static_cast<i32>(pair) >> 16) * 32768, static_cast<i32>(p & 0xffffff)));
}
static i16 fade(const u32* a, const u32* b, u32 p, u16 w) {
    const i32 l = read(a, p), rr = read(b, p);
    return static_cast<i16>(l + q31::multiply((rr - l) * 32768, w));
}
int main() {
    static u32 table[128 * 4];
    for (u32& word : table) word = next();
    table[0] = 0x7fff7fffu; table[1] = 0x80008000u; table[2] = 0x80007fffu; table[3] = 0x7fff8000u;
    for (unsigned t = 0; t < 20000; ++t) {
        macroosc::native::WaveQuad s;
        s.a = table + 128 * (next() % 4); s.b = table + 128 * (next() % 4);
        for (unsigned k = 0; k < 4; ++k) { s.phase[k] = next(); s.increment[k] = next() >> (t % 9); }
        s.balance = t < 3 ? (t == 0 ? 0 : t == 1 ? 1 : 65535) : next() & 0xffff;
        const unsigned size = next() % 24 + 1;
        u32 phase[4] = {s.phase[0], s.phase[1], s.phase[2], s.phase[3]};
        i16 out[24];
        macroosc::native::wave_quad(s, out, size);
        for (unsigned i = 0; i < size; ++i) {
            i32 sum = 0;
            for (unsigned k = 0; k < 4; ++k) { phase[k] += s.increment[k]; sum += fade(s.a, s.b, phase[k] >> 1, static_cast<u16>(s.balance)); }
            if (out[i] != static_cast<i16>(sum >> 2)) return 1;
        }
        for (unsigned k = 0; k < 4; ++k) if (phase[k] != s.phase[k]) return 2;
    }
    return 0;
}

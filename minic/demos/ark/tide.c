// UNDERTOW / eight free-running phase voices with beat envelopes
#include "../../lib/audio/pluck.h"
static inline void oscillator(Lane out, Lane degree, Lane clock) {
    phase.u = degree.u << shift.u;
    phase = read_word(phase.u, 1);
    phase.u = phase.u * clock.u;
    out.f = (float) phase.i;
    out.f = out.f * unit.f;
    out.f = out.f * (1 - fmaxf(out.f, -out.f)) * 4;
}
static inline void pad(int interval, float panL, float panR) {
    phase.u = interval;
    phase.u = root.u + phase.u;
    oscillator(tone, phase, sampleIndex);
    left.f = left.f + tone.f * panL;
    right.f = right.f + tone.f * panR;
}
static inline void bell(int delay, float panL, float panR) {
    phase.u = delay;
    phase.u = beat.u - phase.u;
    phase.u = phase.u & mask.u;
    gain.u = 208;
    phase.u = phase.u + gain.u;
    phase.u = read_byte(phase.u, 1);
    phase.u = root.u + phase.u;
    oscillator(tone, phase, localTime);
    tone.f = tone.f * envelope.f;
    gain.f = 1 + duration.f;
    tone.f = tone.f * gain.f;
    left.f = left.f + tone.f * panL;
    right.f = right.f + tone.f * panR;
}
void tide(void) {
#include "../../lib/audio/clock.h"
    Lane root;
    tempo(6553600, 12800);
    phase.u = 3;
    temp.u = beat.u >> phase.u;
    phase.u = 63;
    temp.u = temp.u & phase.u;
    phase.u = 144;
    root.u = temp.u + phase.u;
    root.u = read_byte(root.u, 1);
    duration.u = temp.u >> shift.u;
    phase.u = 240;
    duration.u = phase.u + duration.u;
    duration.u = read_byte(duration.u, 1);
    duration.f = (float) duration.i;
    duration.f = duration.f * 0.01;

    pad(7, 0.14, 0.075);
    pad(9, 0.051, 0.123);
    pad(11, 0.084, 0.046);
    pad(15, 0.043, 0.062);
    phase.u = 7;
    phase.u = phase.u & beat.u;
    gain.f = (float) phase.i;
    gain.f = (gain.f + age.f) * 0.125;
    gain.f = gain.f * (1 - gain.f) * 3;
    left.f = left.f * gain.f;
    right.f = right.f * gain.f;

    // Pulsed sub and a second harmonic.
    oscillator(tone, root, localTime);
    phase.u = phase.u + phase.u;
    harmonic.f = (float) phase.i;
    harmonic.f = harmonic.f * unit.f;
    harmonic.f = harmonic.f * (1 - fmaxf(harmonic.f, -harmonic.f)) * 4;
    tone.f = tone.f + harmonic.f * 0.27;
    tone.f = tone.f * decay.f * attack.f;
    tone.f = tone.f * (duration.f * 0.18 + 0.055);
    left.f = left.f + tone.f;
    right.f = right.f + tone.f;
    bell(0, 0.094, 0.071);
    bell(3, 0.023, 0.052);
    bell(6, 0.026, 0.013);

    // A two-beat glass lead with a soft mallet transient.
    gain.u = beat.u >> shift.u;
    phase.u = 31;
    gain.u = gain.u & phase.u;
    phase.u = 256;
    gain.u = gain.u + phase.u;
    gain.u = read_byte(gain.u, 1);
    if (!gain.u) goto rest;
    phase.u = 3;
    harmonic.u = beat.u & phase.u;
    harmonic.u = harmonic.u * period.u;
    harmonic.u = harmonic.u + localTime.u;
    sweep.f = (float) harmonic.i;
    sweep.f = sweep.f / 51200;
    noise.f = fminf(1, sweep.f * 18);
    noise.f = noise.f * (1 - sweep.f);
    gain.u = gain.u + root.u;
    oscillator(tone, gain, harmonic);
    tone.f = tone.f * noise.f * 0.146;
    left.f = left.f + tone.f;
    right.f = right.f + tone.f;
rest:
    // Route the drum bus separately.
    root = left;
    spare = right;
    left = zero;
    right = zero;
#include "../../lib/audio/drums.h"
    left.f = left.f * duration.f + root.f;
    right.f = right.f * duration.f + spare.f;
    left.f = left.f * 0.81;
    right.f = right.f * 0.81;
#include "../../lib/audio/stereo.h"
}

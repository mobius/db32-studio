#include "../lib/audio/pluck.h"
void music(void) {
    Lane sampleIndex, index, period, time, duration, beat, localTime, age, one, decay, envelope, attack, mask, shift, unit, four, phase, tone, gain, harmonic, noiseEnv, seed, noise, sweep, temp, spare, left, right;
    // One lane per sample. 32 eighths at 112.5 BPM, wrapped 32-bit phase.
    sampleIndex.u = uniform(14);
    index.u = lane_id(2);
    sampleIndex.u = sampleIndex.u + index.u;
    period.u = 409600;
    sampleIndex.u = sampleIndex.u + period.u;
    period.u = 12800;
    time.f = (float) sampleIndex.i;
    duration.f = (float) period.i;
    time.f = time.f / duration.f;
    beat.i = (int) time.f;
    localTime.u = beat.u * period.u;
    localTime.u = sampleIndex.u - localTime.u;
    age.f = (float) beat.i;
    age.f = time.f - age.f;
    one.f = 1;
    decay.f = one.f - age.f;
    envelope.f = decay.f * decay.f;
    attack.f = 90;
    attack.f = attack.f * age.f;
    attack.f = fminf(attack.f, one.f);
    envelope.f = envelope.f * attack.f;
    mask.u = 31;
    shift.u = 2;
    unit.f = 0.0000000004656612873;
    four.f = 4;
    left = zero;
    right = zero;
    pluck(0, 128, 0.16, decay.f, 0.29, 0.29);
    pluck(0, 160, 0.33, envelope.f, 0.114, 0.07);
    pluck(1, 160, 0.24, envelope.f, 0.045, 0.075);
    pluck(0, 192, 0.35, envelope.f, 0.17, 0.195);
    pluck(3, 192, 0.2, envelope.f, 0.066, 0.032);
    pluck(6, 192, 0.1, envelope.f, 0.018, 0.041);
#include "../lib/audio/drums.h"
    period.u = 3;
    index.u = index.u << period.u;
    write_word(left, index.u, 0);
    period.u = 4;
    index.u = index.u + period.u;
    write_word(right, index.u, 0);
}

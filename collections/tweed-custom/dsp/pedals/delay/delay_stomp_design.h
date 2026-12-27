void bqDesign(unsigned b, float freq, float q, unsigned kind, float gain) {
    const float omega = (freq * 6.2831854820251465f) / f(1);
    float angle = omega;
    bool cp = true, sp = true;
    if (omega > 1.5707963705062866f) {
        if (omega <= 3.1415927410125732f) {
            angle = 3.1415927410125732f - omega;
            cp = false;
        } else if (omega <= 4.71238899230957f) {
            angle = omega - 3.1415927410125732f;
            cp = false;
            sp = false;
        } else {
            angle = 6.2831854820251465f - omega;
            sp = false;
        }
    }
    const float t = angle * angle;
    float co = ((((2.4801587642286904e-5f - t * 2.755731998149713e-7f) * t - .0013888889225199819f) * t +
                 .0416666679084301f) *
                    t -
                .5f) *
                   t +
               1.f;
    float si = (((((2.7557318844628753e-6f - t * 2.5052107943679403e-8f) * t - .00019841270113829523f) * t +
                  .008333333767950535f) *
                     t -
                 .1666666716337204f) *
                    t +
                1.f) *
               angle;
    if (!cp) co = -co;
    if (!sp) si = -si;
    const float middle = co * -2.f, alpha = si / (q + q), other = 1.f - alpha, inv = 1.f / (alpha + 1.f);
    float b0, b1, b2;
    if (kind == 0) {
        const float num = (1.f - co) * gain;
        b0 = (num * .5f) * inv;
        b1 = inv * num;
        b2 = b0;
    } else if (kind == 1) {
        b0 = inv * (alpha * gain);
        b1 = inv * 0.f;
        b2 = (-(alpha * gain)) * inv;
    } else {
        const float num = -(co + 1.f) * gain;
        b0 = ((-num) * .5f) * inv;
        b1 = inv * num;
        b2 = b0;
    }
    for (unsigned c = 0; c < 1; ++c) {
        unsigned p = b + c * 7;
        put(p, b0);
        put(p + 1, b1);
        put(p + 2, b2);
        put(p + 3, middle * inv);
        put(p + 4, other * inv);
    }
}
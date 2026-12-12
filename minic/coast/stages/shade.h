paint:
    a.u = 255;
    b.u = 8;
    oz.u = pigment.u & a.u;
    pigment.u = pigment.u >> b.u;
    oy.u = pigment.u & a.u;
    ox.u = pigment.u >> b.u;
    ox.f = (float) ox.i;
    oy.f = (float) oy.i;
    oz.f = (float) oz.i;
    a.f = 0.003921569;
    light.f = light.f * a.f;
    ox = scale3(ox, light.f);
    b.f = 0.018;
    oz.f = oz.f + b.f;
output:
    x.u = lane_id(2);
    write_rgb(ox, x.u, 0);

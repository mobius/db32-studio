    period.u = 3;
    index.u = index.u << period.u;
    write_word(left, index.u, 0);
    period.u = 4;
    index.u = index.u + period.u;
    write_word(right, index.u, 0);

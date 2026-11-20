#pragma once

#include <bits/stdc++.h>

#define ll long long

inline void binSearch()
{
    auto f = [](ll mid) -> bool { return mid < 0; };
    ll hb = 10;
    ll lb = 0;
    while (hb - lb > 1)
    {
        ll mid = (lb + hb) / 2;
        if (f(mid)) lb = mid;
        else hb = mid;
    }
}

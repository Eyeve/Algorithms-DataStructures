#pragma once

#include <bits/stdc++.h>

#define ll long long

using namespace std;

ll lcm(ll a, ll b)
{
    return a * b / gcd(a, b);
}

ll my_gcd(ll a, ll b) {
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

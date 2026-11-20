#pragma once

#include <bits/stdc++.h>

#define ll long long

ll ModPow(ll a, ll b, ll mod)
{
    ll result = 1;
    while (b)
    {
        if (b & 1)
        {
            result *= a;
            result %= mod;
        }
        a *= a;
        a %= mod;
        b >>= 1;
    }
    return result;
}
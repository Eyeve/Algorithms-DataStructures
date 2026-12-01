#pragma once

#include <bits/stdc++.h>

using namespace std;

vector<ll> divs(ll n)
{
    vector<ll> out;
    for (ll i = 1; i * i <= n; ++i)
    {
        if (n % i == 0)
        {
            out.push_back(i);
            if (n / i != i)
            {
                out.push_back(n / i);
            }
        }
    }
    sort(out.begin(), out.end());
    return out;
}

vector<ll> primeDivs(ll n)
{
    vector<ll> out;
    for (ll i = 2; i * i <= n; ++i)
    {
        while (n % i == 0)
        {
            out.push_back(i);
            n /= i;
        }
    }
    if (n > 1)
    {
        out.push_back(n);
    }
    return out;
}
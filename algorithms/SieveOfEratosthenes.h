#pragma once

#include <bits/stdc++.h>

#define ll long long

vector<ll> sieve(ll n)
{
    vector<bool> mark(n, true);
    vector<ll> primes;
    primes.push_back(2);

    for (ll i = 3; i * i <= n; i += 2)
    {
        if (mark[i])
        {
            for (ll j = i * i; j < n; j += i)
            {
                mark[j] = false;
            }
        }
    }
    for (ll i = 3; i < n; ++i)
    {
        if (mark[i])
            primes.push_back(i);
    }
    return primes;
}
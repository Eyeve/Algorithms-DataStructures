#pragma once

#include <bits/stdc++.h>

using namespace std;

template <typename T, T (*Op)(T, T), T (*GetE)()>
struct SegTree
{
    vector<T> data;
    size_t n;

    explicit SegTree(size_t n, T def = GetE())
        : data(2 * n, def), n(n)
    {}

    explicit SegTree(const vector<T>& v)
        : SegTree(v.size())
    {
        for (size_t i = 0; i < n; ++i)
            data[i + n] = v[i];
        for (size_t i = n - 1; i > 0; --i)
            data[i] = Op(data[i << 1], data[i << 1 | 1]);
    }

    void set(size_t pos, T val)
    {
        for (data[pos += n] = val; pos >>= 1;)
            data[pos] = Op(data[pos << 1], data[pos << 1 | 1]);
    }

    T get(size_t pos)
    {
        return data[pos + n];
    }

    T query(size_t l, size_t r)
    { // query [l, r)
        T ra = GetE(), rb = GetE();
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ra = Op(ra, data[l++]);
            if (r & 1) rb = Op(data[--r], rb);
        }
        return Op(ra, rb);
    }
};
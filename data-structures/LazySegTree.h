#pragma once

#include <bits/stdc++.h>

using namespace std;

// T       - тип значения в узле
// F       - тип отложенной операции
// Op      - объединение двух значений (ассоциативная), GetE - нейтральный элемент
// Apply   - применить операцию f к значению x отрезка длины len
// Compose - композиция операций: Compose(f, g) = "сначала g, потом f"
// GetId   - тождественная операция
template <typename T, typename F,
          T (*Op)(T, T), T (*GetE)(),
          T (*Apply)(F, T, size_t),
          F (*Compose)(F, F), F (*GetId)()>
struct LazySegTree
{
    size_t n, sz, lg;
    vector<T> data;
    vector<F> lazy;

    explicit LazySegTree(size_t n, T def = GetE())
        : n(n)
    {
        for (sz = 1, lg = 0; sz < n; sz <<= 1) ++lg;
        data.assign(2 * sz, GetE());
        lazy.assign(sz, GetId());
        for (size_t i = 0; i < n; ++i)
            data[i + sz] = def;
        for (size_t i = sz - 1; i > 0; --i)
            pull(i);
    }

    explicit LazySegTree(const vector<T>& v)
        : LazySegTree(v.size())
    {
        for (size_t i = 0; i < n; ++i)
            data[i + sz] = v[i];
        for (size_t i = sz - 1; i > 0; --i)
            pull(i);
    }

    void set(size_t pos, T val)
    {
        pos += sz;
        for (size_t i = lg; i > 0; --i) push(pos >> i, i);
        data[pos] = val;
        for (size_t i = 1; i <= lg; ++i) pull(pos >> i);
    }

    T get(size_t pos)
    {
        pos += sz;
        for (size_t i = lg; i > 0; --i) push(pos >> i, i);
        return data[pos];
    }

    T query(size_t l, size_t r)
    { // query [l, r)
        if (l >= r) return GetE();
        l += sz, r += sz;
        pushBounds(l, r);
        T ra = GetE(), rb = GetE();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ra = Op(ra, data[l++]);
            if (r & 1) rb = Op(data[--r], rb);
        }
        return Op(ra, rb);
    }

    void apply(size_t l, size_t r, F f)
    { // apply f on [l, r)
        if (l >= r) return;
        l += sz, r += sz;
        pushBounds(l, r);
        {
            size_t l2 = l, r2 = r, len = 1;
            for (; l2 < r2; l2 >>= 1, r2 >>= 1, len <<= 1) {
                if (l2 & 1) applyNode(l2++, f, len);
                if (r2 & 1) applyNode(--r2, f, len);
            }
        }
        for (size_t i = 1; i <= lg; ++i) {
            if (((l >> i) << i) != l) pull(l >> i);
            if (((r >> i) << i) != r) pull((r - 1) >> i);
        }
    }

private:
    void pull(size_t k)
    {
        data[k] = Op(data[k << 1], data[k << 1 | 1]);
    }

    // len - длина отрезка, за который отвечает узел k
    void applyNode(size_t k, F f, size_t len)
    {
        data[k] = Apply(f, data[k], len);
        if (k < sz) lazy[k] = Compose(f, lazy[k]);
    }

    // k лежит на высоте i (листья - высота 0)
    void push(size_t k, size_t i)
    {
        size_t len = size_t(1) << (i - 1);
        applyNode(k << 1, lazy[k], len);
        applyNode(k << 1 | 1, lazy[k], len);
        lazy[k] = GetId();
    }

    void pushBounds(size_t l, size_t r)
    {
        for (size_t i = lg; i > 0; --i) {
            if (((l >> i) << i) != l) push(l >> i, i);
            if (((r >> i) << i) != r) push((r - 1) >> i, i);
        }
    }
};

/* Пример: прибавление на отрезке, сумма на отрезке

using ll = long long;
ll Op(ll a, ll b) { return a + b; }
ll E() { return 0; }
ll Apply(ll f, ll x, size_t len) { return x + f * (ll)len; }
ll Compose(ll f, ll g) { return f + g; }
ll Id() { return 0; }

LazySegTree<ll, ll, Op, E, Apply, Compose, Id> st(v);
st.apply(l, r, x);
st.query(l, r);

Пример: присвоение на отрезке, минимум. Нужен "пустой" маркер, например F = pair<bool,ll>
или ll с INF-значением в качестве Id.
*/
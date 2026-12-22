// https://github.com/code4WRO/atcoder/blob/main/template.cpp
#include <iostream>
#include <algorithm>
#include <array>
#include <cassert>
#include <bitset>
#include <cmath>
#include <complex>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <cctype>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using i128 = __int128_t;
using u128 = __uint128_t;

using pii = pair<int, int>;
using pll = pair<ll, ll>;
using tiii = tuple<int, int, int>;
using tiill = tuple<int, int, ll>;

template <class T>
using v = vector<T>;
using vi = vector<int>;
using vl = vector<ll>;
using vd = vector<double>;
using vpii = vector<pii>;
using vc = vector<char>;
using vs = vector<string>;
using vb = vector<bool>;
using vvi = vector<vi>;
using vvl = vector<vl>;
using vvb = vector<vb>;
using vvs = vector<vs>;
using vvpii = vector<vpii>;
using Graph = vector<vector<int>>;

constexpr int INF = 1000000000;
constexpr ll LINF = (1LL << 62);
constexpr int MOD = 998244353;
constexpr int MOD1 = 1000000007;
constexpr ld EPS = 1e-12;
constexpr ld PI = 3.141592653589793238462643383279502884L;

constexpr int dx4[] = {1, 0, -1, 0};
constexpr int dy4[] = {0, 1, 0, -1};
constexpr int dx8[] = {1, 1, 1, 0, 0, -1, -1, -1};
constexpr int dy8[] = {1, 0, -1, 1, -1, 1, 0, -1};
vi digit = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
vl primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)
#define reps(i, s, n) for (int i = (s); i < (int)(n); i++)
#define rreps(i, s, n) for (int i = (int)(s) - 1; i >= (int)(n); i--)
#define each(x, a) for (auto &&x : (a))
#define eachs(x, y, a, i) for (auto &[x, y] : a[i])
#define siz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define faster()                 \
    ios::sync_with_stdio(false); \
    cin.tie(nullptr);

template <class T>
bool chmin(T &a, const T &b)
{
    if (a > b)
    {
        a = b;
        return true;
    }
    return false;
}

template <class T>
bool chmax(T &a, const T &b)
{
    if (a < b)
    {
        a = b;
        return true;
    }
    return false;
}

template <class T>
void read(T &x)
{
    cin >> x;
}

template <class T, class... Ts>
void read(T &x, Ts &...xs)
{
    cin >> x;
    read(xs...);
}

template <class T>
void read(vector<T> &a)
{
    for (auto &x : a)
        cin >> x;
}

template <class T>
void print(const T &x)
{
    cout << x << '\n';
}

template <class T>
void print(const vector<T> &a)
{
    rep(i, a.size())
    {
        if (i)
            cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

template <class T>
ll sum(const vector<T> &a)
{
    return accumulate(all(a), 0LL);
}

template <class T>
T min_value(const vector<T> &a)
{
    return *min_element(all(a));
}

template <class T>
T max_value(const vector<T> &a)
{
    return *max_element(all(a));
}

ll power(ll base, ll exp)
{
    ll res = 1;
    while (exp > 0)
    {
        if (exp & 1)
            res *= base;
        base *= base;
        exp >>= 1;
    }
    return res;
}

template <class T>
vector<T> prefix_sum(const vector<T> &a)
{
    vector<T> s(a.size() + 1);
    rep(i, a.size()) s[i + 1] = s[i] + a[i];
    return s;
}

template <class T>
vector<T> compress(vector<T> a)
{
    sort(all(a));
    a.erase(unique(all(a)), a.end());
    return a;
}

template <class T>
int lower_bound_index(const vector<T> &a, const T &x)
{
    return lower_bound(all(a), x) - a.begin();
}

template <class T>
int upper_bound_index(const vector<T> &a, const T &x)
{
    return upper_bound(all(a), x) - a.begin();
}

template <class F>
long long binary_search_ll(long long ok, long long ng, F f)
{
    while (abs(ok - ng) > 1)
    {
        long long mid = (ok + ng) / 2;
        if (f(mid))
            ok = mid;
        else
            ng = mid;
    }
    return ok;
}

template <class F>
double binary_search_double(double ok, double ng, F f, int iter = 100)
{
    rep(_, iter)
    {
        double mid = (ok + ng) / 2;
        if (f(mid))
            ok = mid;
        else
            ng = mid;
    }
    return ok;
}

void Yes(bool x = true){cout << (x ? "Yes" : "No") << '\n';}

void No(bool x = true){cout << (x ? "No" : "Yes") << '\n';}

ll mod_pow(ll a, ll n, ll mod){
    ll r = 1;
    while (n){
        if (n & 1)
            r = (i128)r * a % mod;
        a = (i128)a * a % mod;
        n >>= 1;
    }
    return r;
}

ll mod_inv(ll a, ll mod){
    return mod_pow(a, mod - 2, mod);
}

ll extgcd(ll a, ll b, ll &x, ll &y){
    if (b == 0){
        x = 1;
        y = 0;
        return a;
    }
    ll x2, y2;
    ll g = extgcd(b, a % b, x2, y2);
    x = y2;
    y = x2 - (a / b) * y2;
    return g;
}

ll mod_inv_extgcd(ll a, ll mod){
    ll x, y;
    extgcd(a, mod, x, y);
    x %= mod;
    if (x < 0)
        x += mod;
    return x;
}

// オイラーのφ関数
// https://ei1333.github.io/luzhiled/snippets/math/euler-phi.html
ll euler_phi(ll n){
    ll ret = n;
    for (ll i=2; i*i <= n; i++){
        if (n % i == 0){
            ret -= ret / i;
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) ret -= ret / n;
    return ret;
}

// 素因数分解
vector<pair<ll, int>> prime_factorization(ll n){
    vector<pair<ll, int>> res;
    for (ll p = 2; p * p <= n; p += (p == 2 ? 1 : 2)){
        if (n % p) continue;
        int cnt = 0;
        while (n % p == 0){
            n /= p;
            cnt++;
        }
        res.push_back({p, cnt});
    }
    if (n > 1)
        res.push_back({n, 1});
    return res;
}

// 約数全列挙
vector<ll> divisors(ll n)
{
    vector<ll> res;
    for (ll i = 1; i * i <= n; i++)
    {
        if (n % i)
            continue;
        res.push_back(i);
        if (i * i != n)
            res.push_back(n / i);
    }
    sort(all(res));
    return res;
}

// 素数判定
bool is_prime(ll n)
{
    if (n < 2)
        return false;
    if (n % 2 == 0)
        return n == 2;
    for (ll i = 3; i * i <= n; i += 2)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

u128 floor_sum(u128 n, u128 m, u128 a, u128 b)
{
    u128 ans = 0;
    while (true)
    {
        if (a >= m)
        {
            ans += n * (n - 1) / 2 * (a / m);
            a %= m;
        }
        if (b >= m)
        {
            ans += n * (b / m);
            b %= m;
        }
        u128 y = a * n + b;
        if (y < m)
            break;
        n = y / m;
        b = y % m;
        swap(m, a);
    }
    return ans;
}

// 最大公約数
ll gcd(ll a, ll b)
{
    if (a % b == 0)
        return b;
    else
        return gcd(b, a % b);
}

// 最大公約数 列番
ll gcd(vector<ll> &a)
{
    int n = a.size();
    for (int i = n - 2; i >= 0; i--)
        a[i] = gcd(a[i], a[i + 1]);
    return a.front();
}

// 最小公倍数
ll lcm(ll a, ll b)
{
    return a / gcd(a, b) * b;
}

ll lcm(vector<ll> &a)
{
    int n = a.size();
    if (n == 2)
        return lcm(a[0], a[1]);
    else
    {
        a[n - 2] = lcm(a[n - 2], a[n - 1]);
        a.pop_back();
        return lcm(a);
    }
}

template <class T>
struct FenwickTree
{
    int n;
    vector<T> data;

    FenwickTree(int n = 0) : n(n), data(n + 1, T()) {}

    void add(int p, T x)
    {
        assert(0 <= p && p < n);
        for (++p; p <= n; p += p & -p)
            data[p] += x;
    }

    T sum(int r) const
    {
        assert(0 <= r && r <= n);
        T res = T();
        for (; r > 0; r -= r & -r)
            res += data[r];
        return res;
    }

    T sum(int l, int r) const
    {
        return sum(r) - sum(l);
    }
};

template <class S, S (*op)(S, S), S (*e)()>
struct SegTree
{
    int _n, size, log;
    vector<S> d;

    SegTree(int n = 0)
    {
        init(n);
    }

    SegTree(const vector<S> &v)
    {
        init((int)v.size());
        for (int i = 0; i < (int)v.size(); i++)
            d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--)
            update(i);
    }

    void init(int n)
    {
        _n = n;
        size = 1;
        log = 0;
        while (size < n)
        {
            size <<= 1;
            log++;
        }
        d.assign(2 * size, e());
    }

    void update(int k)
    {
        d[k] = op(d[2 * k], d[2 * k + 1]);
    }

    void set(int p, S x)
    {
        assert(0 <= p && p < _n);
        d[p + size] = x;
        for (int i = 1; i <= log; i++)
            update((p + size) >> i);
    }

    S get(int p) const
    {
        assert(0 <= p && p < _n);
        return d[p + size];
    }

    S prod(int l, int r) const
    {
        assert(0 <= l && l <= r && r <= _n);
        S sml = e(), smr = e();
        l += size;
        r += size;
        while (l < r)
        {
            if (l & 1)
                sml = op(sml, d[l++]);
            if (r & 1)
                smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() const
    {
        return d[1];
    }

    template <class F>
    int max_right(int l, F f) const
    {
        assert(0 <= l && l <= _n);
        assert(f(e()));
        if (l == _n)
            return _n;
        l += size;
        S sm = e();
        do
        {
            while (!(l & 1))
                l >>= 1;
            if (!f(op(sm, d[l])))
            {
                while (l < size)
                {
                    l *= 2;
                    if (f(op(sm, d[l])))
                    {
                        sm = op(sm, d[l]);
                        l++;
                    }
                }
                return l - size;
            }
            sm = op(sm, d[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    template <class F>
    int min_left(int r, F f) const
    {
        assert(0 <= r && r <= _n);
        assert(f(e()));
        if (r == 0)
            return 0;
        r += size;
        S sm = e();
        do
        {
            --r;
            while (r > 1 && (r & 1))
                r >>= 1;
            if (!f(op(d[r], sm)))
            {
                while (r < size)
                {
                    r = r * 2 + 1;
                    if (f(op(d[r], sm)))
                    {
                        sm = op(d[r], sm);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            sm = op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }
};

struct DSU
{
    vector<int> parent_or_size;

    DSU(int n = 0) : parent_or_size(n, -1) {}

    int merge(int a, int b)
    {
        assert(0 <= a && a < (int)parent_or_size.size());
        assert(0 <= b && b < (int)parent_or_size.size());
        a = leader(a);
        b = leader(b);
        if (a == b)
            return a;
        if (-parent_or_size[a] < -parent_or_size[b])
            swap(a, b);
        parent_or_size[a] += parent_or_size[b];
        parent_or_size[b] = a;
        return a;
    }

    bool same(int a, int b)
    {
        return leader(a) == leader(b);
    }

    int leader(int a)
    {
        assert(0 <= a && a < (int)parent_or_size.size());
        if (parent_or_size[a] < 0)
            return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }

    int size(int a)
    {
        return -parent_or_size[leader(a)];
    }

    vector<vector<int>> groups()
    {
        int n = parent_or_size.size();
        vector<int> leader_buf(n), group_size(n);
        rep(i, n)
        {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        vector<vector<int>> result(n);
        rep(i, n) result[leader_buf[i]].push_back(i);
        result.erase(
            remove_if(all(result), [](const vector<int> &v)
                      { return v.empty(); }),
            result.end());
        return result;
    }
};

vector<int> bfs(const Graph &g, int s)
{
    vector<int> dist(g.size(), -1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        for (int to : g[v])
        {
            if (dist[to] != -1)
                continue;
            dist[to] = dist[v] + 1;
            q.push(to);
        }
    }
    return dist;
}

vector<ll> dijkstra(const vector<vector<pair<int, ll>>> &g, int s)
{
    vector<ll> dist(g.size(), LINF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty())
    {
        pair<ll, int> current = pq.top();
        pq.pop();
        ll d = current.first;
        int v = current.second;
        if (d != dist[v])
            continue;
        for (const pair<int, ll> &edge : g[v])
        {
            int to = edge.first;
            ll c = edge.second;
            if (chmin(dist[to], d + c))
            {
                pq.push({dist[to], to});
            }
        }
    }
    return dist;
}

vector<int> bfs01(const vector<vector<pair<int, int>>> &g, int s)
{
    vector<int> dist(g.size(), INF);
    deque<int> q;
    dist[s] = 0;
    q.push_front(s);
    while (!q.empty())
    {
        int v = q.front();
        q.pop_front();
        for (const pair<int, int> &edge : g[v])
        {
            int to = edge.first;
            int c = edge.second;
            if (dist[to] <= dist[v] + c)
                continue;
            dist[to] = dist[v] + c;
            if (c == 0)
                q.push_front(to);
            else
                q.push_back(to);
        }
    }
    return dist;
}

vector<int> topological_sort(const Graph &g)
{
    int n = g.size();
    vector<int> indeg(n);
    for (auto &v : g)
        for (int to : v)
            indeg[to]++;
    queue<int> q;
    rep(i, n) if (indeg[i] == 0) q.push(i);
    vector<int> res;
    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        res.push_back(v);
        for (int to : g[v])
        {
            if (--indeg[to] == 0)
                q.push(to);
        }
    }
    return res;
}

template <class T>
struct PrefixSum2D
{
    int h, w;
    vector<vector<T>> s;

    PrefixSum2D(const vector<vector<T>> &a)
    {
        h = a.size();
        w = a[0].size();
        s.assign(h + 1, vector<T>(w + 1));
        rep(i, h) rep(j, w)
            s[i + 1][j + 1] = a[i][j] + s[i][j + 1] + s[i + 1][j] - s[i][j];
    }

    T query(int x1, int y1, int x2, int y2) const
    {
        return s[x2][y2] - s[x1][y2] - s[x2][y1] + s[x1][y1];
    }
};

template <class T>
struct LazySegTree
{
    int n, size, log;
    vector<T> data, lazy;
    function<T(T, T)> op;
    function<T(T, T)> mapping;
    function<T(T, T)> composition;
    T e, id;

    LazySegTree(
        int n,
        T e,
        T id,
        function<T(T, T)> op,
        function<T(T, T)> mapping,
        function<T(T, T)> composition) : e(e), id(id), op(op), mapping(mapping), composition(composition)
    {
        size = 1;
        log = 0;
        while (size < n)
        {
            size <<= 1;
            log++;
        }
        data.assign(2 * size, e);
        lazy.assign(size, id);
        this->n = n;
    }

    void update(int k)
    {
        data[k] = op(data[2 * k], data[2 * k + 1]);
    }

    void all_apply(int k, T f)
    {
        data[k] = mapping(f, data[k]);
        if (k < size)
            lazy[k] = composition(f, lazy[k]);
    }

    void push(int k)
    {
        if (lazy[k] != id)
        {
            all_apply(2 * k, lazy[k]);
            all_apply(2 * k + 1, lazy[k]);
            lazy[k] = id;
        }
    }

    void set(int p, T x)
    {
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        data[p] = x;
        for (int i = 1; i <= log; i++)
            update(p >> i);
    }

    T get(int p)
    {
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        return data[p];
    }

    T prod(int l, int r)
    {
        if (l == r)
            return e;
        l += size;
        r += size;
        for (int i = log; i >= 1; i--)
        {
            if (((l >> i) << i) != l)
                push(l >> i);
            if (((r >> i) << i) != r)
                push((r - 1) >> i);
        }
        T sml = e, smr = e;
        while (l < r)
        {
            if (l & 1)
                sml = op(sml, data[l++]);
            if (r & 1)
                smr = op(data[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    T all_prod()
    {
        return data[1];
    }

    void apply(int p, T f)
    {
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        data[p] = mapping(f, data[p]);
        for (int i = 1; i <= log; i++)
            update(p >> i);
    }

    void apply(int l, int r, T f)
    {
        if (l == r)
            return;
        l += size;
        r += size;
        for (int i = log; i >= 1; i--)
        {
            if (((l >> i) << i) != l)
                push(l >> i);
            if (((r >> i) << i) != r)
                push((r - 1) >> i);
        }
        int l2 = l, r2 = r;
        while (l < r)
        {
            if (l & 1)
                all_apply(l++, f);
            if (r & 1)
                all_apply(--r, f);
            l >>= 1;
            r >>= 1;
        }
        l = l2;
        r = r2;
        for (int i = 1; i <= log; i++)
        {
            if (((l >> i) << i) != l)
                update(l >> i);
            if (((r >> i) << i) != r)
                update((r - 1) >> i);
        }
    }
};

template <int mod>
struct ModInt
{
    int v;

    ModInt(long long x = 0)
    {
        x %= mod;
        if (x < 0)
            x += mod;
        v = x;
    }

    ModInt &operator+=(const ModInt &x)
    {
        v += x.v;
        if (v >= mod)
            v -= mod;
        return *this;
    }

    ModInt &operator-=(const ModInt &x)
    {
        v -= x.v;
        if (v < 0)
            v += mod;
        return *this;
    }

    ModInt &operator*=(const ModInt &x)
    {
        v = (long long)v * x.v % mod;
        return *this;
    }

    ModInt &operator/=(const ModInt &x)
    {
        return *this *= x.pow(mod - 2);
    }

    ModInt operator+(const ModInt &x) const
    {
        return ModInt(*this) += x;
    }

    ModInt operator-(const ModInt &x) const
    {
        return ModInt(*this) -= x;
    }

    ModInt operator*(const ModInt &x) const
    {
        return ModInt(*this) *= x;
    }

    ModInt operator/(const ModInt &x) const
    {
        return ModInt(*this) /= x;
    }

    ModInt operator-() const
    {
        return ModInt(-v);
    }

    bool operator==(const ModInt &x) const
    {
        return v == x.v;
    }

    bool operator!=(const ModInt &x) const
    {
        return v != x.v;
    }

    ModInt pow(long long n) const
    {
        ModInt a = *this, r = 1;
        while (n)
        {
            if (n & 1)
                r *= a;
            a *= a;
            n >>= 1;
        }
        return r;
    }
};

using mint = ModInt<MOD>;
using mint1 = ModInt<MOD1>;

template <class Mint>
struct Comb
{
    vector<Mint> fact, ifact;

    Comb(int n = 0)
    {
        init(n);
    }

    void init(int n)
    {
        fact.resize(n + 1);
        ifact.resize(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; i++)
            fact[i] = fact[i - 1] * i;
        ifact[n] = Mint(1) / fact[n];
        // ifact[n]=fact[n].pow(MOD-2);
        for (int i = n; i >= 1; i--)
            ifact[i - 1] = ifact[i] * i;
    }

    Mint C(int n, int r) const
    {
        if (r < 0 || r > n)
            return 0;
        return fact[n] * ifact[r] * ifact[n - r];
    }

    Mint P(int n, int r) const
    {
        if (r < 0 || r > n)
            return 0;
        return fact[n] * ifact[n - r];
    }
};

vector<int> sieve(int n)
{
    vector<bool> prime(n + 1, true);
    vector<int> res;
    if (n >= 0)
        prime[0] = false;
    if (n >= 1)
        prime[1] = false;
    for (int i = 2; i <= n; i++)
    {
        if (!prime[i])
            continue;
        res.push_back(i);
        if ((ll)i * i <= n)
        {
            for (int j = i * i; j <= n; j += i)
                prime[j] = false;
        }
    }
    return res;
}

struct LCA
{
    int n, log;
    vector<vector<int>> up;
    vector<int> depth;

    LCA(const Graph &g, int root = 0)
    {
        n = g.size();
        log = 1;
        while ((1 << log) <= n)
            log++;
        up.assign(log, vector<int>(n));
        depth.assign(n, -1);

        queue<int> q;
        depth[root] = 0;
        up[0][root] = root;
        q.push(root);

        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            for (int to : g[v])
            {
                if (depth[to] != -1)
                    continue;
                depth[to] = depth[v] + 1;
                up[0][to] = v;
                q.push(to);
            }
        }

        for (int k = 1; k < log; k++)
        {
            rep(v, n) up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }

    int jump(int v, int k) const
    {
        rep(i, log)
        {
            if (k >> i & 1)
                v = up[i][v];
        }
        return v;
    }

    int lca(int a, int b) const
    {
        if (depth[a] < depth[b])
            swap(a, b);
        a = jump(a, depth[a] - depth[b]);
        if (a == b)
            return a;
        for (int k = log - 1; k >= 0; k--)
        {
            if (up[k][a] != up[k][b])
            {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return up[0][a];
    }

    int dist(int a, int b) const
    {
        int c = lca(a, b);
        return depth[a] + depth[b] - 2 * depth[c];
    }
};

struct SCC
{
    int n;
    vector<vector<int>> g, rg;
    vector<int> used, order, comp;

    SCC(int n) : n(n), g(n), rg(n), used(n), comp(n, -1) {}

    void add_edge(int from, int to)
    {
        g[from].push_back(to);
        rg[to].push_back(from);
    }

    void dfs1(int v)
    {
        used[v] = 1;
        for (int to : g[v])
            if (!used[to])
                dfs1(to);
        order.push_back(v);
    }

    void dfs2(int v, int c)
    {
        comp[v] = c;
        for (int to : rg[v])
            if (comp[to] == -1)
                dfs2(to, c);
    }

    int build()
    {
        fill(all(used), 0);
        order.clear();

        rep(v, n) if (!used[v]) dfs1(v);

        reverse(all(order));
        int cnt = 0;

        for (int v : order)
        {
            if (comp[v] != -1)
                continue;
            dfs2(v, cnt++);
        }

        return cnt;
    }
};

struct TwoSAT
{
    int n;
    SCC scc;

    TwoSAT(int n) : n(n), scc(2 * n) {}

    int id(int x, bool value)
    {
        return 2 * x + (value ? 0 : 1);
    }

    void add_clause(int x, bool xv, int y, bool yv)
    {
        scc.add_edge(id(x, !xv), id(y, yv));
        scc.add_edge(id(y, !yv), id(x, xv));
    }

    pair<bool, vector<bool>> solve()
    {
        int cnt = scc.build();
        vector<bool> ans(n);

        rep(i, n)
        {
            if (scc.comp[2 * i] == scc.comp[2 * i + 1])
            {
                return {false, {}};
            }
            ans[i] = scc.comp[2 * i] > scc.comp[2 * i + 1];
        }

        return {true, ans};
    }
};

// https://qiita.com/izu_nori/items/17efc243468b1e1bd2b0
template <typename T>
constexpr T powMod(T p, T n, T m)
{
    T res = 1;
    while (n)
    {
        if (n & 1)
            res = (res * p) % m;
        p = (p * p) % m;
        n >>= 1;
    }
    return (res + m) % m;
}

template <typename T>
const int bitLength(T i)
{
    int res = 0;
    while (i)
    {
        i >>= 1;
        res++;
    }
    return res;
}

constexpr ll NTT_MOD = 998244353;
constexpr ll NTT_K = 5;
constexpr ll NTT_M = 25;
constexpr ll NTT_ROOT = 17;

class NTT
{
public:
    vector<ll> ws = vector<ll>(NTT_M + 1);
    vector<ll> iws = vector<ll>(NTT_M + 1);

    NTT()
    {
        for (ll i = 0; i <= NTT_M; i++)
        {
            ws[i] = powMod(NTT_ROOT, 1LL << (NTT_M - i), NTT_MOD);
            iws[i] = powMod(ws[i], NTT_MOD - 2, NTT_MOD);
        }
    }

    void ntt(vector<ll> &A)
    {
        int n = A.size();
        if (n <= 1)
            return;
        assert((n & (n - 1)) == 0);
        assert(n <= (1LL << NTT_M));

        int k = bitLength(n - 1);
        int r = 1 << (k - 1);

        for (int m = k; m > 0; m--)
        {
            for (int l = 0; l < n; l += 2 * r)
            {
                ll wi = 1;
                for (int i = 0; i < r; i++)
                {
                    ll x = A[l + i], y = A[l + i + r];
                    A[l + i] = (x + y) % NTT_MOD;
                    A[l + i + r] = ((x - y + NTT_MOD) % NTT_MOD) * wi % NTT_MOD;
                    wi = wi * ws[m] % NTT_MOD;
                }
            }
            r >>= 1;
        }
    }

    void intt(vector<ll> &A)
    {
        int n = A.size();
        if (n <= 1)
            return;
        assert((n & (n - 1)) == 0);
        assert(n <= (1LL << NTT_M));

        int k = bitLength(n - 1);
        int r = 1;

        for (int m = 1; m <= k; m++)
        {
            for (int l = 0; l < n; l += 2 * r)
            {
                ll wi = 1;
                for (int i = 0; i < r; i++)
                {
                    ll x = A[l + i], y = A[l + i + r] * wi % NTT_MOD;
                    A[l + i] = (x + y) % NTT_MOD;
                    A[l + i + r] = (x - y + NTT_MOD) % NTT_MOD;
                    wi = wi * iws[m] % NTT_MOD;
                }
            }
            r <<= 1;
        }

        ll ni = powMod((ll)n, NTT_MOD - 2, NTT_MOD);
        for (auto &x : A)
            x = x * ni % NTT_MOD;
    }

    vector<ll> polymul(vector<ll> f, vector<ll> g)
    {
        if (f.empty() || g.empty())
            return {};
        int m = (int)f.size() + (int)g.size() - 1;
        int n = 1;
        while (n < m)
            n <<= 1;
        assert(n <= (1LL << NTT_M));

        for (auto &x : f)
            x = (x % NTT_MOD + NTT_MOD) % NTT_MOD;
        for (auto &x : g)
            x = (x % NTT_MOD + NTT_MOD) % NTT_MOD;
        f.resize(n, 0);
        g.resize(n, 0);

        ntt(f);
        ntt(g);
        for (int i = 0; i < n; i++)
            f[i] = f[i] * g[i] % NTT_MOD;
        intt(f);
        f.resize(m);
        return f;
    }
};

/*
template<class T>
struct Matrix{
    int h,w;
    vector<vector<T>> a;

    Matrix(int h,int w,T x=T()):h(h),w(w),a(h,vector<T>(w,x)){}

    static Matrix identity(int n){
        Matrix res(n,n);
        rep(i,n) res.a[i][i]=1;
        return res;
    }

    Matrix operator*(const Matrix& b) const{
        Matrix res(h,b.w);
        rep(i,h) rep(k,w){
            if(a[i][k]==T()) continue;
            rep(j,b.w){
                res.a[i][j]+=a[i][k]*b.a[k][j];
            }
        }
        return res;
    }

    Matrix pow(long long n) const{
        Matrix a=*this;
        Matrix r=identity(h);
        while(n){
            if(n&1) r=r*a;
            a=a*a;
            n>>=1;
        }
        return r;
    }
};
*/

// https://ei1333.github.io/luzhiled/snippets/graph/hungarian.html
template <class T>
using Matrix = v<v<T>>;
template <typename T>
T hungarian(Matrix<T> &A)
{
    const T infty = numeric_limits<T>::max();
    const int N = (int)A.size();
    const int M = (int)A[0].size();
    vector<int> P(M), way(M);
    vector<T> U(N, 0), V(M, 0), minV;
    vector<bool> used;

    for (int i = 1; i < N; i++)
    {
        P[0] = i;
        minV.assign(M, infty);
        used.assign(M, false);
        int j0 = 0;
        while (P[j0] != 0)
        {
            int i0 = P[j0], j1 = 0;
            used[j0] = true;
            T delta = infty;
            for (int j = 1; j < M; j++)
            {
                if (used[j])
                    continue;
                T curr = A[i0][j] - U[i0] - V[j];
                if (curr < minV[j])
                    minV[j] = curr, way[j] = j0;
                if (minV[j] < delta)
                    delta = minV[j], j1 = j;
            }
            for (int j = 0; j < M; j++)
            {
                if (used[j])
                    U[P[j]] += delta, V[j] -= delta;
                else
                    minV[j] -= delta;
            }
            j0 = j1;
        }
        do
        {
            P[j0] = P[way[j0]];
            j0 = way[j0];
        } while (j0 != 0);
    }
    return -V[0];
}

// Mo's Algorithm
// Queries are half-open intervals [l, r).
struct Mo
{
    int n;
    vector<pair<int, int>> lr;
    vector<int> ord;

    Mo(int n) : n(n) {}

    void add_query(int l, int r)
    {
        assert(0 <= l && l <= r && r <= n);
        lr.emplace_back(l, r);
        ord.push_back((int)ord.size());
    }

    template <class AL, class AR, class DL, class DR, class OUT>
    void build(AL add_left, AR add_right,
               DL del_left, DR del_right, OUT out)
    {
        int q = (int)ord.size();
        if (q == 0)
            return;

        int width = max(1, (int)(n / sqrt((double)q)));

        sort(all(ord), [&](int a, int b)
             {
            int x = lr[a].first / width;
            int y = lr[b].first / width;

            if(x != y) return x < y;

            if(lr[a].second != lr[b].second) {
                return (x & 1)
                    ? lr[a].second < lr[b].second
                    : lr[a].second > lr[b].second;
            }

            return a < b; });

        int l = 0, r = 0;

        for (int idx : ord)
        {
            int nl = lr[idx].first;
            int nr = lr[idx].second;

            while (l > nl)
                add_left(--l);
            while (r < nr)
                add_right(r++);
            while (l < nl)
                del_left(l++);
            while (r > nr)
                del_right(--r);

            out(idx);
        }
    }
};

// Li Chao Tree
// Minimum of linear functions on compressed coordinates.
struct Line
{
    ll a, b;

    ll get(ll x) const
    {
        return (ll)((i128)a * x + b);
    }
};

struct LiChaoTree
{
    int n;
    vector<ll> xs;
    vector<Line> dat;
    vector<bool> used;

    LiChaoTree(vector<ll> x)
    {
        xs = move(x);
        sort(all(xs));
        xs.erase(unique(all(xs)), xs.end());

        n = (int)xs.size();

        dat.resize(4 * max(1, n));
        used.assign(4 * max(1, n), false);
    }

    void add_line(Line f, int k, int l, int r)
    {
        if (!used[k])
        {
            dat[k] = f;
            used[k] = true;
            return;
        }

        int m = (l + r) / 2;

        bool lef = f.get(xs[l]) < dat[k].get(xs[l]);
        bool mid = f.get(xs[m]) < dat[k].get(xs[m]);

        if (mid)
            swap(f, dat[k]);

        if (r - l == 1)
            return;

        if (lef != mid)
            add_line(f, 2 * k, l, m);
        else
            add_line(f, 2 * k + 1, m, r);
    }

    void add_line(ll a, ll b)
    {
        assert(n > 0);
        add_line({a, b}, 1, 0, n);
    }

    ll query_idx(int i, int k, int l, int r) const
    {
        ll res = used[k] ? dat[k].get(xs[i]) : LINF;

        if (r - l == 1)
            return res;

        int m = (l + r) / 2;

        if (i < m)
            return min(res, query_idx(i, 2 * k, l, m));
        return min(res, query_idx(i, 2 * k + 1, m, r));
    }

    ll query(ll x) const
    {
        assert(n > 0);

        int i = lower_bound(all(xs), x) - xs.begin();
        assert(i < n && xs[i] == x);

        return query_idx(i, 1, 0, n);
    }
};

// Heavy-Light Decomposition
// path_query callback: f(l, r, reversed)
// Interval is [l, r). reversed=true means reverse order.
struct HLD
{
    int n, timer;
    Graph g;
    vi sz, in, out, head, rev, par, dep, heavy;

    HLD(int n) : n(n), timer(0), g(n), sz(n), in(n), out(n),
                 head(n), rev(n), par(n, -1), dep(n), heavy(n, -1) {}

    void add_edge(int u, int v)
    {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void build(int root = 0)
    {
        timer = 0;

        vi order = {root};

        for (int i = 0; i < (int)order.size(); i++)
        {
            int v = order[i];

            for (int u : g[v])
            {
                if (u == par[v])
                    continue;

                par[u] = v;
                dep[u] = dep[v] + 1;
                order.push_back(u);
            }
        }

        // Calculate subtree sizes and heavy children.
        rrep(i, order.size())
        {
            int v = order[i];

            sz[v] = 1;
            heavy[v] = -1;

            for (int u : g[v])
            {
                if (par[u] != v)
                    continue;

                sz[v] += sz[u];

                if (heavy[v] == -1 || sz[u] > sz[heavy[v]])
                {
                    heavy[v] = u;
                }
            }
        }

        // Heavy-first traversal without recursion.
        vector<pair<int, int>> st;
        st.emplace_back(root, root);

        while (!st.empty())
        {
            auto [start, h] = st.back();
            st.pop_back();

            for (int v = start; v != -1; v = heavy[v])
            {
                head[v] = h;
                in[v] = timer;
                rev[timer++] = v;

                for (int u : g[v])
                {
                    if (par[u] == v && u != heavy[v])
                    {
                        st.emplace_back(u, u);
                    }
                }
            }
        }

        rep(v, n) out[v] = in[v] + sz[v];
    }

    int lca(int u, int v) const
    {
        while (head[u] != head[v])
        {
            if (dep[head[u]] > dep[head[v]])
            {
                u = par[head[u]];
            }
            else
            {
                v = par[head[v]];
            }
        }

        return dep[u] < dep[v] ? u : v;
    }

    // Subtree of v corresponds to [in[v], out[v]).
    pair<int, int> subtree(int v) const
    {
        return {in[v], out[v]};
    }

    // Calls f(l, r, reversed) for each segment on path u -> v.
    template <class F>
    void path_query(int u, int v, F f) const
    {
        vector<tuple<int, int, bool>> left, right;

        while (head[u] != head[v])
        {
            if (dep[head[u]] >= dep[head[v]])
            {
                left.emplace_back(in[head[u]], in[u] + 1, true);
                u = par[head[u]];
            }
            else
            {
                right.emplace_back(in[head[v]], in[v] + 1, false);
                v = par[head[v]];
            }
        }

        if (dep[u] >= dep[v])
        {
            left.emplace_back(in[v], in[u] + 1, true);
        }
        else
        {
            right.emplace_back(in[u], in[v] + 1, false);
        }

        for (auto [l, r, rev] : left)
            f(l, r, rev);

        for (auto it = right.rbegin(); it != right.rend(); ++it)
        {
            auto [l, r, rev] = *it;
            f(l, r, rev);
        }
    }
};

// Min Cost Flow (Primal-Dual)
// Supports negative initial edge costs,
// provided there is no reachable negative-cost cycle.
struct MinCostFlow
{
    struct Edge
    {
        int to, rev;
        ll cap, cost;
    };

    int n;
    vector<vector<Edge>> g;

    MinCostFlow(int n) : n(n), g(n) {}

    void add_edge(int from, int to, ll cap, ll cost)
    {
        Edge f = {to, (int)g[to].size(), cap, cost};
        Edge r = {from, (int)g[from].size(), 0, -cost};

        g[from].push_back(f);
        g[to].push_back(r);
    }

    // Returns {actual_flow, minimum_cost}.
    // Sends at most max_flow units.
    pll min_cost_flow(int s, int t, ll max_flow = LINF)
    {
        vl h(n, LINF), dist(n);
        vi prevv(n), preve(n);

        // Initial potentials by Bellman-Ford.
        h[s] = 0;

        rep(iter, n - 1)
        {
            bool update = false;

            rep(v, n)
            {
                if (h[v] == LINF)
                    continue;

                for (const auto &e : g[v])
                {
                    if (e.cap <= 0)
                        continue;

                    if (chmin(h[e.to], h[v] + e.cost))
                    {
                        update = true;
                    }
                }
            }

            if (!update)
                break;
        }

        rep(v, n)
        {
            if (h[v] == LINF)
                h[v] = 0;
        }

        ll flow = 0;
        ll cost = 0;

        while (flow < max_flow)
        {
            fill(all(dist), LINF);

            priority_queue<pll, vector<pll>, greater<pll>> pq;

            dist[s] = 0;
            pq.push({0, s});

            // Dijkstra with reduced costs.
            while (!pq.empty())
            {
                auto [d, v] = pq.top();
                pq.pop();

                if (d != dist[v])
                    continue;

                rep(i, (int)g[v].size())
                {
                    const auto &e = g[v][i];

                    if (e.cap <= 0)
                        continue;

                    ll nd = d + e.cost + h[v] - h[e.to];

                    if (chmin(dist[e.to], nd))
                    {
                        prevv[e.to] = v;
                        preve[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[t] == LINF)
                break;

            rep(v, n)
            {
                if (dist[v] != LINF)
                    h[v] += dist[v];
            }

            ll add = max_flow - flow;

            for (int v = t; v != s; v = prevv[v])
            {
                add = min(add, g[prevv[v]][preve[v]].cap);
            }

            flow += add;
            cost += add * (h[t] - h[s]);

            for (int v = t; v != s; v = prevv[v])
            {
                Edge &e = g[prevv[v]][preve[v]];

                e.cap -= add;
                g[v][e.rev].cap += add;
            }
        }

        return {flow, cost};
    }
};

pair<vi, vi> manacher(const string &s)
{
    int n = siz(s);
    vi d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; i++)
    {
        int k = (i > r ? 1 : min(d1[l + r - i], r - i + 1));
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
            k++;
        d1[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++)
    {
        int k = (i > r ? 0 : min(d2[l + r - i + 1], r - i + 1));
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            k++;
        d2[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
    return {d1, d2};
}

// std::cout << std::fixed << std::setprecision(2) << d << std::endl;

// https://kmyk.github.io/competitive-programming-library/string/longest_common_prefix.hpp.html
struct LCP
{
    int n;
    vi rk;
    vvi t;
    LCP(const vi &s) : n(siz(s))
    {
        vi sa(n + 1), r(n + 1), nx(n + 1);
        rep(i, n + 1)
        {
            sa[i] = i;
            r[i] = i < n ? s[i] : -1;
        }
        for (int k = 1; k <= n; k <<= 1)
        {
            auto key = [&](int i)
            { return pii(r[i], i + k <= n ? r[i + k] : -1); };
            sort(all(sa), [&](int a, int b)
                 { return key(a) < key(b); });
            nx[sa[0]] = 0;
            reps(i, 1, n + 1) nx[sa[i]] = nx[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
            r.swap(nx);
            if (r[sa[n]] == n)
                break;
        }
        rk = r;
        vi l(n);
        int h = 0;
        rep(i, n)
        {
            int j = sa[rk[i] - 1];
            if (h > 0)
                h--;
            while (j + h < n && i + h < n && s[j + h] == s[i + h])
                h++;
            l[rk[i] - 1] = h;
        }
        t = {l};
        for (int k = 0; (2 << k) <= n; k++)
        {
            vi nw(n);
            rep(i, n) nw[i] = i + (1 << k) < n ? min(t[k][i], t[k][i + (1 << k)]) : t[k][i];
            t.push_back(nw);
        }
    }
    int get(int i, int j) const
    {
        if (i == j) return n - i;
        int l = rk[i], r = rk[j];
        if (l > r)
            swap(l, r);
        int k = 31 - __builtin_clz(r - l);
        return min(t[k][l], t[k][r - (1 << k)]);
    }
};

int main(){
    faster();
    return 0;
}

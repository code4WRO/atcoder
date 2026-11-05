# パソコン甲子園・JOI向け
# C++ アルゴリズム選択・実装ハンドブック

**対象：C++17 / 競技プログラミング**

この資料の目的は、アルゴリズムを暗記することではなく、問題を読んだときに「どのアルゴリズムを選ぶべきか」を判断し、必要な実装をすぐに呼び出せるようにすることである。

---

# 目次

1. 問題を読んでアルゴリズムを選ぶ方法
2. 計算量の早見表
3. 基本処理・配列・探索
4. 数論・組合せ・ModInt
5. データ構造
6. グラフアルゴリズム
7. 木のアルゴリズム
8. 文字列アルゴリズム
9. 幾何アルゴリズム
10. 高度な数学・最適化
11. 動的計画法（DP）総合ガイド
12. 実装上の注意点・競技中のチェックリスト

---

# 1. 問題を読んでアルゴリズムを選ぶ方法

## 1.1 最初に確認すること

問題文を読んだら、いきなりコードを書き始めない。次の順番で整理する。

1. 入力サイズ \(N,M,Q\) はどの程度か。
2. 操作は何回行われるか。
3. 更新とクエリのどちらが多いか。
4. 求めるものは最小値・最大値・総和・個数・到達可能性のどれか。
5. 配列・木・一般グラフ・文字列・平面上の点のどれを扱うか。
6. 値は負になり得るか。
7. 操作の順序は重要か。
8. 答えは一意に決まるか、個数を数えるのか。

## 1.2 制約から計算量を決める

以下は競技中の大まかな目安である。実際の制限時間、定数倍、入力サイズ、実装言語によって変わる。

| 入力規模 | まず検討する計算量 | 主な手法 |
|---:|---|---|
| \(N\leq 10\) | \(O(N!)\) | 順列全探索 |
| \(N\leq 20\) | \(O(2^N N)\) | bit DP、部分集合列挙 |
| \(N\leq 40\) | \(O(2^{N/2})\) | 半分全列挙 |
| \(N\leq 500\) | \(O(N^3)\) | Floyd-Warshall、区間DP |
| \(N\leq 3,000\) | \(O(N^2)\) | 二重ループDP |
| \(N\leq 2\times10^5\) | \(O(N\log N)\) | ソート、Segment Tree、Dijkstra |
| \(N\leq 10^6\) | \(O(N\log N)\) または \(O(N)\) | 累積和、単調スタック、線形DP |
| \(N\) が非常に大きい | \(O(\log N)\) など | 行列累乗、周期性、数学的考察 |

特に、\(N=2\times10^5\) で \(O(N^2)\) は基本的に間に合わないと考える。

## 1.3 問題の特徴から選ぶ早見表

| 問題の特徴・キーワード | 最初に検討するアルゴリズム |
|---|---|
| 区間の総和を何度も求める | 累積和、Fenwick Tree |
| 区間の最小値・最大値を何度も求める | Sparse Table、Segment Tree |
| 要素を更新しながら区間クエリ | Fenwick Tree、Segment Tree |
| 区間をまとめて更新 | Lazy Segment Tree |
| 順序関係・依存関係 | トポロジカルソート、DAG DP |
| グループの併合・連結判定 | DSU |
| 同じ重みの辺で最小コスト接続 | Kruskal |
| 辺の重みがすべて1 | BFS |
| 辺の重みが0または1 | 0-1 BFS |
| 負の辺がない最短路 | Dijkstra |
| 負の辺がある最短路 | Bellman-Ford |
| 全頂点間の最短路 | Floyd-Warshall |
| 最大流・容量制約 | Dinic |
| 流量と費用の両方を最適化 | Min Cost Flow |
| 木の2頂点間の距離・LCA | LCA |
| 木のパス上の区間クエリ | HLD + Segment Tree |
| 強連結成分 | SCC |
| 真偽値の条件を満たす割り当て | 2-SAT |
| 文字列のパターン検索 | KMP、Z-algorithm |
| 回文部分文字列 | Manacher |
| 部分文字列の一致判定 | Rolling Hash |
| 複数パターンの検索 | Aho-Corasick |
| 点を角度順に並べる | 偏角ソート |
| 外側の頂点だけを残す | 凸包 |
| XORの最大値・表現可能性 | XOR基底 |
| 直線群の最小値を求める | Convex Hull Trick、Li Chao Tree |
| 区間の問い合わせをまとめて処理 | Mo's Algorithm |
| 割り当てコストの最小化 | Hungarian Algorithm |
| 多項式の積 | NTT |
| \(N\) 回の遷移を高速化 | 行列累乗 |

---

# 2. 基本処理・配列・探索

## 2.1 累積和（Prefix Sum）

**使う場面**

- 配列の区間和を何度も求める。
- 配列の変更がなく、クエリが多い。
- 部分配列の和を高速に求めたい。

計算量は前処理 \(O(N)\)、区間クエリ \(O(1)\)。

```cpp
vector<ll> s = prefix_sum(A);

// 半開区間 [l, r) の合計
ll ans = s[r] - s[l];
```

累積和では `s[0]=0` とする。これにより、先頭からの区間も同じ式で処理できる。

## 2.2 2次元累積和（PrefixSum2D）

**使う場面**

- グリッドの長方形領域の総和。
- 2次元配列の部分領域を何度も調べる。
- 画像・マス目・地図の領域集計。

```cpp
PrefixSum2D<ll> ps(A);

// [x1, x2) × [y1, y2)
ll ans = ps.query(x1, y1, x2, y2);
```

前処理 \(O(HW)\)、クエリ \(O(1)\)。

## 2.3 座標圧縮（Coordinate Compression）

**使う場面**

- 数値が非常に大きいが、登場する値の種類が少ない。
- Fenwick Treeなどを使いたいが、座標が \(10^9\) など。
- 値の大小関係だけを保てばよい。

```cpp
vector<ll> xs = A;
xs = compress(xs);

int id = lower_bound_index(xs, A[i]);
```

計算量 \(O(N\log N)\)。

圧縮後の値は元の値そのものではない。元の大小関係を保つ順位である。

## 2.4 lower_bound / upper_bound

```cpp
int l = lower_bound_index(A, x);
int r = upper_bound_index(A, x);
```

- `lower_bound`: \(x\) 以上の最初の位置。
- `upper_bound`: \(x\) より大きい最初の位置。

ソート済み配列で使う。二分探索なので \(O(\log N)\)。

## 2.5 二分探索（整数）

**使う場面**

- 条件を満たす最大値・最小値。
- 答えを直接求めるのが難しいが、ある値が可能かどうかは判定できる。
- 「最大何個できるか」「最小いくら必要か」など。

```cpp
ll ans = binary_search_ll(ok, ng, [&](ll x) {
    // x が条件を満たすか
    return check(x);
});
```

`ok` は条件を満たす側、`ng` は満たさない側にする。最大値探索ならこの向きを守る。

計算量は \(O(\log |ok-ng|)\times O(check)\)。

## 2.6 実数二分探索

**使う場面**

- 距離・角度・速度などの実数の答え。
- 許容誤差以内の値を求める。

```cpp
double ans = binary_search_double(ok, ng, [&](double x) {
    return check(x);
}, 100);
```

100回程度の反復で十分なことが多い。比較に `EPS` が必要な問題では、判定関数側で誤差を扱う。

## 2.7 Run Length Encoding（RLE）

**使う場面**

- 同じ文字・値が連続している部分をまとめる。
- 連続区間の個数や長さを調べる。

```cpp
auto r = run_length_encode(A);

for(auto [x, cnt] : r) {
    // 値 x が cnt 個連続
}
```

例：`aaabbcccc` → `(a,3), (b,2), (c,4)`。

## 2.8 尺取り法（Two Pointers）

**使う場面**

- 非負配列の連続部分列の和が \(K\) 以下。
- 条件を満たす最長・最短の連続区間。
- 左端・右端を単調に動かせる。

```cpp
int r = 0;
ll sum = 0;
ll ans = 0;

for(int l = 0; l < N; l++) {
    while(r < N && sum + A[r] <= K) {
        sum += A[r++];
    }

    ans += r - l;

    if(l < r) sum -= A[l];
    else r = l + 1;
}
```

通常 \(O(N)\)。負の値がある場合はこの方法がそのまま使えないことに注意する。

---

# 3. 数論・組合せ・ModInt

## 3.1 高速べき乗（Binary Exponentiation）

**使う場面**

- \(a^n\) を計算する。
- \(a^n\bmod M\) を求める。
- 行列累乗やModIntの内部処理。

```cpp
ll x = mod_pow(a, n, MOD);
```

計算量 \(O(\log n)\)。

通常の `power` は途中で整数オーバーフローする可能性がある。大きな値では `mod_pow` を使う。

## 3.2 ModInt

**使う場面**

- 答えを法 \(M\) で求める。
- 足し算・掛け算が大量に出てくる。
- 組合せ数やDPの通り数を数える。

```cpp
mint a = 10;
mint b = 20;

mint c = (a + b) * (a - b);
cout << c << '\n';
```

`MOD=998244353` や `1000000007` などの素数を使うことが多い。

テンプレートの除算は、フェルマーの小定理を利用している。法が素数であり、分母が0でない場合に使う。

## 3.3 組合せ（Comb）

```cpp
Comb<mint> comb(N);

mint a = comb.C(N, R); // nCr
mint b = comb.P(N, R); // nPr
```

前計算 \(O(N)\)、各クエリ \(O(1)\)。

階乗と逆階乗を使うため、法が素数で、前計算する最大 \(N\) が法未満であることを確認する。

## 3.4 素数判定・エラトステネスの篩

**素数判定**

```cpp
if(is_prime(x)) {
    // x は素数
}
```

単体判定 \(O(\sqrt{x})\)。

**篩**

```cpp
vector<int> ps = sieve(N);
```

\(N\) 以下の素数を列挙する。計算量は \(O(N\log\log N)\)。

多数の整数について素数判定したいなら、個別判定より篩が適している。

## 3.5 素因数分解・約数列挙

```cpp
auto f = prime_factorization(x);

for(auto [p, e] : f) {
    // p^e が素因数
}

auto d = divisors(x);
```

試し割り版の計算量は概ね \(O(\sqrt{x})\)。非常に大きな整数を多数分解する場合は、別途SPFやPollard Rhoなどを検討する。

## 3.6 拡張Euclid・逆元

**使う場面**

- \(ax+by=\gcd(a,b)\) を満たす整数解。
- 法が素数とは限らない逆元。
- 中国剰余定理。

```cpp
ll x, y;
ll g = extgcd(a, b, x, y);
```

逆元：

```cpp
ll inv = mod_inv_extgcd(a, mod);
```

逆元が存在する条件は \(\gcd(a,mod)=1\)。

## 3.7 Eulerのφ関数

\(\phi(n)\) は \(1\) 以上 \(n\) 以下の整数のうち、\(n\) と互いに素なものの個数。

```cpp
ll x = euler_phi(n);
```

Eulerの定理：

\[
a^{\phi(n)}\equiv1\pmod n
\]

ただし \(\gcd(a,n)=1\) が必要。

## 3.8 中国剰余定理（CRT）

**使う場面**

- 複数の余り条件を同時に満たす整数。
- 周期の異なる条件の統合。

```cpp
auto [x, mod] = crt(a, m, b, n);

if(x == -1) {
    // 解なし
} else {
    // x ≡ a (mod m)
    // x ≡ b (mod n)
    // 解は x (mod mod)
}
```

法が互いに素でなくても、整合性があれば解を求められる実装を使う。

## 3.9 floor_sum

**使う場面**

\[
\sum_{i=0}^{n-1}\left\lfloor\frac{ai+b}{m}\right\rfloor
\]

のような床関数の総和を高速に求める。

通常、単純に全項を計算すると \(O(N)\) だが、floor_sumはEuclidの互除法に似た方法で対数的に計算する。

ただし、テンプレートの `u128 floor_sum` は符号なし整数用であり、引数の非負条件に注意する。

## 3.10 NTT（数論変換）

**使う場面**

- 多項式の積。
- 畳み込み。
- DPの遷移を畳み込みで高速化する問題。

```cpp
NTT ntt;

vector<ll> c = ntt.polymul(a, b);
```

計算量は \(O(N\log N)\)。

現在の実装は `998244353` を使い、変換長に上限がある。任意の法でそのまま使えるわけではない。

---

# 4. データ構造

## 4.1 DSU（Union-Find）

**使う場面**

- 頂点同士が連結かどうか。
- グループの統合。
- Kruskal法。
- 動的な連結成分管理（辺の追加のみ）。

```cpp
DSU uf(N);

uf.merge(a, b);

if(uf.same(a, b)) {
    // 同じ連結成分
}

int s = uf.size(a);
```

償却計算量はほぼ \(O(1)\)。

辺の削除が必要な問題には通常のDSUは使えない。Rollback DSUなどを検討する。

## 4.2 Fenwick Tree（BIT）

**使う場面**

- 点更新・区間和。
- 累積頻度。
- 転倒数。
- 座標圧縮と組み合わせた順序統計。

```cpp
FenwickTree<ll> bit(N);

bit.add(i, x);

// [0, r)
ll a = bit.sum(r);

// [l, r)
ll b = bit.sum(l, r);
```

更新・クエリとも \(O(\log N)\)。

基本的なFenwick Treeは加算と減算ができる演算に向いている。

## 4.3 転倒数

**使う場面**

- \(i<j\) かつ \(A_i>A_j\) となる組の数。
- 配列の「どれくらい逆順か」を数える。

```cpp
vector<ll> xs = compress(A);
FenwickTree<ll> bit(xs.size());

ll ans = 0;

for(int i = 0; i < N; i++) {
    int x = lower_bound_index(xs, A[i]);

    ans += bit.sum(x + 1, xs.size());
    bit.add(x, 1);
}
```

計算量 \(O(N\log N)\)。

## 4.4 Segment Tree

**使う場面**

- 点更新と区間クエリ。
- 区間最小値・最大値・総和・GCDなど。
- セグメントごとに状態を結合できる問題。

```cpp
SegTree<ll, op_sum, e_sum> seg(A);

seg.set(i, x);

ll ans = seg.prod(l, r);
ll all_ans = seg.all_prod();
```

演算 `op` は結合則を満たし、`e()` は単位元である必要がある。

計算量は更新・区間クエリとも \(O(\log N)\)。

### max_right / min_left

**使う場面**

- 左端から条件を満たす最大区間を探す。
- 区間和が \(K\) を超えない最大右端を探す。

```cpp
int r = seg.max_right(l, [&](ll x) {
    return x <= K;
});
```

条件関数 `f` は `f(e()) == true` であり、単調性が必要。

## 4.5 Lazy Segment Tree

**使う場面**

- 区間加算・区間和。
- 区間更新・区間最小値。
- 区間全体に同じ変換を適用する問題。

```cpp
seg.apply(l, r, x); // [l, r) に更新
ll ans = seg.prod(l, r);
```

各ノードの値に対する演算 `op`、遅延作用素 `mapping`、作用素の合成 `composition` を正しく定義する。

特に重要なのは、作用素の合成順序である。

例えば区間加算・区間和なら、ノードに `(sum, len)` を持たせ、

\[
mapping(x,(sum,len))=(sum+x\cdot len,len)
\]

とする。

現在の `main(7).cpp` のLazySegTreeはデータと作用素を同じ型で扱う簡易版である。異なる型を使う汎用版への置き換えが必要な場合がある。

## 4.6 Sparse Table

**使う場面**

- 配列の更新がない。
- 区間最小値・最大値・GCDなど。
- クエリ回数が多い。

前処理 \(O(N\log N)\)、クエリ \(O(1)\)。

```cpp
SparseTable<int, decltype(op_min)> st(A, op_min);

int ans = st.query(l, r);
```

重複する区間を結合できる冪等演算（min、max、gcdなど）で使う。区間和には通常使わない。

## 4.7 Mo's Algorithm

**使う場面**

- 静的配列への区間クエリが大量にある。
- 区間を少し伸ばす・縮める処理が高速。
- Segment Treeで直接処理しにくい区間情報。

例：区間内の異なる値の個数。

```cpp
Mo mo(N);

rep(i, Q) {
    int l, r;
    cin >> l >> r;
    mo.add_query(l, r);
}

vector<int> freq(MAX_A + 1);
int distinct = 0;
vector<int> ans(Q);

auto add = [&](int i) {
    if(freq[A[i]]++ == 0) distinct++;
};

auto del = [&](int i) {
    if(--freq[A[i]] == 0) distinct--;
};

auto out = [&](int idx) {
    ans[idx] = distinct;
};

mo.build(add, add, del, del, out);
```

通常のMoは配列の更新を扱わない。更新付きなら時間軸も管理するMoを使う。

## 4.8 Li Chao Tree

**使う場面**

- 多数の一次関数 \(y=ax+b\) の最小値・最大値。
- DPの遷移が直線の最小値・最大値になる。
- Convex Hull Trickを使いたいが、傾きが単調でない。

```cpp
LiChaoTree cht(xs); // クエリで使うxを事前登録

cht.add_line(a, b);

ll ans = cht.query(x);
```

座標圧縮版では、クエリする \(x\) を最初にすべて登録する。直線の評価値が `long long` に収まるか確認する。

---

# 5. グラフアルゴリズム

## 5.1 BFS

**使う場面**

- 重みなしグラフの最短距離。
- 最短手数。
- グリッド上の移動回数。

```cpp
Graph g(N);

g[u].push_back(v);
g[v].push_back(u);

vector<int> dist = bfs(g, s);
```

計算量 \(O(N+M)\)。

## 5.2 0-1 BFS

**使う場面**

辺の重みが0または1のみ。

```cpp
vector<vector<pair<int,int>>> g(N);

// {移動先, コスト}
g[u].push_back({v, w});

vector<int> dist = bfs01(g, s);
```

計算量 \(O(N+M)\)。

## 5.3 Dijkstra

**使う場面**

- 辺の重みが非負。
- 1始点から全頂点への最短路。
- 重み付きグラフ。

```cpp
vector<vector<pair<int,ll>>> g(N);

g[u].push_back({v, cost});

vector<ll> dist = dijkstra(g, s);
```

計算量 \(O((N+M)\log N)\)。

負の重みが1本でもある場合はDijkstraを使わない。

## 5.4 Bellman-Ford

**使う場面**

- 負の辺がある。
- 負閉路の存在を調べたい。
- 頂点数が比較的小さい。

```cpp
vector<tuple<int,int,ll>> edges;

edges.push_back({u, v, w});

vector<ll> dist = bellman_ford(N, edges, s);
```

計算量 \(O(NM)\)。

負閉路がある場合の返却値の扱いは、実装ごとの仕様を確認する。

## 5.5 Floyd-Warshall

**使う場面**

- 全頂点間の最短路。
- 頂点数が小さい。
- 中継点を順に考えられる問題。

```cpp
vector<vector<ll>> d(N, vector<ll>(N, LINF));

rep(i, N) d[i][i] = 0;

// 辺を初期化
auto dist = floyd_warshall(d);
```

計算量 \(O(N^3)\)。

## 5.6 トポロジカルソート

**使う場面**

- 有向非巡回グラフ（DAG）。
- 依存関係・先に処理すべき順番。
- DAG上のDP。

```cpp
vector<int> order = topological_sort(g);

if((int)order.size() != N) {
    // 閉路がある
}
```

計算量 \(O(N+M)\)。

## 5.7 Kruskal法（最小全域木）

**使う場面**

- 全頂点を連結にしたい。
- 辺の重みの合計を最小にしたい。
- 無向グラフ。

```cpp
vector<Edge> edges;

edges.push_back({u, v, w});

ll ans = kruskal(N, edges);
```

計算量 \(O(M\log M)\)。

## 5.8 SCC（強連結成分分解）

**使う場面**

- 有向グラフで相互に到達可能な頂点の集合。
- 有向グラフの構造を縮約したい。
- 2-SATの内部処理。

```cpp
SCC scc(N);

scc.add_edge(u, v);

int cnt = scc.build();

int group = scc.comp[v];
```

Kosaraju法の計算量は \(O(N+M)\)。

現在の実装は再帰DFSを使うため、非常に大きなグラフではスタックに注意する。

## 5.9 2-SAT

**使う場面**

- 各変数がTrue/Falseの2択。
- 「AまたはB」の条件が複数ある。
- 制約を満たす真偽値の割り当てが存在するか。

```cpp
TwoSAT sat(N);

// (x == true) OR (y == false)
sat.add_clause(x, true, y, false);

auto [ok, ans] = sat.solve();

if(ok) {
    // ans[i] が変数 i の値
}
```

計算量 \(O(N+M)\)。

## 5.10 Dinic（最大流）

**使う場面**

- 辺ごとに容量がある。
- 始点から終点へ流せる最大量。
- 二部マッチングを最大流に変換できる問題。

```cpp
Dinic mf(N);

mf.add_edge(u, v, capacity);

ll ans = mf.flow(s, t);
```

実装の計算量は一般に \(O(V^2E)\) が目安。グラフの構造によってはより高速になる。

## 5.11 Min Cost Flow（最小費用流）

**使う場面**

- 流量を確保したい。
- そのときの費用の合計を最小化したい。
- 割り当て・輸送・マッチングの費用最小化。

```cpp
MinCostFlow mcf(N);

mcf.add_edge(u, v, capacity, cost);

auto [flow, cost] = mcf.min_cost_flow(s, t, required_flow);
```

最大流だけならDinic、流量と費用の両方を扱うならMin Cost Flowを検討する。

初期の負コスト辺や負閉路を扱えるかは、採用した実装の前提条件を確認する。

## 5.12 Hungarian Algorithm

**使う場面**

- 人と仕事の割り当て。
- 各行から1つ、各列から1つ選ぶ。
- 選択コストの合計を最小化する。

```cpp
Matrix<ll> cost(n + 1, vector<ll>(m + 1));

rep(i, n) rep(j, m) {
    cost[i + 1][j + 1] = C[i][j];
}

ll ans = hungarian(cost);
```

現在の実装は0行・0列をダミーとして使う1-indexed形式である。基本的に行数が列数以下となるようにする。

---

# 6. 木のアルゴリズム

## 6.1 LCA（Lowest Common Ancestor）

**使う場面**

- 木の2頂点の最小共通祖先。
- 2頂点間の距離。
- 根からの深さを利用する問題。

```cpp
LCA lca(g, root);

int p = lca.lca(u, v);
int d = lca.dist(u, v);
```

前処理 \(O(N\log N)\)、クエリ \(O(\log N)\)。

## 6.2 HLD（Heavy-Light Decomposition）

**使う場面**

- 木のパス上の総和・最小値・最大値。
- 木の頂点値を更新しながらパスクエリ。
- 木上の処理をSegment Treeに変換したい。

```cpp
HLD hld(N);

hld.add_edge(u, v);

hld.build(root);

int p = hld.lca(u, v);

hld.path_query(u, v, [&](int l, int r, bool reversed) {
    // 区間 [l, r) をSegment Treeで処理
});
```

パスを \(O(\log N)\) 個の区間に分解できる。それぞれの区間処理にSegment Treeを使えば、一般に1回のパスクエリは \(O(\log^2 N)\)。

`reversed` はパス方向の順序を保持したいときに使う。

## 6.3 木のDP

**使う場面**

- 各頂点の子の状態から親の状態を決める。
- 木の独立集合・部分木のサイズ・最大重みなど。

典型例は第11章で説明する。

## 6.4 全方位木DP（Rerooting DP）

**使う場面**

- 各頂点を根とした答えをすべて求める。
- 「頂点 \(v\) から最も遠い頂点までの距離」など。
- 1回の木DPでは各頂点を根にした答えが得られない。

部分木から上方向へ情報を伝えるだけでなく、親側の情報も子へ伝える。

実装では、子から親への `merge` と、親から子へ渡す `add_root` のような操作を設計する。

---

# 7. 文字列アルゴリズム

## 7.1 Z-algorithm

**使う場面**

- 文字列の各位置から始まる接頭辞との最長一致長。
- パターン検索。
- 周期性・文字列の繰り返し構造。

```cpp
vector<int> z = z_algorithm(s);

// z[i] = s[i...] と s の共通接頭辞の長さ
```

計算量 \(O(N)\)。

## 7.2 KMP（Prefix Function）

**使う場面**

- 文字列 \(T\) が \(S\) のどこに現れるか。
- 同じパターンを何度も検索。
- 文字列の周期や最小周期。

```cpp
vector<int> pos = kmp_search(S, T);
```

計算量 \(O(|S|+|T|)\)。

## 7.3 Manacher

**使う場面**

- 回文部分文字列。
- 各中心から広がる最大回文長。
- 最長回文部分文字列。

```cpp
vector<int> p = manacher(s);
```

計算量 \(O(N)\)。

返される配列は区切り文字を挿入した文字列上の半径なので、元の文字列上の長さに変換するときは実装の定義を確認する。

## 7.4 Rolling Hash

**使う場面**

- 部分文字列同士が一致するか。
- 長い文字列の部分一致。
- 二分探索と組み合わせた最長共通部分文字列。

```cpp
RollingHash rh(s);

bool same = rh.get(l1, r1) == rh.get(l2, r2);
```

前処理 \(O(N)\)、各部分文字列のハッシュ取得 \(O(1)\)。

ハッシュ衝突の可能性があるため、厳密な一致保証が必要な問題では別の方法を検討する。

## 7.5 Trie

**使う場面**

- 文字列の集合を管理。
- 共通接頭辞。
- prefix検索。
- 辞書的な検索。

```cpp
Trie trie;

trie.insert("apple");

bool ok = trie.contains("apple");
```

英小文字26種類を前提とした実装である場合、文字種に注意する。

## 7.6 Suffix Array / LCP

**使う場面**

- 文字列の全suffixを辞書順に並べる。
- 最長共通部分接頭辞。
- 異なる部分文字列の個数。
- 部分文字列の順序統計。

```cpp
vector<int> sa = suffix_array(s);
vector<int> lcp = lcp_array(s, sa);
```

倍増法では概ね \(O(N\log^2 N)\)。より高速な構築法もある。

## 7.7 Aho-Corasick

**使う場面**

- 複数のパターン文字列を同時検索。
- 辞書に登録した文字列が文章中に何回現れるか。
- キーワード検索。

```cpp
AhoCorasick ac;

ac.add("aba", 0);
ac.add("ba", 1);

ac.build();

auto result = ac.match(text);
```

登録したパターンをTrieにまとめ、失敗リンクで複数パターンをまとめて検索する。

---

# 8. 幾何アルゴリズム

幾何では、内積・外積・角度・距離を正確に扱うことが基本となる。

## 8.1 内積・外積

\[
a\cdot b=a_xb_x+a_yb_y
\]

\[
a\times b=a_xb_y-a_yb_x
\]

- 内積：角度、射影、垂直判定。
- 外積：回転方向、面積、交差判定。

```cpp
ld d = dot(a, b);
ld c = cross(a, b);
```

## 8.2 CCW

**使う場面**

- 3点の回転方向。
- 点が線分の左・右・上にあるか。
- 線分交差判定・凸包。

```cpp
int dir = ccw(a, b, c);
```

一般的な戻り値の意味：

- `1`: 左回り
- `-1`: 右回り
- `2`: 線分ABの後ろ側
- `-2`: 線分ABの前方
- `0`: 線分上

## 8.3 偏角ソート

**使う場面**

- 原点から見た角度順に点を並べたい。
- ベクトルを反時計回りに並べる。
- 幾何・回転・角度に関する問題。

```cpp
polar_sort(points);
```

`atan2` を使わず、半平面と外積で比較するため、角度計算の誤差を減らせる。

同じ方向のベクトルをどう扱うかは問題に応じて決める。

## 8.4 線分交差判定

```cpp
bool ok = segments_intersect(a, b, c, d);
```

**使う場面**

- 2本の線分が交差するか。
- 多角形の辺が交差するか。
- 図形の接触・重なり判定。

端点接触や一直線上の重なりも含めるかは、採用実装の仕様を確認する。

## 8.5 多角形の面積

```cpp
ld area = polygon_area(p);
```

頂点を順番に並べた多角形の面積を、靴紐公式で求める。

\[
S=\frac12\left|\sum_i
(x_i y_{i+1}-y_i x_{i+1})\right|
\]

計算量 \(O(N)\)。

## 8.6 凸包（Convex Hull）

**使う場面**

- すべての点を含む最小の凸多角形。
- 外側の点だけを取り出す。
- 凸多角形の面積や直径を求める前処理。

```cpp
vector<Point> hull = convex_hull(points);
```

Monotone Chain法は \(O(N\log N)\)。

同一直線上の点を残すかどうかで実装が変わる。

---

# 9. 高度な数学・最適化

## 9.1 XOR基底

**使う場面**

- 配列の要素をXORして作れる値。
- XORの最大値。
- XORで表現可能か。
- XORの独立な要素数。

```cpp
XorBasis basis;

for(ll x : A) basis.insert(x);

ull mx = basis.max_xor();
bool ok = basis.contains(target);
```

64bit整数のXORを扱う。通常の線形代数の加算をXORに置き換えたものと考えられる。

## 9.2 Li Chao Tree / Convex Hull Trick

DPの形が

\[
dp[i]=\min_j(a_jx_i+b_j)
\]

なら、直線群の最小値を求める問題に変換できる。

- 傾きが単調：単調Convex Hull Trick
- 傾きが単調でない：Li Chao Tree
- クエリ座標が既知：座標圧縮Li Chao Tree

## 9.3 行列累乗

**使う場面**

- 線形漸化式。
- 状態数が少なく、遷移を \(N\) 回繰り返す。
- フィボナッチ数列の巨大な項。

```cpp
Matrix<mint> A = ...;

Matrix<mint> B = A.pow(K);
```

行列の次元を \(D\) とすると、通常の行列積では \(O(D^3\log K)\)。

## 9.4 Hungarian Algorithm

割り当て問題を解く。二部グラフの重み付きマッチングを行列形式で扱う。

頂点数が大きく、辺が疎な場合はMin Cost Flowへの変換も検討する。

## 9.5 NTT

多項式積や畳み込みを高速化する。係数が `998244353` などの適切な法で扱えるかを確認する。

---

# 10. 動的計画法（DP）総合ガイド

DPは「状態」「遷移」「初期値」「答え」の4つを決めてから実装する。

## 10.1 DPを設計する手順

1. 何を決めれば、それ以前の情報を捨てられるか考える。
2. その情報を状態 `dp[...]` にする。
3. 最後の操作・選択を考えて遷移を作る。
4. 何も選んでいない状態など、初期値を決める。
5. 状態を計算する順序を決める。
6. 最終的にどの状態が答えかを決める。

DPの添字が増えるほど状態数が増える。必要な情報だけを保持することが重要。

## 10.2 1次元DP

**使う場面**

- \(i\) 番目まで処理したときの最適値。
- 直前の状態だけが必要。
- 数列の分割・最小コストなど。

```cpp
vector<ll> dp(N + 1, LINF);
dp[0] = 0;

for(int i = 0; i < N; i++) {
    chmin(dp[i + 1], dp[i] + cost[i]);
}
```

状態数 \(O(N)\)、遷移 \(O(N)\)。

## 10.3 0/1ナップサック

**使う場面**

- 品物を選ぶか選ばないか。
- 重さの合計を容量以下にする。
- 価値の合計を最大化。

\[
dp[i][w]=\text{最初のi個から重さwを作る最大価値}
\]

```cpp
vector<ll> dp(W + 1, -LINF);
dp[0] = 0;

for(int i = 0; i < N; i++) {
    for(int w = W; w >= A[i]; w--) {
        chmax(dp[w], dp[w - A[i]] + B[i]);
    }
}
```

計算量 \(O(NW)\)、メモリ \(O(W)\)。

**重要：重さを降順に回す。**

これにより、同じ品物を1回しか使わない。

## 10.4 非制限ナップサック（Unbounded Knapsack）

同じ品物を何回でも選べる。

```cpp
vector<ll> dp(W + 1, -LINF);
dp[0] = 0;

for(int i = 0; i < N; i++) {
    for(int w = A[i]; w <= W; w++) {
        chmax(dp[w], dp[w - A[i]] + B[i]);
    }
}
```

**重要：重さを昇順に回す。**

0/1ナップサックとはループ方向が逆になる。

## 10.5 部分和問題（Subset Sum）

**使う場面**

- 一部の要素を選んで合計 \(S\) にできるか。
- 重さやコストの合計が一定になるか。

```cpp
bitset<200001> dp;
dp[0] = 1;

for(int x : A) {
    dp |= dp << x;
}

cout << (dp[S] ? "Yes" : "No") << '\n';
```

ビットsetを使うと、複数の状態をまとめて更新できる。サイズ上限やシフト後の範囲に注意する。

## 10.6 LIS（最長増加部分列）

**使う場面**

- 数列の中から順序を保って増加する部分列を取る。
- 最長の単調部分列。
- 並べ替えによる最小操作回数の問題。

```cpp
vector<ll> dp;

for(ll x : A) {
    auto it = lower_bound(all(dp), x);

    if(it == dp.end()) dp.push_back(x);
    else *it = x;
}

int ans = dp.size();
```

狭義単調増加は `lower_bound`、広義単調増加は `upper_bound`。

計算量 \(O(N\log N)\)。

## 10.7 LCS（最長共通部分列）

**使う場面**

- 2つの文字列・数列に共通する順序付き部分列。
- 編集距離や類似度に関連する問題。

\[
dp[i][j]=A[0,i),B[0,j)\text{のLCS長}
\]

```cpp
vector<vector<int>> dp(N + 1, vector<int>(M + 1));

for(int i = 0; i < N; i++) {
    for(int j = 0; j < M; j++) {
        chmax(dp[i + 1][j], dp[i][j]);
        chmax(dp[i][j + 1], dp[i][j]);

        if(A[i] == B[j]) {
            chmax(dp[i + 1][j + 1], dp[i][j] + 1);
        }
    }
}
```

計算量 \(O(NM)\)。

## 10.8 編集距離（Edit Distance）

**使う場面**

- 文字列を別の文字列に変換する最小操作回数。
- 挿入・削除・置換の最小回数。

```cpp
vector<vector<int>> dp(N + 1, vector<int>(M + 1, INF));

rep(i, N + 1) dp[i][0] = i;
rep(j, M + 1) dp[0][j] = j;

for(int i = 1; i <= N; i++) {
    for(int j = 1; j <= M; j++) {
        dp[i][j] = min({
            dp[i - 1][j] + 1,
            dp[i][j - 1] + 1,
            dp[i - 1][j - 1] + (A[i - 1] != B[j - 1])
        });
    }
}
```

計算量 \(O(NM)\)。

## 10.9 グリッドDP

**使う場面**

- 右・下など決まった方向に進む。
- マス目上の経路数。
- 通行不可のマスがある。

```cpp
vector<vector<mint>> dp(H, vector<mint>(W));
dp[0][0] = 1;

for(int i = 0; i < H; i++) {
    for(int j = 0; j < W; j++) {
        if(blocked[i][j]) continue;

        if(i + 1 < H && !blocked[i + 1][j])
            dp[i + 1][j] += dp[i][j];

        if(j + 1 < W && !blocked[i][j + 1])
            dp[i][j + 1] += dp[i][j];
    }
}
```

単純な右・下移動なら \(O(HW)\)。

移動方向に閉路ができる場合、単純な順序のDPでは処理できない。

## 10.10 bit DP（部分集合DP）

**使う場面**

- 頂点数が小さい（概ね20前後）。
- 現在選んだ要素の集合が重要。
- 訪問済み集合と現在位置を状態にする巡回セールスマン問題など。

### 巡回セールスマン問題

\[
dp[S][v]=Sを訪問し、最後がvである最小コスト
\]

```cpp
const ll INF = (1LL << 60);

vector<vector<ll>> dp(1 << N, vector<ll>(N, INF));
dp[1][0] = 0;

for(int s = 0; s < (1 << N); s++) {
    for(int v = 0; v < N; v++) {
        if(dp[s][v] == INF) continue;

        for(int u = 0; u < N; u++) {
            if(s >> u & 1) continue;

            int ns = s | (1 << u);
            chmin(dp[ns][u], dp[s][v] + cost[v][u]);
        }
    }
}
```

計算量 \(O(2^N N^2)\)、メモリ \(O(2^N N)\)。

## 10.11 区間DP

**使う場面**

- 区間を分割する。
- 区間を結合する。
- 文字列・括弧列・行列の連鎖積。
- 最後にどこで分割したかを考える。

\[
dp[l][r]=区間[l,r)を処理した最適値
\]

```cpp
vector<vector<ll>> dp(N, vector<ll>(N));

for(int len = 2; len <= N; len++) {
    for(int l = 0; l + len <= N; l++) {
        int r = l + len;

        dp[l][r - 1] = LINF;

        for(int k = l + 1; k < r; k++) {
            chmin(dp[l][r - 1],
                  dp[l][k - 1] + dp[k][r - 1] + cost(l, k, r));
        }
    }
}
```

基本形は \(O(N^3)\)。分割点の候補を絞れる条件があれば最適化を検討する。

## 10.12 DAG DP

**使う場面**

- 依存関係がある。
- 有向グラフに閉路がない。
- 最長経路・最短経路・経路数を求める。

```cpp
vector<int> order = topological_sort(g);

vector<ll> dp(N, -LINF);
dp[s] = 0;

for(int v : order) {
    if(dp[v] == -LINF) continue;

    for(auto [to, w] : weighted_g[v]) {
        chmax(dp[to], dp[v] + w);
    }
}
```

計算量 \(O(N+M)\)。

## 10.13 木DP

**使う場面**

- 木の各頂点について、子の状態から答えを作る。
- 木の独立集合・部分木の最適値。

例：重み付き木の最大独立集合。

- `dp[v][0]`：頂点vを選ばない場合
- `dp[v][1]`：頂点vを選ぶ場合

\[
dp[v][0]=\sum_{u\in child(v)}\max(dp[u][0],dp[u][1])
\]

\[
dp[v][1]=w_v+\sum_{u\in child(v)}dp[u][0]
\]

```cpp
vector<array<ll, 2>> dp(N);
vector<int> parent(N, -1), order = {0};

for(int i = 0; i < (int)order.size(); i++) {
    int v = order[i];

    for(int u : g[v]) {
        if(u == parent[v]) continue;
        parent[u] = v;
        order.push_back(u);
    }
}

reverse(all(order));

for(int v : order) {
    dp[v][0] = 0;
    dp[v][1] = weight[v];

    for(int u : g[v]) {
        if(u == parent[v]) continue;

        dp[v][0] += max(dp[u][0], dp[u][1]);
        dp[v][1] += dp[u][0];
    }
}

ll ans = max(dp[0][0], dp[0][1]);
```

計算量 \(O(N)\)。

## 10.14 全方位木DP（Rerooting）

**使う場面**

- すべての頂点について「その頂点を根にしたとき」の答えを求めたい。
- 各頂点からの距離の総和。
- 各頂点から最も遠い頂点までの距離。

通常の木DPでは、根を1つ決めてその根からの情報しか計算しない。

Rerootingは、子から親への情報と、親側から子への情報の両方を計算する。

一般的には次の2段階で構成する。

1. 下から上へ `down[v]` を計算する。
2. 上から下へ、親側の情報を子へ伝える。

子ごとに全体の集約を再計算すると \(O(N^2)\) になることがあるため、prefix/suffix集約を使って \(O(N)\) にする。

## 10.15 Digit DP

**使う場面**

- \(0\) 以上 \(N\) 以下の整数のうち条件を満たす個数。
- 桁和・特定の数字・数字の出現回数。
- 数値の大きさが \(10^{18}\) などで全探索できない。

状態には通常、

- 現在の桁位置
- すでに条件を満たした情報
- 上限に一致しているか（tight）
- 必要に応じて先頭ゼロの状態

を持つ。

例：\(0\) から文字列 `S` の表す数までで、桁和が \(K\) 以下の整数の個数。

```cpp
ll digit_dp(string s, int K) {
    vector<vector<ll>> dp(K + 2, vector<ll>(2));
    dp[0][1] = 1;

    for(char c : s) {
        int lim_digit = c - '0';
        vector<vector<ll>> ndp(K + 2, vector<ll>(2));

        for(int sum = 0; sum <= K + 1; sum++) {
            for(int tight = 0; tight <= 1; tight++) {
                int lim = tight ? lim_digit : 9;

                for(int d = 0; d <= lim; d++) {
                    int ns = min(K + 1, sum + d);
                    int nt = tight && (d == lim_digit);
                    ndp[ns][nt] += dp[sum][tight];
                }
            }
        }

        dp.swap(ndp);
    }

    ll ans = 0;
    for(int sum = 0; sum <= K; sum++) {
        ans += dp[sum][0] + dp[sum][1];
    }

    return ans;
}
```

計算量 \(O(DK\cdot 10)\)。`D` は桁数。

先頭ゼロをどう扱うか、数値0を含むかは問題文に合わせる。

## 10.16 期待値DP・確率DP

**使う場面**

- ランダムな操作を繰り返す。
- ゴールまでの期待操作回数。
- 特定の状態になる確率。

期待値は、状態 \(s\) から次の状態への遷移確率を \(p_i\) とすると、

\[
E[s]=\sum_i p_i(E[next_i]+cost_i)
\]

の形になる。

状態遷移にループがないなら、通常のDPと同様に計算順序を決める。循環する場合は連立方程式になることもある。

## 10.17 Divide and Conquer DP Optimization

**使う場面**

次の形のDPで、最適な分割点が単調に動く場合。

\[
dp[k][i]=\min_{j<i}(dp[k-1][j]+C(j,i))
\]

最適分割点が単調であることを示せる場合、\(O(KN^2)\) から \(O(KN\log N)\) 程度に改善できることがある。

```cpp
void compute(int l, int r, int optl, int optr) {
    if(l > r) return;

    int mid = (l + r) / 2;
    pair<ll, int> best = {LINF, -1};

    for(int j = optl; j <= min(mid, optr); j++) {
        chmin(best.first, prev[j] + cost(j, mid));
        // 実際には最小値とその位置を同時に管理する
    }

    cur[mid] = best.first;
    int opt = best.second;

    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}
```

上のコードは構造を示す骨格であり、実装時には `best.first` が更新されたとき `best.second` も更新する。

最適点の単調性を証明せずに使ってはいけない。

## 10.18 Knuth Optimization

**使う場面**

区間DPで分割点を最適化できる特別な条件がある場合。

\[
dp[l][r]=\min_{l<k<r}
(dp[l][k]+dp[k][r])+C(l,r)
\]

典型的には、コスト関数の四角形不等式などから

\[
opt[l][r-1]\leq opt[l][r]\leq opt[l+1][r]
\]

が成立する場合に使う。

通常の区間DP \(O(N^3)\) を \(O(N^2)\) にできることがある。

適用条件は厳密に確認する。区間DPだからといって自動的に使えるわけではない。

## 10.19 Convex Hull Trick / Li Chao Treeを使うDP

**使う場面**

DPの遷移が次の形になる場合。

\[
dp[i]=\min_j(a_jx_i+b_j)
\]

例えば、

\[
dp[i]=\min_{j<i}(dp[j]+(x_i-x_j)^2)
\]

を展開すると、

\[
dp[i]=x_i^2+\min_{j<i}(-2x_jx_i+dp[j]+x_j^2)
\]

となり、各 \(j\) を直線として登録できる。

このようなときLi Chao TreeやConvex Hull Trickを使う。

---

# 11. DPの選択早見表

| 問題の特徴 | DPの種類 |
|---|---|
| 1つずつ選ぶ・選ばない | 0/1ナップサック |
| 同じ種類を何度でも選べる | 非制限ナップサック |
| 合計値を作れるか | 部分和DP |
| 数列の最長増加部分列 | LIS |
| 2つの文字列の共通部分列 | LCS |
| 文字列を変換する最小操作回数 | 編集距離 |
| 右・下に進むグリッド | グリッドDP |
| 部分集合と最後の位置 | bit DP |
| 区間を分割・結合 | 区間DP |
| DAG上の最長・最短経路 | DAG DP |
| 木の子の状態を親へ集約 | 木DP |
| すべての頂点を根にした答え | 全方位木DP |
| 整数の桁に関する条件 | Digit DP |
| 期待操作回数・確率 | 期待値DP・確率DP |
| 最適分割点が単調 | Divide and Conquer DP |
| 区間DPの最適分割点が単調 | Knuth Optimization |
| 遷移が直線の最小値・最大値 | CHT / Li Chao Tree |
| 遷移が線形変換の反復 | 行列累乗 |

---

# 12. 実装上の注意点・競技中のチェックリスト

## 12.1 整数オーバーフロー

- `int` ではなく `long long` が必要な箇所はないか。
- `a * b` の積が `long long` に収まるか。
- 二乗・距離・階乗でオーバーフローしないか。
- 必要なら `__int128` を使う。
- `INF + x` を計算していないか。

## 12.2 範囲・添字

- `[l,r)` と `[l,r]` を混同していないか。
- 座標圧縮後のインデックスは正しいか。
- `lower_bound` と `upper_bound` の違いを理解しているか。
- 空配列・空区間のケースがあるか。
- `N=0` や `N=1` のケースは安全か。

## 12.3 グラフ

- 有向グラフか無向グラフか。
- 辺の重みに負数があるか。
- BFSで解けるのか、Dijkstraが必要なのか。
- 木なら連結で閉路がないことを利用できるか。
- トポロジカルソートの結果が \(N\) 個あるか。
- 再帰DFSのスタックオーバーフローは起きないか。

## 12.4 DP

- 状態は必要十分か。
- 初期値が正しいか。
- 遷移順序が正しいか。
- 0/1ナップサックと非制限ナップサックのループ方向を間違えていないか。
- 到達不能状態を0で初期化していないか。
- 答えを `dp[N]` とするのか、`max(dp)` とするのか。
- 法を取る必要があるか。
- メモリ量は \(O(N^2)\) や \(O(2^N N)\) で問題ないか。

## 12.5 幾何

- 整数座標なら外積を `__int128` で計算する必要はないか。
- 浮動小数点の誤差をどう扱うか。
- 端点が接するケースを含めるか。
- 同一直線上の点を凸包に残すか。
- 偏角が同じベクトルをどう並べるか。
- `EPS` を比較関数に使う場合、ソートの比較関数としての厳密な順序性に注意する。

---

# 13. 競技中のアルゴリズム選択手順

最後に、実際の競技で使う判断手順をまとめる。

**STEP 1：制約を見る**

- \(N\leq20\) → bit DP・全探索・半分全列挙
- \(N\leq500\) → \(O(N^3)\) も候補
- \(N\leq2\times10^5\) → \(O(N\log N)\) を中心に考える

**STEP 2：データの構造を見る**

- 配列 → 累積和・二分探索・Fenwick・Segment Tree
- グラフ → BFS・Dijkstra・SCC・最大流
- 木 → LCA・木DP・HLD
- 文字列 → KMP・Z・Rolling Hash・Manacher
- 平面上の点 → 偏角ソート・CCW・凸包

**STEP 3：操作の特徴を見る**

- 点更新＋区間和 → Fenwick
- 点更新＋区間最小値 → Segment Tree
- 区間更新＋区間クエリ → Lazy Segment Tree
- 多数の区間クエリ → Mo
- グループ併合 → DSU
- 直線の最小値 → Li Chao Tree / CHT

**STEP 4：最適化・数え上げを見る**

- 組合せ → Comb / ModInt
- 整数の合同条件 → CRT
- 大きなべき乗 → mod_pow / 行列累乗
- 多項式積 → NTT
- XOR → XOR基底
- 割り当て → Hungarian / Min Cost Flow

**STEP 5：DPを検討する**

- 「最後に何をしたか」で状態を作る。
- 状態数×遷移数を見積もる。
- 単調性や凸性があれば最適化を検討する。

**STEP 6：実装前に小さい例で手計算する**

- \(N=1\)
- 全要素が同じ
- 全要素が異なる
- 最小値・最大値
- 空区間
- 解が存在しない場合

これらを確認してから実装に進む。

---

## 最後に

アルゴリズムを大量に知っていることよりも、**問題の構造を見て、適切な計算量のアルゴリズムに変換できること**が重要である。

特に次の組み合わせは優先して習得したい。

1. 累積和・二分探索・尺取り法
2. BFS・Dijkstra・DSU・トポロジカルソート
3. Fenwick Tree・Segment Tree・Lazy Segment Tree
4. 0/1ナップサック・LIS・bit DP・木DP
5. ModInt・Comb・素因数分解・CRT
6. LCA・SCC・最大流
7. 偏角ソート・CCW・凸包
8. Mo's Algorithm・Li Chao Tree・HLD・Min Cost Flow

これらを「いつ使うか」「計算量はいくらか」「どのような入力で使えるか」まで理解しておけば、パソコン甲子園の幅広い問題に対応しやすくなる。

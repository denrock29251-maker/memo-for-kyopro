// https://github.com/denrock29251-maker/memo-for-kyopro/tree/main
//コンパイルが遅くてもいいのならつける
// #ifndef ONLINE_JUDGE
// #define _GLIBCXX_DEBUG
// #endif
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
using mint2 = modint1000000007;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>   // これが必要
using namespace __gnu_pbds;
template<typename T>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, std::less<T>,__gnu_pbds::rb_tree_tag,__gnu_pbds::tree_order_statistics_node_update>;
#define rep(i, l, r) for(ll i = (l); i < (r); i++)
#define drep(i, l, r) for(long long i = (r) - 1; i >= l; i--)
#define nall(a) a.begin(), a.end()
#define uniq(a)  { \
    sort(nall(a)); \
    (a).erase(unique(nall(a)), (a).end()); \
}
#define upb(A, a) {(ll)upper_bound(nall(A), a) - A.begin()}
#define lwb(A, a) {(ll)lower_bound(nall(A), a) - A.begin()}
#define maxe(a) *max_elemnt(nall(a))
using ll = long long;
using lll = __int128;
using P = pair<ll, ll>;
template <typename T>
using vc = vector<T>;
template <typename T>
using vvc = vc<vc<T>>;
template <typename T>
using vvvc = vc<vvc<T>>;
template <class T, class U>
// 真に大きい場合にしかtrueを返さない
inline bool chmax(T &a, const U &b) {
  if(a < b) {
    a = b;
    return true;
  }
  return false;
}
template <class T, class U>
// 真に小さい場合にしかtrueを返さない
inline bool chmin(T &a, const U &b) {
  if(a > b) {
    a = b;
    return true;
  }
  return false;
}
template <class T>
ostream &operator<<(ostream &os, const vector<T> &V) {
  for(auto a : V) os << a << ' ';
  return os;
}
bool kaibun(string &v) {
  ll y = v.size();
  rep(i, 0, (y + 1) / 2) {
    if(v[i] != v[y - 1 - i]) {
      return false;
    }
  }
  return true;
}
inline ll floor(ll x, ll m) {
  ll r = (x % m + m) % m;
  return (x - r) / m;
  // 負の数の割り算をしたいときに使う
  //-7/2=-4になるこれだったら
}
template <class T>
inline void abswap(T &a,T &b){
  if(a>b){
    swap(a,b);
  }
}
struct point {
  ll x, y;
};
//>0だったら、bはaから見て左側
ll cross(const point &a, const point &b) {
  return a.x * b.y - a.y * b.x;
}
ll dot(ll ax, ll ay, ll bx, ll by) {
  // ベクトルの内積を求める
  return ax * bx + ay * by;
  // これが0だったら垂直
}
// bool ispoint(ll px, ll py, ll qx, ll qy, ll rx, ll ry, ll sx, ll sy)
// {
//   ll bigx = px - qx;
//   ll bigy = py - qy;
//   ll smallx = rx - sx;
//   ll smally = ry - sy;
//   ll vec = cross(bigx, bigy, smallx, smally);
//   if (vec != 0)
//     return true;
//   else
//   {
//     ll tx = rx - px;
//     ll ty = ry - py;
//     if (cross(bigx, bigy, tx, ty) == 0)
//       return true;
//     return false;
//   }
//   // 2直線が交点を持つかを判定するヨ
// }
bool isout_grid(ll i, ll j, ll h, ll w) {
  // グリッド内ならfalseグリッド外ならtrue
  return (!(0 <= i && i < h && 0 <= j && j < w));
}
inline void Yes(bool a) {
  if(a) {
    cout << "Yes" << "\n";
    return;
  } else {
    cout << "No" << "\n";
    return;
  }
}
bool compare(P &a, P &b) {
  return a.second < b.second;
  
  // <で小さい順　>で大きい順
  // pairのsecondでソートする比較関数
  // >で大きい順　<で小さい順
  // sort(配列名.begin(),配列名.end(),compare)で使える
}
template <typename T>
ll LIS(vector<T> a) {
  vector<ll> dp;
  rep(i, 0, a.size()) {
    auto it = lower_bound(nall(dp), a[i]);
    if(it == dp.end()) {
      dp.push_back(a[i]);
    } else {
      *it = a[i];
    }
  }
  return dp.size();
}
using segmap_var = mint; // これは適宜変更する
struct SegmentMap {
  struct N {
    ll r;
    ll num;
  };
  map<ll, N> m; // 区間の左端 -> 右端
  ll val;
  bool merge_adjacent;
  ll max_size;//removeには非対応
  // merge_adjacent = true なら [l, c] と [c+1, r] を1つの区間にまとめる
  SegmentMap() : m(), val(0), merge_adjacent(true),max_size(0) {};
  auto begin() const { return m.begin(); }
  auto end() const { return m.end(); }
  size_t size() const { return m.size(); }
  bool empty() const { return m.empty(); }
  // i を含む区間を指すイテレータ。無ければ m.end()
  auto get(ll i) const {
    auto it = m.upper_bound(i);
    if(it == m.begin()) return m.end();
    --it;
    if(it->second.r >= i) return it;
    return m.end();
  }
  // i と j が同じ区間に属しているか
  bool same(ll i, ll j) const {
    auto a = get(i);
    return a != m.end() && a == get(j);
  }
  // 区間 [l, r] を追加する (l <=
  // r)。重なる区間(と、設定によって隣接する区間)は併合される
  segmap_var insert(ll l, ll r) {
    return insert(l, r, 0, [](ll l, ll r, ll num) { return 0; });
  }
  // 状況に応じて関数や第三引数を入れられる挿入して増えた量を返す
  template <class Func>
  segmap_var insert(ll l, ll r, ll num, const Func &func) {
    segmap_var cur = 0;
    ll d = 0;
    if(merge_adjacent) {
      d = 1;
    }
    auto it = m.upper_bound(l);
    if(it != m.begin()) {
      auto p = prev(it);
      if(p->second.r + d >= l) {
        l = p->first;
        r = max(r, p->second.r);
        val -= p->second.r - p->first + 1;
        cur -= func(p->first, p->second.r, p->second.num);
        it = m.erase(p); // it は元の it と同じ要素を指す
      }
    }
    while(it != m.end() && it->first <= r + d) {
      r = max(r, it->second.r);
      val -= it->second.r - it->first + 1;
      cur -= func(it->first, it->second.r, it->second.num);
      it = m.erase(it);
    }
    val += (r - l + 1);
    cur += func(l, r, num);
    m[l] = N{r, num};
    max_size = max(r-l+1,max_size);
    return -cur;
  }
  // 全ての区間から [l, r] と重なる部分を削除する (l <= r)
  segmap_var remove(ll l, ll r) {
    return remove(l, r, 0, [](ll l, ll r, ll num) { return 0; });
  }
  // 消される量を返す
  template <class Func>
  segmap_var remove(ll l, ll r, ll num, const Func &func) {
    segmap_var cur = 0;
    // l より左から始まり、l にかかっている区間を先に処理する
    auto it = m.upper_bound(l);
    if(it != m.begin()) {
      auto p = prev(it);
      // *p.secondだとだめらしい
      if(p->second.r >= l) {
        ll pl = p->first, pr = p->second.r;
        val -= p->second.r - p->first + 1;
        cur -= func(p->first, p->second.r, p->second.num);
        ll v = p->second.num;
        m.erase(p);
        if(pl < l) {
          m[pl] = N{l - 1, v};
          val += (l - 1) - pl + 1;
          cur += func(pl, l - 1, v);
        }
        if(pr > r) {
          m[r + 1] = N{pr, v};
          val += pr - (r + 1) + 1;
          cur += func(r + 1, pr, v);
          return cur;
        }
      }
    }
    // l 以上 r 以下から始まる区間
    it = m.lower_bound(l);
    while(it != m.end() && it->first <= r) {
      ll cr = it->second.r;
      val -= it->second.r - it->first + 1;
      cur -= func(it->first, it->second.r, it->second.num);
      ll v = it->second.num;
      it = m.erase(it);
      if(cr > r) {
        m[r + 1] = N{cr, v};
        val += cr - (r + 1) + 1;
        cur += func(r + 1, cr, v);
        break;
      }
    }
    return cur;
  }
  ll mex(ll x = 0) {
    auto p = m.upper_bound(x);
    if(p == m.begin()) {
      return x;
    }
    --p;
    if(p->second.r >= x && p->first <= x) {
      return p->second.r + 1;
    } else {
      return x;
    }
  }
  void debug() {
    for(auto p : m) {
      cout << '[' << p.first << ',' << p.second.r << ']';
    }
    cout << endl;
  }
  void debug_with_value() {
    for(auto p : m) {
      cout << '[' << p.first << ',' << p.second.r << ", 値は" << p.second.num
      << ']';
    }
    cout << endl;
  }
};
template <typename Func>
ll binary(ll ok, ll ng, const Func &func) { // n以下の数を探すみたいなやつ改造して
  ll mid;
  while(ok + 1 < ng) {
    mid = (ok + ng) / 2;
    if(func(mid)) {
      ok = mid;
    } else {
      ng = mid;
    }
  }
  //ok+1にするとngになるよ
  return ok;
}
ll infinity = 3e18; // long long の上限(約 9.22×10^18）
const int dx[] = {-1, 0, 1, 0, 1, 1, -1, -1};
const int dy[] = {0, 1, 0, -1, 1, -1, 1, -1};
const ulong MOD = (1ULL << 61) - 1;
ulong CalcMod(ulong x) {
  ulong res = (x >> 61) + (x & MOD);
  if(res >= MOD) res -= MOD;
  return res;
}

ulong Mul(ulong a, ulong b) {
  __uint128_t t = (__uint128_t)a * b;
  ulong res = (ulong)(t >> 61) + (ulong)(t & MOD);
  if(res >= MOD) res -= MOD;
  return res;
}
ulong base9;
// 基数の初期化 (乱数生成)
static void init_base() {
  if(base9 != 0) return;
  mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
  // 129 以上 MOD-1 未満のランダムな奇数を生成
  uniform_int_distribution<ulong> dist(129, MOD - 2);
  base9 = dist(rng) | 1;
}
const ll baseSize = 2e6;
bool basepow;
vector<ulong> prebase(baseSize);
void preparebase() {
  init_base();
  prebase[0] = 1;
  rep(i, 1, baseSize) prebase[i] = Mul(prebase[i - 1], base9);
  basepow = true;
}
ulong Add(ulong a, ulong b) {
  a += b;
  if(a >= MOD) a -= MOD;
  return a;
}
ulong Sub(ulong a, ulong b) { return a >= b ? a - b : a + MOD - b; }
struct RollingHash {
  vector<ulong> h; // h[i] = s[0..i) のハッシュ
  RollingHash(const string &s) {
    if(!basepow) preparebase();
    int n = s.size();
    h.assign(n + 1, 0);
    rep(i, 0, n) h[i + 1] = Add(Mul(h[i], base9), (ulong)(unsigned char)s[i]);
  }
  // 部分文字列 [l, r) のハッシュ
  ulong get(int l, int r) const { return Sub(h[r], Mul(h[l], prebase[r - l])); }
};
// mapは必ずfirstとsecond
long double kyori(ll x1, ll y1, ll x2, ll y2) {
  ll t = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
  long double a = sqrt(t);
  return a;
}
bool isprime(ll n) { // 高速な素数判定
  for(ll i = 2; i * i <= n; i++) {
    if(n % i == 0) {
      return false;
    }
  }
  return true;
}
__int128_t pow_(ll a,ll n){
  __int128_t res = 1;
  while(n>0){
    if(n&1)res = res*a;
    a = a*a;
    n>>=1;
  }
  return res;
}
lll modpow(long long  a, long long n, lll mod) { // 高速な累乗の余り
  lll res = 1;
  while(n > 0) {
    if(n & 1) res = res % mod * a % mod;
    a = a % mod * a % mod;
    n >>= 1;
  }
  return res;
}
const ll mod = 998244353;
// const ll mod = 1000000007;
// ここのmodは組み合わせ計算二も影響が出る
const int MaxSize = 3000002;
vector<ll> fac(MaxSize+1); // n!(mod M)
vector<ll> ifac(MaxSize+1);
ll comb(ll a, ll b) // 組み合わせの計算初期化してから使う
{
  if(a < 0 || b < 0) return 0;
  if(a == 0 && b == 0) return 1;
  if(a < b) return 0;
  assert(a<=MaxSize);
  ll cur = ifac[a - b] * ifac[b] % mod;
  // 逆元だから乗算
  return cur * fac[a] % mod;
}
ll comb_large_n(ll a, ll b) // Nのみが大きいときのnCkに対応　計算量はO(K)
{
  if(a < 0 || b < 0 || a < b) return 0;
  if(b == 0) return 1;
  
  ll num = 1;
  for(ll i = 0; i < b; i++) {
    num = num * ((a - i) % mod) % mod;
  }
  return num * ifac[b] % mod; // 前処理した ifac[b] を再利用！
}
void preparecomb() // 3e5まで対応 階乗をあらかじめ計算しておく
{
  fac[0] = 1;
  ifac[0] = 1;
  rep(i, 0, MaxSize) {
    fac[i + 1] = fac[i] * (i + 1) % mod;
    ifac[i + 1] = ifac[i] * modpow(i + 1, mod - 2, mod) % mod;
  }
}
struct edge {
  ll cost;
  ll u;
  ll v;
  edge(ll a, ll b, ll c) : cost(a), u(b), v(c) {}
};
struct edgecompare {
  bool operator()(const edge &a, const edge &b) const {
    return a.cost > b.cost; // min-heapにするので不等号は>向き
  }
};
void cincout() {
  ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  cout << fixed << setprecision(15);
}
__int128_t gcd_ (__int128_t a,__int128_t b){
  assert(a>0);
  assert(b>0);
  if(a<b)swap(a,b);
  while(b){
    __int128_t r = a%b;
    a = b;
    b = r;
  }
  return a;
}
vector<ll> normalize(const string &str) {
  map<ll, ll> char_to_id;
  vector<ll> res;
  int next_id = 0;
  
  for(char c : str) {
    if(!char_to_id.count(c)) {
      char_to_id[c] = next_id++;
    }
    res.push_back(char_to_id[c]);
  }
  return res;
}
bool isIsomorphic(const string &s, const string &t) // 文字列が同値がどうか判定する
{
  if(s.size() != t.size()) return false;
  // 正規化した数列が一致するか比較
  return normalize(s) == normalize(t);
}
vector<int> optimizedSieve(ll n) {
  vector<int> primes;
  vector<bool> prime(n + 1, true);
  prime[0] = prime[1] = false;
  for(ll p = 2; p * p <= n; p++) {
    if(prime[p]) {
      for(ll i = p * p; i <= n; i += p) prime[i] = false;
    }
  }
  for(ll p = 2; p <= n; p++) {
    if(prime[p]) primes.push_back(p);
  }
  return primes;
}
struct Sievefacter{
  //各iの持つ最小の素因数を持つ
  vector<int> min_facter;
  Sievefacter(int n){
      vector<int> res(n);
      iota(res.begin(), res.end(), 0);
      for (int i = 2; i*i < n; i++) {
        if (res[i] < i) continue;
        for (int j = i*i; j < n; j += i)
          if (res[j] == j) res[j] = i;
      min_facter = res;
    }
  }
  vector<int> facter(ll v){
    vector<int>res;
    while(v>1){
      res.push_back(min_facter[v]);
      v/=min_facter[v];
    }
    return res;
  }
};
char trans(char a) { return a ^ 32; }
vector<P> mergesegment(vector<P> &d) // 重複がないように区間を結合するやつ// mexとかやりたいならライブラリを引っ張ろう
{
  if(d.empty()) return d;
  vector<P> qq;
  sort(nall(d));
  P now = {-1, -1};
  bool before = false;
  rep(j, 0, d.size()) {
    if(now.second >= d[j].first) {
      before = true;
      now.second = max(now.second, d[j].second);
    } else {
      if(now.first != -1) {
        qq.push_back(now);
        before = false;
      }
      now = d[j];
    }
  }
  qq.push_back(now);
  return qq;
}
struct Tri {
  // 考え方としてはtrie木を作る
  // 木構造をDFSでなんやかんやする
  struct Node {
    map<char, int> to; // 次の文字への遷移（枝）
    int cnt;           // ここでピタッと終わる文字列の個数
    Node() : cnt(0) {}
  };
  vector<Node> d;
  Tri()
  : d(1) {
  }; // 0番目は根となるノード　DFSとかをするときに除外しないといけない
  void add(const string &s) {
    int v = 0;
    for(char c : s) {
      if(!d[v].to.count(c)) {
        d[v].to[c] = d.size();
        d.push_back(Node());
      }
      v = d[v].to[c];
    }
    d[v].cnt++;
  }
  ll ans;
  int dfs(int v) {
    int res = d[v].cnt;
    for(auto p : d[v].to) {
      res += dfs(p.second);
    }
    if(v) ans += res * ll(res - 1) / 2;
    return res;
  }
  ll solve() {
    ans = 0;
    dfs(0);
    return ans;
  }
};

tuple<vector<ll>, vector<ll>, vector<ll>> euler_tour(vector<vector<ll>> &gragh, const ll &root) {
  ll N = gragh.size();
  // 根が分かっているときに使える
  //  Euler Tour
  vc<ll> in(N), out(N), tour;
  {
    auto dfs = [&](auto &dfs, int v, int par) -> void {
      in[v] = tour.size();
      tour.emplace_back(v);
      for(int w : gragh[v]) {
        if(w != par) dfs(dfs, w, v);
      }
      out[v] = tour.size();
    };
    dfs(dfs, root, -1);
  }
  return {in, out, tour};
}
vector<ll> vals(const vector<ll> &a) // 座圧　出来てるかは不明　log n
{
  auto b = a;
  sort(nall(b));
  b.erase(unique(nall(b)), b.end());
  return b;
  //vector<ll> ans(a.size());
  //rep(i, 0, a.size()) { ans[i] = lower_bound(nall(b), a[i]) - b.begin(); }
  //return ans;
}
struct vals_benri{
  vector<ll>s;
  vals_benri(const vector<ll>&a){
    s = a;
    sort(nall(s));
    s.erase(unique(nall(s)),s.end());
  }
  //座圧後の何番になるかを返してくれる
  ll id(ll b){
    return lower_bound(nall(s),b)-s.begin();
  }
  ll id_u(ll b){
    return upper_bound(nall(s),b)-s.begin();
  }
};
vector<ll> dijkstra(const vector<vector<pair<ll, ll>>> &g, int s) {
  vector<ll> dist(g.size(), LLONG_MAX);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
  dist[s] = 0;
  pq.push({0, s});
  while(!pq.empty()) {
    auto [d, v] = pq.top();
    pq.pop();
    if(dist[v] < d) continue;
    for(auto [u, w] : g[v]) {
      if(dist[u] > d + w) {
        dist[u] = d + w;
        pq.push({dist[u], u});
      }
    }
  }
  return dist;
}
int keta(ll t) { return to_string(t).size(); }
map<ll, ll> disiver(ll k) // 素因数分解
{
  map<ll, ll> m;
  if(k <= 1) {
    m[k]++;
    return m;
  }
  while(k > 1) {
    bool t = true;
    for(ll i = 2; i * i <= k; i++) {
      if(k % i == 0) {
        k /= i;
        m[i]++;
        t = false;
        break;
      }
    }
    if(!t) continue;
    m[k]++;
    k /= k;
  }
  return m;
}
// atcoder公式解説より
bool cmp_arg(const point &a, const point &b) {
  int asyougen = (a.y < 0 || (a.y == 0 && a.x < 0));
  int bsyougen = (b.y < 0 || (b.y == 0 && b.x < 0));
  if(asyougen != bsyougen) return asyougen < bsyougen;
  return cross(a, b) > 0;
}
void argument_sort(vector<point> &points) {
  sort(points.begin(), points.end(), cmp_arg);
}
//    問題を言い換えてみる？
//    何が分かればいい？
//    どう更新するか
// 大事なことなので何度も言います.優先度付きキューを使うときは降順昇順、値の順番に気を付ける・・
// #include <atcoder/all>
// using namespace atcoder;
// using mint = modint998244353;
struct ki {
  int n;
  vector<vector<ll>> g;
  int root; // getdiameter関数で変更されるので注意
  ki(const vector<vector<ll>> &ki) {
    n = ki.size();
    g = ki;
    root = 0;
  }
  int z;
  ll getdiameter() {
    vector<ll> dist(n, -1);
    dist[0] = 0;
    auto f = [&](auto f, ll v, ll cnt) -> void {
      cnt++;
      for(auto a : g[v]) {
        if(dist[a] != -1) continue;
        dist[a] = cnt;
        f(f, a, cnt);
      }
      return;
    };
    f(f, 0, 0);
    // uが根
    auto u = max_element(nall(dist)) - dist.begin();
    root = u; // ここでrootを変更している
    vector<ll> dist2(n, -1);
    dist2[u] = 0;
    auto f2 = [&](auto f2, ll v, ll cnt) -> void {
      cnt++;
      for(auto a : g[v]) {
        if(dist2[a] != -1) continue;
        dist2[a] = cnt;
        f2(f2, a, cnt);
      }
      return;
    };
    f2(f2, u, 0);
    auto y = max_element(nall(dist2));
    z = y - dist2.begin();
    return *y;
  }
  // getcenterのrootを変更する場所をいじると動かなくなるので注意
  vector<ll> getcenter() {
    ll tyo = getdiameter();
    vector<ll> before(n, -1);
    auto f = [&](auto f, int v, int par) -> void {
      for(int t : g[v]) {
        if(t == par) continue;
        before[t] = v;
        f(f, t, v);
      }
      return;
    };
    f(f, root, -1);
    vector<ll> ans;
    int target = (tyo % 2 != 0) ? (tyo / 2 + 1) : -1;
    auto f2 = [&](auto f2, int cnt, int v) -> void {
      if(tyo / 2 == cnt || cnt == target) {
        ans.push_back(v);
      }
      if(v == root) return;
      f2(f2, cnt + 1, before[v]);
    };
    f2(f2, 0, z);
    return ans;
  }
  // 木の中心が二つあるのならば中点を追加する
  ll buildcenter() {
    vc<ll> u = getcenter();
    if(u.size() == 2) {
      g.push_back({u[0], u[1]});
      g[u[1]].erase(find(nall(g[u[1]]), u[0]));
      g[u[0]].erase(find(nall(g[u[0]]), u[1]));
      g[u[1]].push_back(n);
      g[u[0]].push_back(n);
      n++;
      return n - 1;
    }
    return u[0];
  }
  vector<vector<ll>> return_g() { return g; }
};
struct UnionFind{
  //連結成分に直接加算できるやつ
  //重み付きUnionFindとは少し違う
  //add関数に手を加えるとよい
  ll n;
  vector<int>size_;
  vector<ll>parent;
  vector<ll>weight;
  UnionFind(ll a){
    n = a;
    size_ = vector<int>(n,1);
    parent = vector<ll>(n,-1);
    weight = vector<ll>(n,0);
  }
  int find(int v){
    if(parent[v]==-1)return v;
    int pp = find(parent[v]);
    parent[v] = pp;
    return pp;
  }
  void merge(int u,int v){
    u = find(u),v = find(v);
    if(u==v)return;
    if(size_[u]<size_[v])swap(u,v);
    parent[v] = u,size_[u]+=size_[v],weight[u]+=weight[v];
  }
  int size(int u){return size_[find(u)];}
  void add(int u){
    u = find(u);
    weight[u]++;
    return;
  }
  vector<pair<vector<ll>,ll>> groups(){
    vector<pair<vector<ll>,ll>>res;
    vector<vector<ll>>cur(n);
    rep(i,0,n){
      cur[find(i)].push_back(i);
    }
    rep(i,0,n){
      if(cur[i].empty())continue;
      res.push_back(make_pair(cur[i],weight[i]));
    }
    return res;
  }
};

struct F{
  ll x;
  ll xx;
  ll y;
  ll yy;
};
mint op (mint a,mint b){
  return a*b;
}
mint e(){
  return 1;
}
ll target;
bool fun(ll t)
{
  return t < target;
}
bool cmp (const ll &a,const ll &b){
  return abs(a)<abs(b);
}
int main(){
 
}
//英小文字と英大文字の区別はつけよう

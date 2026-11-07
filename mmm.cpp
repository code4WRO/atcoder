// PCKoshien / JOI / AtCoder competitive programming library
// C++17. 0-indexed; most ranges are half-open [l,r).
#include <bits/stdc++.h>
using namespace std;
using ll=long long; using ull=unsigned long long; using ld=long double;
using i128=__int128_t; using u128=__uint128_t;
template<class T> using v=vector<T>;
using vi=vector<int>; using vl=vector<ll>; using pii=pair<int,int>; using pll=pair<ll,ll>;
using Graph=vector<vector<int>>; using WGraph=vector<vector<pair<int,ll>>>;
constexpr int INF=1e9, MOD=998244353, MOD1=1000000007;
constexpr ll LINF=1LL<<62; constexpr ld EPS=1e-10L, PI=acosl(-1.0L);
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rrep(i,n) for(int i=(int)(n)-1;i>=0;--i)
#define reps(i,s,n) for(int i=(int)(s);i<(int)(n);++i)
#define rreps(i,s,n) for(int i=(int)(s)-1;i>=(int)(n);--i)
#define each(x,a) for(auto&& x:(a))
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define faster() ios::sync_with_stdio(false);cin.tie(nullptr)

template<class T> bool chmin(T& a,const T& b){if(a>b){a=b;return true;}return false;}
template<class T> bool chmax(T& a,const T& b){if(a<b){a=b;return true;}return false;}
template<class T> void read(T& x){cin>>x;}
template<class T,class... Ts> void read(T& x,Ts&... xs){cin>>x;read(xs...);}
template<class T> void read(v<T>& a){for(auto& x:a)cin>>x;}
template<class T> void print(const T& x){cout<<x<<'\n';}
template<class T> void print(const v<T>& a){rep(i,sz(a)){if(i)cout<<' ';cout<<a[i];}cout<<'\n';}
template<class T> ll sum(const v<T>& a){return accumulate(all(a),0LL);}
void Yes(bool x=true){cout<<(x?"Yes":"No")<<'\n';}
void No(bool x=true){cout<<(x?"No":"Yes")<<'\n';}

// Basics
template<class T> v<T> prefix_sum(const v<T>& a){v<T>s(sz(a)+1);rep(i,sz(a))s[i+1]=s[i]+a[i];return s;}
template<class T> v<T> compress(v<T>a){sort(all(a));a.erase(unique(all(a)),a.end());return a;}
template<class T> int lb(const v<T>&a,T x){return lower_bound(all(a),x)-a.begin();}
template<class T> int ub(const v<T>&a,T x){return upper_bound(all(a),x)-a.begin();}
template<class F> ll binsearch_ll(ll ok,ll ng,F f){while(abs(ok-ng)>1){ll m=ok+(ng-ok)/2;(f(m)?ok:ng)=m;}return ok;}
ll ceil_div(ll a,ll b){assert(b>0);return a>=0?(a+b-1)/b:a/b;}
ll floor_div(ll a,ll b){assert(b>0);return a>=0?a/b:(a-b+1)/b;}
template<class T> v<pair<T,int>> rle(const v<T>&a){v<pair<T,int>>r;for(auto x:a){if(r.empty()||r.back().fi!=x)r.eb(x,1);else r.back().se++;}return r;}

// Number theory
ll modpow(ll a,ll n,ll m=MOD){ll r=1;a%=m;if(a<0)a+=m;while(n){if(n&1)r=(i128)r*a%m;a=(i128)a*a%m;n>>=1;}return r;}
ll extgcd(ll a,ll b,ll&x,ll&y){if(!b){x=a>=0?1:-1;y=0;return abs(a);}ll X,Y,g=extgcd(b,a%b,X,Y);x=Y;y=X-(a/b)*Y;return g;}
ll modinv(ll a,ll m){ll x,y;assert(extgcd(a,m,x,y)==1);x%=m;if(x<0)x+=m;return x;}
bool is_prime(ll n){if(n<2)return false;if(n%2==0)return n==2;for(ll i=3;i<=n/i;i+=2)if(n%i==0)return false;return true;}
v<int> sieve(int n){v<bool>p(n+1,true);if(n>=0)p[0]=false;if(n>=1)p[1]=false;for(ll i=2;i*i<=n;i++)if(p[i])for(ll j=i*i;j<=n;j+=i)p[j]=false;vi r;rep(i,n+1)if(p[i])r.pb(i);return r;}
v<pll> factorize(ll n){v<pll>r;for(ll p=2;p<=n/p;p+=(p==2?1:2))if(n%p==0){ll c=0;do{n/=p;c++;}while(n%p==0);r.eb(p,c);}if(n>1)r.eb(n,1);return r;}
vl divisors(ll n){vl r;for(ll i=1;i<=n/i;i++)if(n%i==0){r.pb(i);if(i!=n/i)r.pb(n/i);}sort(all(r));return r;}
ll phi(ll n){ll r=n;for(auto [p,_]:factorize(n))r=r/p*(p-1);return r;}
pll crt(ll a,ll m,ll b,ll n){ll x,y,g=extgcd(m,n,x,y);if((b-a)%g)return {-1,-1};ll l=m/g*n,t=(i128)(b-a)/g*x%(n/g),r=((i128)a+(i128)m*t)%l;if(r<0)r+=l;return {r,l};}

// ModInt
template<int M> struct ModInt{
 int val;ModInt(ll x=0){x%=M;if(x<0)x+=M;val=x;}static constexpr int mod(){return M;}
 ModInt& operator+=(ModInt o){val+=o.val;if(val>=M)val-=M;return *this;}
 ModInt& operator-=(ModInt o){val-=o.val;if(val<0)val+=M;return *this;}
 ModInt& operator*=(ModInt o){val=(ll)val*o.val%M;return *this;}
 ModInt pow(ll n)const{ModInt a=*this,r=1;while(n){if(n&1)r*=a;a*=a;n>>=1;}return r;}
 ModInt inv()const{assert(val);return pow(M-2);}ModInt&operator/=(ModInt o){return *this*=o.inv();}
 friend ModInt operator+(ModInt a,ModInt b){return a+=b;}friend ModInt operator-(ModInt a,ModInt b){return a-=b;}
 friend ModInt operator*(ModInt a,ModInt b){return a*=b;}friend ModInt operator/(ModInt a,ModInt b){return a/=b;}
 ModInt operator-()const{return ModInt(-val);}bool operator==(ModInt o)const{return val==o.val;}
 friend ostream&operator<<(ostream&os,ModInt x){return os<<x.val;}
};
using mint=ModInt<MOD>;using mint1=ModInt<MOD1>;
template<class M>struct Comb{v<M>f,fi;Comb(int n=0){init(n);}void init(int n){f.resize(n+1);fi.resize(n+1);f[0]=1;for(int i=1;i<=n;i++)f[i]=f[i-1]*M(i);fi[n]=f[n].inv();for(int i=n;i;i--)fi[i-1]=fi[i]*M(i);}M C(int n,int r)const{return r<0||r>n?M(0):f[n]*fi[r]*fi[n-r];}M P(int n,int r)const{return r<0||r>n?M(0):f[n]*fi[n-r];}};

// DSU, Fenwick, Segment Tree
struct DSU{vi p;DSU(int n=0):p(n,-1){}int leader(int x){return p[x]<0?x:p[x]=leader(p[x]);}bool same(int a,int b){return leader(a)==leader(b);}int size(int x){return -p[leader(x)];}bool merge(int a,int b){a=leader(a);b=leader(b);if(a==b)return false;if(p[a]>p[b])swap(a,b);p[a]+=p[b];p[b]=a;return true;}};
template<class T>struct Fenwick{int n;v<T>b;Fenwick(int n=0):n(n),b(n+1,T(0)){}void add(int i,T x){for(++i;i<=n;i+=i&-i)b[i]+=x;}T sum(int r)const{T s=0;for(;r;r-=r&-r)s+=b[r];return s;}T sum(int l,int r)const{return sum(r)-sum(l);}};
template<class S,S(*op)(S,S),S(*e)()>struct SegTree{int n,size;v<S>d;SegTree(int n=0):n(n),size(1){while(size<n)size<<=1;d.assign(2*size,e());}SegTree(const v<S>&a):SegTree(sz(a)){rep(i,n)d[size+i]=a[i];for(int i=size-1;i;i--)upd(i);}void upd(int k){d[k]=op(d[2*k],d[2*k+1]);}void set(int p,S x){p+=size;d[p]=x;while(p>>=1)upd(p);}S get(int p)const{return d[p+size];}S prod(int l,int r)const{S x=e(),y=e();for(l+=size,r+=size;l<r;l>>=1,r>>=1){if(l&1)x=op(x,d[l++]);if(r&1)y=op(d[--r],y);}return op(x,y);}S all_prod()const{return d[1];}};
ll sum_op(ll a,ll b){return a+b;}ll sum_e(){return 0;}using SegSum=SegTree<ll,sum_op,sum_e>;

// Graph algorithms
v<int> bfs(const Graph&g,int s){vi d(sz(g),-1);queue<int>q;d[s]=0;q.push(s);while(q.size()){int v=q.front();q.pop();for(int u:g[v])if(d[u]<0)d[u]=d[v]+1,q.push(u);}return d;}
v<int> bfs01(const v<v<pii>>&g,int s){vi d(sz(g),INF);deque<int>q;d[s]=0;q.push_front(s);while(q.size()){int v=q.front();q.pop_front();for(auto [u,w]:g[v])if(d[u]>d[v]+w){d[u]=d[v]+w;if(w)q.push_back(u);else q.push_front(u);}}return d;}
vl dijkstra(const WGraph&g,int s){vl d(sz(g),LINF);priority_queue<pll,vector<pll>,greater<pll>>q;d[s]=0;q.push({0,s});while(q.size()){auto [x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto [u,w]:g[v])if(chmin(d[u],x+w))q.push({d[u],u});}return d;}
vl bellman_ford(int n,const v<tuple<int,int,ll>>&es,int s){vl d(n,LINF);d[s]=0;rep(i,n){bool upd=false;for(auto [u,v,w]:es)if(d[u]!=LINF&&chmin(d[v],d[u]+w))upd=true;if(!upd)break;if(i==n-1)return vl(n,-LINF);}return d;}
vector<vector<ll>> floyd_warshall(vector<vector<ll>>d){int n=sz(d);rep(k,n)rep(i,n)rep(j,n)if(d[i][k]!=LINF&&d[k][j]!=LINF)chmin(d[i][j],d[i][k]+d[k][j]);return d;}
vi topological_sort(const Graph&g){int n=sz(g);vi in(n);for(auto&a:g)for(int u:a)in[u]++;queue<int>q;rep(i,n)if(!in[i])q.push(i);vi r;while(q.size()){int v=q.front();q.pop();r.pb(v);for(int u:g[v])if(--in[u]==0)q.push(u);}return r;}
struct Edge{int u,v;ll w;};
ll kruskal(int n,v<Edge>es){sort(all(es),[](auto a,auto b){return a.w<b.w;});DSU d(n);ll r=0;for(auto e:es)if(d.merge(e.u,e.v))r+=e.w;return r;}
struct SCC{int n;Graph g,rg;vi ord,comp;SCC(int n):n(n),g(n),rg(n),comp(n,-1){}void add_edge(int u,int v){g[u].pb(v);rg[v].pb(u);}int build(){vi used(n);ord.clear();function<void(int)>dfs=[&](int v){used[v]=1;for(int u:g[v])if(!used[u])dfs(u);ord.pb(v);};rep(i,n)if(!used[i])dfs(i);reverse(all(ord));int k=0;function<void(int)>dfs2=[&](int v){comp[v]=k;for(int u:rg[v])if(comp[u]<0)dfs2(u);};for(int v:ord)if(comp[v]<0)dfs2(v),k++;return k;}};
struct LCA{int n,LOG;vi dep;vector<vi>up;LCA(const Graph&g,int root=0):n(sz(g)),LOG(1),dep(n,-1){while((1<<LOG)<=n)LOG++;up.assign(LOG,vi(n,root));queue<int>q;dep[root]=0;q.push(root);while(q.size()){int v=q.front();q.pop();for(int u:g[v])if(dep[u]<0)dep[u]=dep[v]+1,up[0][u]=v,q.push(u);}rep(k,LOG-1)rep(v,n)up[k+1][v]=up[k][up[k][v]];}int jump(int v,int k)const{rep(i,LOG)if(k>>i&1)v=up[i][v];return v;}int lca(int a,int b)const{if(dep[a]<dep[b])swap(a,b);a=jump(a,dep[a]-dep[b]);if(a==b)return a;rrep(k,LOG)if(up[k][a]!=up[k][b])a=up[k][a],b=up[k][b];return up[0][a];}int dist(int a,int b)const{int c=lca(a,b);return dep[a]+dep[b]-2*dep[c];}};
struct Dinic{struct E{int to,rev;ll cap;};int n;vector<vector<E>>g;vi lv,it;Dinic(int n):n(n),g(n),lv(n),it(n){}void add_edge(int u,int v,ll c){E a{v,sz(g[v]),c},b{u,sz(g[u]),0};g[u].pb(a);g[v].pb(b);}bool bfs(int s,int t){fill(all(lv),-1);queue<int>q;lv[s]=0;q.push(s);while(q.size()){int v=q.front();q.pop();for(auto&e:g[v])if(e.cap&&lv[e.to]<0)lv[e.to]=lv[v]+1,q.push(e.to);}return lv[t]>=0;}ll dfs(int v,int t,ll f){if(v==t)return f;for(int&i=it[v];i<sz(g[v]);i++){E&e=g[v][i];if(e.cap&&lv[e.to]==lv[v]+1){ll d=dfs(e.to,t,min(f,e.cap));if(d){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}}}return 0;}ll flow(int s,int t,ll lim=LINF){ll r=0;while(r<lim&&bfs(s,t)){fill(all(it),0);while(ll f=dfs(s,t,lim-r))r+=f;}return r;}};

// Strings
vi z_algorithm(const string&s){int n=sz(s);vi z(n);if(!n)return z;z[0]=n;for(int i=1,l=0,r=0;i<n;i++){if(i<r)z[i]=min(r-i,z[i-l]);while(i+z[i]<n&&s[z[i]]==s[i+z[i]])z[i]++;if(i+z[i]>r)l=i,r=i+z[i];}return z;}
vi prefix_function(const string&s){vi p(sz(s));for(int i=1;i<sz(s);i++){int j=p[i-1];while(j&&s[i]!=s[j])j=p[j-1];if(s[i]==s[j])j++;p[i]=j;}return p;}
vi kmp_search(const string&s,const string&t){vi r;if(t.empty()){rep(i,sz(s)+1)r.pb(i);return r;}vi p=prefix_function(t);for(int i=0,j=0;i<sz(s);i++){while(j&&s[i]!=t[j])j=p[j-1];if(s[i]==t[j])j++;if(j==sz(t))r.pb(i-j+1),j=p[j-1];}return r;}
vi manacher(const string&s){string t="#";for(char c:s)t+=c+string("#");vi p(sz(t));int c=0,r=0;rep(i,sz(t)){if(i<r)p[i]=min(r-i,p[2*c-i]);while(i-p[i]-1>=0&&i+p[i]+1<sz(t)&&t[i-p[i]-1]==t[i+p[i]+1])p[i]++;if(i+p[i]>r)c=i,r=i+p[i];}return p;}
struct RollingHash{static constexpr ull B=1000000007ULL;vl h,p;RollingHash(const string&s):h(sz(s)+1),p(sz(s)+1,1){rep(i,sz(s))h[i+1]=h[i]*B+(unsigned char)s[i]+1,p[i+1]=p[i]*B;}ull get(int l,int r)const{return (ull)h[r]-h[l]*p[r-l];}};

// Geometry
struct Point{ld x,y;Point(ld x=0,ld y=0):x(x),y(y){}Point operator+(Point p)const{return{x+p.x,y+p.y};}Point operator-(Point p)const{return{x-p.x,y-p.y};}Point operator*(ld k)const{return{x*k,y*k};}bool operator<(Point p)const{return x!=p.x?x<p.x:y<p.y;}bool operator==(Point p)const{return x==p.x&&y==p.y;}};
ld dot(Point a,Point b){return a.x*b.x+a.y*b.y;}ld cross(Point a,Point b){return a.x*b.y-a.y*b.x;}ld norm2(Point a){return dot(a,a);}ld norm(Point a){return sqrtl(norm2(a));}ld dist(Point a,Point b){return norm(a-b);}
int ccw(Point a,Point b,Point c){ld z=cross(b-a,c-a);if(z>EPS)return 1;if(z<-EPS)return -1;if(dot(b-a,c-a)<-EPS)return 2;if(norm2(b-a)+EPS<norm2(c-a))return -2;return 0;}
bool polar_cmp(Point a,Point b){auto half=[](Point p){return (p.y>0||(fabsl(p.y)<EPS&&p.x>=0))?0:1;};int x=half(a),y=half(b);if(x!=y)return x<y;ld c=cross(a,b);if(fabsl(c)>EPS)return c>0;return norm2(a)<norm2(b);}
void polar_sort(v<Point>&p){sort(all(p),polar_cmp);}
bool on_segment(Point a,Point b,Point p){return fabsl(cross(b-a,p-a))<EPS&&dot(p-a,p-b)<=EPS;}
bool segments_intersect(Point a,Point b,Point c,Point d){return ccw(a,b,c)*ccw(a,b,d)<=0&&ccw(c,d,a)*ccw(c,d,b)<=0;}
ld polygon_area(const v<Point>&p){ld s=0;rep(i,sz(p))s+=cross(p[i],p[(i+1)%sz(p)]);return fabsl(s)/2;}
v<Point> convex_hull(v<Point>p){sort(all(p));p.erase(unique(all(p)),p.end());if(sz(p)<=2)return p;v<Point>h;for(auto q:p){while(sz(h)>=2&&cross(h.back()-h[sz(h)-2],q-h.back())<=EPS)h.pop_back();h.pb(q);}int k=sz(h);for(int i=sz(p)-2;i>=0;i--){auto q=p[i];while(sz(h)>k&&cross(h.back()-h[sz(h)-2],q-h.back())<=EPS)h.pop_back();h.pb(q);}h.pop_back();return h;}

// XOR basis
struct XorBasis{ull b[64]={};bool insert(ull x){for(int i=63;i>=0;i--)if(x>>i&1){if(b[i])x^=b[i];else{b[i]=x;return true;}}return false;}bool contains(ull x)const{for(int i=63;i>=0;i--)if(x>>i&1){if(!b[i])return false;x^=b[i];}return true;}ull max_xor(ull x=0)const{for(int i=63;i>=0;i--)x=max(x,x^b[i]);return x;}};

// Li Chao tree: min of lines on integer x in [L,R].
struct LiChao{struct Line{ll a,b;ll get(ll x)const{return (ll)((i128)a*x+b);}};ll L,R;vector<Line>t;vector<char>has;LiChao(ll l,ll r):L(l),R(r),t(4*(r-l+1)),has(t.size()){}void add(Line f,int k,ll l,ll r){if(!has[k]){t[k]=f;has[k]=1;return;}ll m=l+(r-l)/2;bool le=f.get(l)<t[k].get(l),mi=f.get(m)<t[k].get(m);if(mi)swap(f,t[k]);if(l==r)return;if(le!=mi)add(f,k*2,l,m);else add(f,k*2+1,m+1,r);}void add_line(ll a,ll b){add({a,b},1,L,R);}ll query(ll x,int k,ll l,ll r)const{ll z=has[k]?t[k].get(x):LINF;if(l==r)return z;ll m=l+(r-l)/2;return min(z,x<=m?query(x,k*2,l,m):query(x,k*2+1,m+1,r));}ll query(ll x)const{return query(x,1,L,R);}};

// Matrix exponentiation
template<class T>struct Matrix{int h,w;vector<vector<T>>a;Matrix(int h=0,int w=0,T x=T()):h(h),w(w),a(h,vector<T>(w,x)){}static Matrix identity(int n){Matrix r(n,n);rep(i,n)r.a[i][i]=1;return r;}Matrix operator*(const Matrix&b)const{Matrix r(h,b.w);rep(i,h)rep(k,w)rep(j,b.w)r.a[i][j]+=a[i][k]*b.a[k][j];return r;}Matrix pow(ll n)const{Matrix x=*this,r=identity(h);while(n){if(n&1)r=r*x;x=x*x;n>>=1;}return r;}};

int main(){
    faster();

    return 0;
}

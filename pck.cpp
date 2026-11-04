#include <bits/stdc++.h>
using namespace std;

using ll = long long;
template<class T> using v = vector<T>;
using vi = vector<int>;
using vl = vector<ll>;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

constexpr int INF = 1e9;
constexpr ll LINF = 1LL<<62;
constexpr int MOD = 998244353;

#define rep(i,n) for(int i=0;i<(int)(n);i++)
#define rrep(i,n) for(int i=(int)(n)-1;i>=0;i--)
#define reps(i,s,n) for(int i=(int)(s);i<(int)(n);i++)
#define each(x,a) for(auto&& x:(a))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define faster() ios::sync_with_stdio(false); cin.tie(nullptr)

template<class T>
bool chmin(T& a,const T& b){if(a>b){a=b;return true;}return false;}

template<class T>
bool chmax(T& a,const T& b){if(a<b){a=b;return true;}return false;}

template<class T>
void read(T& x){cin>>x;}

template<class T,class... Ts>
void read(T& x,Ts&... xs){cin>>x;read(xs...);}

template<class T>
void read(v<T>& a){for(auto& x:a) cin>>x;}

template<class T>
void print(const T& x){cout<<x<<'\n';}

template<class T>
void print(const v<T>& a){
    rep(i,sz(a)){if(i) cout<<' ';cout<<a[i];}
    cout<<'\n';
}

template<class T>
ll sum(const v<T>& a){return accumulate(all(a),0LL);}

vl prefix_sum(const vl& a){
    vl s(sz(a)+1);
    rep(i,sz(a)) s[i+1]=s[i]+a[i];
    return s;
}

int main(){
    faster();

    return 0;
}

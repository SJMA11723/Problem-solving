/**
* Author: Jorge Raul Tzab Lopez
* Github: https://github.com/SJMA11723
*/
#include <bits/stdc++.h>
using namespace std;
// typedef
typedef int64_t ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;

// define
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define rep(i,a,b) for(int i = (a); i < (b); ++i)
#define repr(i,a,b) for(int i = (b) - 1; (a) <= i; --i)
const int MOD = 1e9 + 7;

// --- --- --- --- EXTTRAS --- --- --- --- 
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef __int128_t lll;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
mt19937_64 seed(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll> ale(1, LLONG_MAX);


// --- --- --- --- LOGGER SETUP --- --- --- --- 
// Daclare before   
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream &os, const C &v);
// Overload for std::pair
template<typename A, typename B>
ostream& operator<<(ostream &os, const pair<A, B> &p) {
    return os << '(' << p.fi << ", " << p.se << ')';
}
// Overload for Containers (excluding std::string) SFINAE
template<typename C, typename T>
ostream& operator<<(ostream &os, const C &v) {
    string sep;
    for(const T &x : v) os << sep << x, sep = " ";
    return os;
}
// Colors
constexpr const char *RST="\033[0m", *GREEN="\033[1;32m", 
*YELLOW="\033[1;33m",*CYAN="\033[1;36m",*RED="\033[1;31m";
// Logger Function
template<typename ...Args>
void logger(const char* col, string vars, Args&&... values){
    cerr << col << '[' << vars << "] =" << RST;
    ((cerr << " [" << values << ']'), ...);
    cerr << '\n';
}

// --- --- --- --- DEBUGGER SETUP --- --- --- ---    
#ifdef LOCAL
    #define DEBUG   if (true)
    #define SALTO   (cerr << '\n')  
    #define LOG(...)   logger("", #__VA_ARGS__, __VA_ARGS__)
    #define LOGC(c, ...) logger(c, #__VA_ARGS__, __VA_ARGS__)    
    #define COL(c, ...) (cerr << c << __VA_ARGS__ << RST << '\n')
#else
    #define DEBUG   if (false) 
    #define SALTO
    #define LOG(...)
    #define LOGC(...)
    #define COL(...)
#endif

#define MAXN 500'000 // hide

struct _node{
    ll x, sum, p;
    int freq, cnt;
    _node *l, *r, *P;
    _node() : l(nullptr), r(nullptr), P(nullptr){}
    _node(ll _x): x(_x), sum(_x), p(seed()), freq(1), cnt(1),
        l(nullptr), r(nullptr), P(nullptr){}
};
using node = _node*;
_node pool[MAXN + 2];

int nxt_node = 1;
node alloc(ll _x){
    pool[nxt_node] = _node(_x);
    return &pool[nxt_node++];
}

int cnt(node u){return u ? u->cnt : 0;}
ll sum(node u){return u ? u->sum : 0;}

void apply_lz(node u){}

void push(node u){}

void recalc(node u){
    push(u->l); push(u->r); /// importante para lazy
    u->cnt = u->freq + cnt(u->l) + cnt(u->r);
    u->sum = u->x + sum(u->l) + sum(u->r);
    u->P = nullptr;
    if(u->l) u->l->P = u;
    if(u->r) u->r->P = u;
}

node merge(node l, node r){
    push(l);
    push(r);
    if(!l || !r) return l ? l : r;
    if(l->p < r->p){
        r->l = merge(l, r->l);
        recalc(r);
        return r;
    } else {
        l->r = merge(l->r, r);
        recalc(l);
        return l;
    }
}

pair<node, node> split_p(node u, int pos){
    if(!u) return {u, u};
    push(u);
    if(cnt(u->l) < pos){
        auto p = split_p(u->r, pos - cnt(u->l) - 1);
        u->r = p.fi;
        recalc(u);
        return {u, p.se};
    } else {
        auto p = split_p(u->l, pos);
        u->l = p.se;
        recalc(u);
        return {p.fi, u};
    }
}

node root(int i){
    node cur = &pool[i];
    while(cur->P) cur = cur->P;
    return cur;
}

int main(){
    #ifdef LOCAL
        ifstream cin("test.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int q; cin >> q;
    int idx_group[q + 1] = {};
    rep(i, 1, q + 1){
        int t; cin >> t;
        if(t == 1){
            int y; cin >> y;
            idx_group[i] = nxt_node;
            alloc(y);
        } else if(t == 2){
            int y, z; cin >> y >> z;
            if(root(idx_group[y]) != root(idx_group[z])){
                merge(root(idx_group[y]), root(idx_group[z]));
            }
        } else if(t == 3){
            int y, z; cin >> y >> z;
            node l, r;
            tie(l, r) = split_p(root(idx_group[y]), z);
        } else {
            int y; cin >> y;
            cout << sum(root(idx_group[y])) << '\n';
        }
    }
}
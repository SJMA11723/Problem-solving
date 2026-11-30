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

#define MAXN 300000

struct _node{
    ll p, x, max1, max2, sum, lzsum;
    int lzmin, cnt, cnt1;
    _node *l, *r;
    _node() : l(nullptr), r(nullptr){}
    _node(int _x): p(seed()), x(_x), max1(_x), max2(LLONG_MIN), sum(_x), lzsum(0), lzmin(0),
        cnt(1), cnt1(1), l(nullptr), r(nullptr){}
};
using node = _node*;
_node pool[MAXN + 2];

int nxt_node = 1;
node alloc(ll _x){
    pool[nxt_node] = _node(_x);
    return &pool[nxt_node++];
}

int cnt(node u){return u ? u->cnt : 0;}
int cnt1(node u){return u ? u->cnt1 : 0;}
ll max1(node u){return u ? u->max1 : LLONG_MIN;}
ll max2(node u){return u ? u->max2 : LLONG_MIN;}
ll sum(node u){return u ? u->sum : 0;}

pll max12(ll a, ll b, ll c, ll d, ll e){
    ll res1 = LLONG_MIN + 1, res2 = LLONG_MIN;
    ll arr[5] = {a, b, c, d, e};
    for(ll &x : arr){
        if(x > res1){
            res2 = res1;
            res1 = x;
        } else if(res1 > x && x > res2) res2 = x;
    }
    return pll(res2, res1);
}

void apply_lzmin(node u){
    if(!u->lzmin) return;

    if(u->max2 >= u->lzmin){
        u->x = min(u->x, 1ll*u->lzmin);
        tie(u->max2, u->max1) = max12(max1(u->l), max2(u->l), max1(u->r), max2(u->r), u->x);
        u->sum = u->x + sum(u->l) + sum(u->r);
        u->cnt1 = (u->x == u->max1) + (max1(u->l) == u->max1) * cnt1(u->l) + (max1(u->r) == u->max1) * cnt1(u->r);
    } else if(u->max1 > u->lzmin){
        u->x = min(u->x, 1ll*u->lzmin);
        u->sum += (u->lzmin - u->max1) * cnt1(u);
        u->max1 = u->lzmin;
    }
    u->lzmin = 0;
}

void apply_lzsum(node u){
    if(u->lzsum){
        u->x += u->lzsum;
        u->max1 += u->lzsum;
        u->max2 += u->lzsum;
        u->sum += u->lzsum * cnt(u);
    }
    u->lzsum = 0;
}

void push(node u){
    if(!u) return;

    if(u->lzsum){
        if(u->l){
            if(u->l->lzmin) push(u->l);
            u->l->lzsum += u->lzsum;
        }
        if(u->r){
            if(u->r->lzmin) push(u->r);
            u->r->lzsum += u->lzsum;
        }
    }
    apply_lzsum(u);

    if(u->lzmin && u->max1 > u->lzmin){
        if(u->l){
            if(u->l->lzsum) push(u->l);
            u->l->lzmin = u->l->lzmin ? min(u->l->lzmin, u->lzmin) : u->lzmin;
        }

        if(u->r){
            if(u->r->lzsum) push(u->r);
            u->r->lzmin = u->r->lzmin ? min(u->r->lzmin, u->lzmin) : u->lzmin;
        }

        if(u->max2 >= u->lzmin){
            push(u->l);
            push(u->r);
        }
    }
    apply_lzmin(u);
}

void recalc(node u){
    push(u->l); push(u->r); /// importante para lazy
    tie(u->max2, u->max1) = max12(max1(u->l), max2(u->l), max1(u->r), max2(u->r), u->x);
    u->cnt = 1 + cnt(u->l) + cnt(u->r);
    u->cnt1 = u->cnt1 = (u->x == u->max1) + (max1(u->l) == u->max1) * cnt1(u->l) + (max1(u->r) == u->max1) * cnt1(u->r);
    u->sum = u->x + sum(u->l) + sum(u->r);
}

struct implicit_treap{
    node root;
    implicit_treap(): root(nullptr){}
    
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

    void insert_p(int pos, int x){
        node l, r;
        tie(l, r) = split_p(root, pos);
        root = merge(merge(l, alloc(x)), r);
    }

    void push_back(int x){
        root = merge(root, alloc(x));
    }

    void erase_p(int pos){
        node l, m, r;
        tie(l, r) = split_p(root, pos);
        tie(m, r) = split_p(r, 1);
        m = nullptr;
        root = merge(l, r);
    }

    void chmin(int l, int r, int h){
        node prv, inter, nxt;
        tie(inter, nxt) = split_p(root, r + 1);
        tie(prv, inter) = split_p(inter, l);
        inter->lzmin = inter->lzmin ? min(inter->lzmin, h) : h;
        root = merge(prv, merge(inter, nxt));
    }

    void add(int l, int r, int x){
        node prv, inter, nxt;
        tie(inter, nxt) = split_p(root, r + 1);
        tie(prv, inter) = split_p(inter, l);
        inter->lzsum += x;
        root = merge(prv, merge(inter, nxt));
    }

    void transplant(int l, int r){
        node prv, inter, nxt;
        tie(inter, nxt) = split_p(root, r + 1);
        tie(prv, inter) = split_p(inter, l);
        root = merge(prv, merge(nxt, inter));
    }

    ll arr_sum(){
        push(root);
        return sum(root);
    }

    void _print(node u){
        if(!u) return;
        push(u);
        _print(u->l);
        cout << u->x;
        _print(u->r);
    }

    void print(){ _print(root); }
};

int main(){
    #ifdef LOCAL
        ifstream cin("test.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    
    int n, q; cin >> n >> q;
    implicit_treap arr;
    rep(i, 0, n){
        int ai; cin >> ai;
        arr.pb(ai);
    }

    
    while(q--){
        int t, l, r; cin >> t >> l >> r; l--, r--;
        if(t == 1){
            int h; cin >> h;
            arr.chmin(l, r, h);
        } else if(t == 2) arr.transplant(l, r);
        else {
            int x; cin >> x;
            arr.add(l, r, x);
        }
        cout << arr.arr_sum() << '\n';
    }
}
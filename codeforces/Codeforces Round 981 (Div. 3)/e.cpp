/**
* Author: Jorge Raul Tzab Lopez
* Github: https://github.com/SJMA11723
*/

#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<pii> vpii;
typedef vector<pll> vpll;

#define all(x) (x).begin(), (x).end()
#define fi first
#define se second
#define pb push_back
#define sz(x) (int)(x).size()

const ll MOD = 1e9 + 7;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t; cin >> t;
    while(t--){
        int n; cin >> n;
        int p[n];
        for(int &x : p) cin >> x, x--;
        bool vis[n] = {};
        int ans = 0;
        for(int i = 0; i < n; ++i){
            if(vis[i]) continue;
            int cur = i, cnt = 0;
            while(!vis[cur]){
                vis[cur] = 1;
                cur = p[cur];
                cnt++;
            }
            cnt = max(0, cnt - 2);
            ans += (cnt + 1) / 2;
        }
        cout << ans << '\n';
    }
}
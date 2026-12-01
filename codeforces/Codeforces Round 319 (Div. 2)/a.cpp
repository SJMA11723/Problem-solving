#include <bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, x, res = 0, lim;

    cin >> n >> x;

    lim = min(n, (int)sqrt(x));

    for(int i = 1; i <= lim; ++i){
        if(x % i == 0){
            if( (x / i <= n && n == 1) || x == 1) res++;
            else if(x / i <= n){
                res += 2;
                if(i * i == x) res--;
            }
            //cout << i << ' ' << x / i << '\n';
        }
    }

    cout << res;
}

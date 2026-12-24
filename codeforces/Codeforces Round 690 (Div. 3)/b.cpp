#include <bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;

    cin >> t;

    while(t--){
        bool dos = false, adb = 0;
        int n, len = 0, ad = 0;
        cin >> n;

        string str;

        cin >> str;

        for(int i = 0; i < 4; ++i){
            if(str[i + ad] == '2'){
                if(dos){
                    if(!adb){
                        ad = n - 4;
                        adb = true;
                    } else break;
                    i--;
                } else{
                    dos = true;
                    len++;
                }
            } else if(str[i + ad] == '0'){
                if(!dos){
                    if(!adb){
                        ad = n - 4;
                        adb = true;
                    } else break;
                    i--;
                } else {
                    dos = false;
                    len++;
                }
            } else {
                if(!adb){
                    ad = n - 4;
                    adb = 1;
                } else break;
                i--;
            }
        }

        if(len == 4) cout << "yes\n";
        else cout << "no\n";
    }
}
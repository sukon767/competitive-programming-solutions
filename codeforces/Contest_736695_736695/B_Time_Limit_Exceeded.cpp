#include<bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
using ld = long double;

#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define f first
#define s second

//sukon always reads the entire problem statement.
void solve() {
    ll n, d, r; cin >> n >> d >> r;
    ll sum = 0;
    ll mx = LLONG_MIN;
    for(int i = 0; i < n; i++) {
        ll x; cin >> x;
        sum += x;
        mx = max(mx, x);
    }

    ll ans = 0;
    if(d <= sum) {
        cout << d; return;
    }
    ans += sum; d -= sum;
    ll div = d/(r+mx);
    ans += div*mx; d -= div*(r+mx);

    ans += max(0LL, d-r);

    cout << ans;
}

//king of the sun o_O
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    //int t = 1;
    while(t--) {
        solve();
        if(t)   cout << "\n";
    }
}

/* benq's 5 commandments
 * int overflow, array bounds
 * special cases (n=1?)
 * do smth instead of nothing and stay organized
 * WRITE STUFF DOWN
 * DON'T GET STUCK ON ONE APPROACH
 */
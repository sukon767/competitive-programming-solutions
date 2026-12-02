#include<bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
using ld = long double;

#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define f first
#define s second

vector<int> lp;
//sukon always reads the entire problem statement.
void solve() {
    int n; cin >> n;
    vector<pair<ll, ll>> pts(n);
    for(auto &p : pts) cin >> p.f >> p.s;
    vector<pair<int, int>> p2;
    ll ans = n;

    auto dis = [](auto &a, auto &b) {
        return (a.f-b.f)*(a.f-b.f) + (a.s-b.s)*(a.s-b.s);
    };

    for(int i = 0; i < n; i++) {
        for(int j = i+1; j < n; j++) {
            ll d = dis(pts[i], pts[j]);
            if(lp[d] == d) ans++;
            if(d == 2) p2.push_back({i, j});
        }
    }

    for(int i = 0; i < sz(p2); i++) {
        auto [r, s] = p2[i];
        for(int j = 0; j < n; j++) {
            ll d1 = dis(pts[r], pts[j]), d2 = dis(pts[s], pts[j]);
            if(lp[d1]==d1 && lp[d2]==d2) ans++;
        }
    }

    for(int i = 0; i < sz(p2); i++) {
        for(int j = i+1; j < sz(p2); j++) {
            vector<int> tst = {p2[i].f, p2[i].s, p2[j].f, p2[j].s};
            bool ok = 1;
            for(int k = 0; k < 4; k++) {
                for(int l = k+1; l < 4; l++) {
                    ll d = dis(pts[tst[k]], pts[tst[l]]);
                    if(lp[d] != d) ok = 0;
                }
            }

            ans += ok;
        }
    }

    cout << ans;
}

//king of the sun o_O
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    const int N = 10000000;
    lp = vector<int>(N+1);
    vector<int> pr;

    for (int i=2; i <= N; ++i) {
        if (lp[i] == 0) {
            lp[i] = i;
            pr.push_back(i);
        }
        for (int j = 0; i * pr[j] <= N; ++j) {
            lp[i * pr[j]] = pr[j];
            if (pr[j] == lp[i]) {
                break;
            }
        }
    }

    lp[0] = -1;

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
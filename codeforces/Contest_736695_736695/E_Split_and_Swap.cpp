#include<bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
using ld = long double;

#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define f first
#define s second

template <typename T>
struct BIT {
    int n;
    vector<T> tree;
    
    BIT(int n) : n(n), tree(n + 1, 0) {}
    
    void add(int i, T val) {
        for (i++; i <= n; i += i & -i) {
            tree[i] = (tree[i] + val);
            // tree[i] = (tree[i] + val) % mod;
        }
    }
    
    T query(int i) {
        T sum = 0;
        for (i++; i > 0; i -= i & -i) {
            sum = (sum + tree[i]);
            // sum = (sum + tree[i]) % mod;
        }
        return sum;
    }
    
    T query(int l, int r) {
        if (l > r) return 0;
        return query(r) - query(l - 1);
        // return (query(r) - query(l - 1) + mod) % mod;
    }
    
    void set(int i, T val) {
        add(i, val - query(i, i));
    }

    // Returns the smallest index i such that query(i) >= val.
    // Returns n if no such index exists.
    int lower_bound(T val) {
        if (val <= 0) return 0;
        int pos = 0;
        int pw = 1 << (31 - __builtin_clz(n));
        for (; pw > 0; pw >>= 1) {
            if (pos + pw <= n && tree[pos + pw] < val) {
                pos += pw;
                val -= tree[pos];
            }
        }
        return pos;
    }
};

//sukon always reads the entire problem statement.
void solve() {
    int n; cin >> n;
    vector<int> a(2*n); for(int& i : a) cin >> i, i--;
    vector<pair<int, int>> pt(n, {-1, -1});
    for(int i = 0; i < 2*n; i++) {
        if(pt[a[i]].f == -1) pt[a[i]].f = i;
        else pt[a[i]].s = i;
    }

    sort(all(pt));
    BIT<ll> bit(2*n);
    ll ans = 0;
    for(int i = n-1; i >= 0; i--) {
        ans += bit.query(pt[i].s);
        bit.add(pt[i].s, 1);
    }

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
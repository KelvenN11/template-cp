#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

ll gcd(ll a, ll b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return abs(a);
}

ll mulmod(ll a, ll b, ll mod) {
    return (__int128)a * b % mod;
}

ll powmod(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = mulmod(res, a, mod);
        a = mulmod(a, a, mod);
        b >>= 1;
    }
    return res;
}

bool miller_rabin(ll n, ll a) {
    if (n % a == 0) return n == a;
    ll d = n - 1;
    int r = 0;
    while (d % 2 == 0) { d /= 2; r++; }
    ll x = powmod(a, d, n);
    if (x == 1 || x == n - 1) return true;
    for (int i = 0; i < r - 1; i++) {
        x = mulmod(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

bool is_prime(ll n) {
    if (n < 2) return false;
    for (ll a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (!miller_rabin(n, a)) return false;
    }
    return true;
}

ll pollards_rho(ll n) {
    if (n % 2 == 0) return 2;
    if (n <= 3) return n;

    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

    while (true) {
        ll x = rng() % (n - 2) + 2;
        ll y = x;
        ll c = rng() % (n - 1) + 1;
        ll d = 1;

        while (d == 1) {
            x = (mulmod(x, x, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            d = gcd(abs(x - y), n);
        }

        if (d != n) return d;
        // retry with new c
    }
}

void factorize(ll n, vector<ll>& factors) {
    if (n == 1) return;
    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }
    ll d = pollards_rho(n);
    factorize(d, factors);
    factorize(n / d, factors);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cases;
    cin >> cases;

    while (cases--) {
        ll num;
        cin >> num;

        vector<ll> factors;
        factorize(num, factors);
        sort(factors.begin(), factors.end());

        ll bf = 0, ans = 1, cnt = 0;
        for (ll p : factors) {
            if (bf != p) {
                ans *= (cnt + 1);
                cnt = 1;
            } else {
                cnt++;
            }
            bf = p;
        }
        ans *= (cnt + 1);

        cout << ans << "\n";
    }

    return 0;
}

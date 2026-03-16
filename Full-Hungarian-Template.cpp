#include <bits/stdc++.h>
#include <cctype>
using namespace std;

#define fi first
#define se second
#define int long long
#define all(v) v.begin(), v.end()
#define pb push_back
// iota(first, last, 1);

typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll, ll> ii;
typedef pair<string, ii> sii;
typedef pair<int, ii> iii;

const int INF = 3e18;
const long double EPS = 10e-9;
const ll MOD = 1e9 + 7;

struct Hungarian {
    int n, m;              // original dimensions
    int rows, cols;        // internal dimensions after possible transpose
    bool transposed;
    bool maximize_mode;

    vector<vector<int>> original;   // 1-indexed original matrix
    vector<vector<int>> cost;       // 1-indexed internal matrix

    Hungarian(const vector<vector<int>>& a, int _n, int _m, bool maximize = false) {
        n = _n;
        m = _m;
        maximize_mode = maximize;
        transposed = false;
        original = a;

        if (n <= m) {
            rows = n;
            cols = m;
            cost.assign(rows + 1, vector<int>(cols + 1, 0));
            for (int i = 1; i <= rows; i++) {
                for (int j = 1; j <= cols; j++) {
                    cost[i][j] = original[i][j];
                }
            }
        } else {
            transposed = true;
            rows = m;
            cols = n;
            cost.assign(rows + 1, vector<int>(cols + 1, 0));
            for (int i = 1; i <= rows; i++) {
                for (int j = 1; j <= cols; j++) {
                    cost[i][j] = original[j][i];
                }
            }
        }

        if (maximize_mode) {
            for (int i = 1; i <= rows; i++) {
                for (int j = 1; j <= cols; j++) {
                    cost[i][j] = -cost[i][j];
                }
            }
        }
    }

    // returns:
    // first  = optimal cost
    // second = match where match[row] = chosen column (1-indexed)
    pair<int, vector<int>> solve() {
        if (n == 0 || m == 0) {
            return {0, vector<int>()};
        }

        vector<int> u(rows + 1, 0), v(cols + 1, 0);
        vector<int> p(cols + 1, 0), way(cols + 1, 0);

        for (int i = 1; i <= rows; i++) {
            p[0] = i;
            int j0 = 0;

            vector<int> minv(cols + 1, INF);
            vector<char> used(cols + 1, false);

            do {
                used[j0] = true;
                int i0 = p[j0];
                int delta = INF;
                int j1 = 0;

                for (int j = 1; j <= cols; j++) {
                    if (used[j]) continue;

                    int cur = cost[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }

                for (int j = 0; j <= cols; j++) {
                    if (used[j]) {
                        u[p[j]] += delta;
                        v[j] -= delta;
                    } else {
                        minv[j] -= delta;
                    }
                }

                j0 = j1;
            } while (p[j0] != 0);

            do {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0 != 0);
        }

        vector<int> internal_match(rows + 1, 0);
        for (int j = 1; j <= cols; j++) {
            if (p[j] != 0) {
                internal_match[p[j]] = j;
            }
        }

        vector<int> match(n + 1, 0);

        if (!transposed) {
            for (int i = 1; i <= n; i++) {
                match[i] = internal_match[i];
            }
        } else {
            // internal row = original column
            // internal col = original row
            for (int i = 1; i <= rows; i++) {
                int original_col = i;
                int original_row = internal_match[i];
                match[original_row] = original_col;
            }
        }

        int answer = 0;
        for (int i = 1; i <= n; i++) {
            answer += original[i][match[i]];
        }

        return {answer, match};
    }
};

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    /*
    Example:

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> a[i][j];
        }
    }

    Hungarian H1(a, n, m, false); // minimum assignment
    auto res1 = H1.solve();
    cout << res1.fi << '\n';
    for (int i = 1; i <= n; i++) {
        cout << i << " -> " << res1.se[i] << '\n';
    }

    Hungarian H2(a, n, m, true); // maximum assignment
    auto res2 = H2.solve();
    cout << res2.fi << '\n';
    for (int i = 1; i <= n; i++) {
        cout << i << " -> " << res2.se[i] << '\n';
    }
    */

    return 0;
}
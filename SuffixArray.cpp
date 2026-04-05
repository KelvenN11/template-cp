// template from adriel jansen

struct SuffixArray {
    int n;
    vector<int> sa, rank_, lcp, inv;
    vector<vector<int>> sparse;
    vector<int> lg;

    SuffixArray(const string& s) : n(s.size()), sa(n), rank_(n), lcp(n), inv(n) {
        vector<int> tmp(n);
        iota(sa.begin(), sa.end(), 0);
        for (int i = 0; i < n; i++) rank_[i] = s[i];

        auto radix_sort = [&](int k) {
            int mx = *max_element(rank_.begin(), rank_.end()) + 2;
            vector<int> cnt(mx, 0), out(n);
            auto key = [&](int i) { return i + k < n ? rank_[i + k] + 1 : 0; };
            for (int i = 0; i < n; i++) cnt[key(sa[i])]++;
            for (int i = 1; i < mx; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) out[--cnt[key(sa[i])]] = sa[i];
            sa = out;
            fill(cnt.begin(), cnt.end(), 0);
            for (int i = 0; i < n; i++) cnt[rank_[sa[i]]]++;
            for (int i = 1; i < mx; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) out[--cnt[rank_[sa[i]]]] = sa[i];
            sa = out;
        };

        for (int k = 1; k < n; k <<= 1) {
            radix_sort(k);
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                tmp[sa[i]] = tmp[sa[i - 1]];
                if (rank_[sa[i]] != rank_[sa[i - 1]] ||
                    (sa[i] + k < n ? rank_[sa[i] + k] : -1) !=
                    (sa[i - 1] + k < n ? rank_[sa[i - 1] + k] : -1))
                    tmp[sa[i]]++;
            }
            rank_ = tmp;
            if (rank_[sa[n - 1]] == n - 1) break;
        }

        // Kasai's LCP
        for (int i = 0; i < n; i++) inv[sa[i]] = i;
        int h = 0;
        for (int i = 0; i < n; i++) {
            if (inv[i] > 0) {
                int j = sa[inv[i] - 1];
                while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
                lcp[inv[i]] = h;
                if (h) h--;
            } else h = 0;
        }

        // Sparse table on LCP
        int k = __lg(max(n, 1ll)) + 1;
        sparse.assign(k, vector<int>(n));
        lg.resize(n + 1);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        sparse[0] = lcp;
        for (int j = 1; j < k; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                sparse[j][i] = min(sparse[j - 1][i], sparse[j - 1][i + (1 << (j - 1))]);
    }

    int rmq(int l, int r) { // min of lcp[l..r]
        int k = lg[r - l + 1];
        return min(sparse[k][l], sparse[k][r - (1 << k) + 1]);
    }

    // LCP of suffixes starting at positions i and j in original string
    int query_lcp(int i, int j) {
        if (i == j) return n - i;
        int u = inv[i], v = inv[j];
        if (u > v) swap(u, v);
        return rmq(u + 1, v);
    }

    // Count distinct substrings
    long long distinct_substrings() {
        long long total = (long long)n * (n + 1) / 2;
        for (int i = 1; i < n; i++) total -= lcp[i];
        return total;
    }

    // Longest repeated substring (length, position)
    pair<int, int> longest_repeated() {
        int best = 0, pos = 0;
        for (int i = 1; i < n; i++)
            if (lcp[i] > best) { best = lcp[i]; pos = sa[i]; }
        return {best, pos};
    }

    // Compare substrings s[a..a+la) vs s[b..b+lb) lexicographically
    // Returns -1, 0, 1
    int compare(int a, int la, int b, int lb) {
        int common = query_lcp(a, b);
        int minlen = min(la, lb);
        if (common >= minlen) return la < lb ? -1 : la > lb ? 1 : 0;
        return rank_[a] < rank_[b] ? -1 : 1;
    }

    // Find all occurrences of pattern p in string (binary search on SA)
    pair<int, int> find(const string& s, const string& p) {
        int lo = 0, hi = n;
        // lower bound
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (s.compare(sa[mid], min((int)p.size(), n - sa[mid]), p) < 0) lo = mid + 1;
            else hi = mid;
        }
        int lb = lo;
        hi = n;
        // upper bound
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (s.compare(sa[mid], min((int)p.size(), n - sa[mid]), p) <= 0) lo = mid + 1;
            else hi = mid;
        }
        return {lb, lo}; // sa[lb..lo) are all matching positions
    }
};

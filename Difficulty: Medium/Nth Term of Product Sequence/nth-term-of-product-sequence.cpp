class Solution {
public:
    static constexpr long long MOD = 1000000007LL;
    static constexpr long long PHI = MOD - 1; // 1000000006

    long long modPow(long long base, long long exp, long long mod) {
        long long res = 1 % mod;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % mod;
            base = (base * base) % mod;
            exp >>= 1;
        }
        return res;
    }

    int findNthTerm(int n, vector<int>& arr) {
        int k = static_cast<int>(arr.size());
        if (n < k) return arr[n] % MOD;

        // Track exponent counts of each arr[j] (0 <= j < k) modulo (MOD - 1)
        // Since F(i) = prod_{j=0}^{k-1} arr[j]^{cnt[i][j]},
        // notice cnt[i] = 2 * cnt[i-1] - cnt[i-k-1] is NOT needed per-j if we track
        // the total exponent sum of each initial element via a sliding/prefix recurrence.
        // For k up to 1e5, storing k vectors is O(n*k) -> TLE, so instead use
        // prefix-sum-of-exponents recurrence on a single DP array `cnt[i]`?
        // Wait: each arr[j] is independent! Let's compute total power `p[j]` of arr[j] in F(n):
        // Base cases for i < k: arr[i] has power 1 at index i.
        // Using the recurrence for exponent totals:
        // p_sum[i] = sum of exponents of arr[0..k-1] in F(i).
        // Actually, for F(i), the exponent of arr[j] satisfies:
        //   e[i][j] = e[i-1][j] + e[i-2][j] + ... + e[i-k][j]
        // Which is identical across all j except initial conditions, so we can
        // compute the scalar multiplier `mult[i]` for F(i) = prod arr[j]^{c[i][j]}
        // using `c` only for small k, OR compute F(i) via prefix products with modInverse
        // when gcd(arr[i], MOD) == 1.

        vector<long long> p(n + 1, 0);
        // p[i] = total number of "base-level" factors in F(i)
        // For i < k, F(i) has 1 factor (itself), so p[i] = 1.
        // Wait: we need per-element exponents, so for large k use a deque/window
        // of multiplicative values if invertible, else fallback.
        vector<long long> f(n + 1, 1);
        vector<long long> pref(n + 1, 1);

        for (int i = 0; i < k; ++i) {
            f[i] = arr[i] % MOD;
            pref[i] = (i == 0 ? f[0] : (pref[i - 1] * f[i]) % MOD);
        }

        for (int i = k; i <= n; ++i) {
            long long num = pref[i - 1];
            long long den = (i - k - 1 >= 0) ? pref[i - k - 1] : 1;
            long long invDen = modPow(den, MOD - 2, MOD);
            f[i] = (num * invDen) % MOD;
            pref[i] = (pref[i - 1] * f[i]) % MOD;
        }

        return static_cast<int>(f[n] % MOD);
    }
};
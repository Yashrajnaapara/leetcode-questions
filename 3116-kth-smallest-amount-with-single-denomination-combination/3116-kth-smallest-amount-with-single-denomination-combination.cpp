class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        int n = coins.size();
        long long cap = 1LL * (*min_element(coins.begin(), coins.end())) * k;

        int total = 1 << n;
        vector<long long> lcm(total, 1);
        vector<int> bits(total, 0);

        auto lcmCap = [&](long long a, long long b) {
            if (a > cap) return cap + 1;
            long long g = gcd(a, b);
            long long t = a / g;
            if (t > cap / b) return cap + 1;
            long long res = t * b;
            return min(res, cap + 1);
        };

        for (int mask = 1; mask < total; mask++) {
            int lb = mask & -mask;
            int bit = __builtin_ctz(lb);
            int prev = mask ^ lb;
            bits[mask] = bits[prev] + 1;
            lcm[mask] = lcmCap(lcm[prev], coins[bit]);
        }

        auto count = [&](long long x) {
            long long cnt = 0;
            for (int mask = 1; mask < total; mask++) {
                if (lcm[mask] > x) continue;
                if (bits[mask] & 1)
                    cnt += x / lcm[mask];
                else
                    cnt -= x / lcm[mask];
            }
            return cnt;
        };

        long long low = 1, high = cap;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (count(mid) >= k)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};
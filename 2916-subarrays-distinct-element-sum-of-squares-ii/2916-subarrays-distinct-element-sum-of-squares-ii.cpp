class Solution {
    static const int MOD = 1e9 + 7;

    vector<long long> sum, sq, lazy;
    int n;

    void apply(int node, int l, int r, long long val) {
        long long len = r - l + 1;

        // Update sum of squares using the OLD sum.
        sq[node] = (
            sq[node]
            + 2LL * val * sum[node] % MOD
            + val * val % MOD * len % MOD
        ) % MOD;

        // Update sum.
        sum[node] = (sum[node] + val * len) % MOD;

        // Store pending update.
        lazy[node] = (lazy[node] + val) % MOD;
    }

    void push(int node, int l, int r) {
        if (lazy[node] == 0 || l == r)
            return;

        int mid = l + (r - l) / 2;

        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);

        lazy[node] = 0;
    }

    void update(int node, int l, int r,
                int ql, int qr, long long val) {
        if (ql <= l && r <= qr) {
            apply(node, l, r, val);
            return;
        }

        push(node, l, r);

        int mid = l + (r - l) / 2;

        if (ql <= mid)
            update(node * 2, l, mid, ql, qr, val);

        if (qr > mid)
            update(node * 2 + 1, mid + 1, r,
                   ql, qr, val);

        sum[node] = (
            sum[node * 2] + sum[node * 2 + 1]
        ) % MOD;

        sq[node] = (
            sq[node * 2] + sq[node * 2 + 1]
        ) % MOD;
    }

public:
    int sumCounts(vector<int>& nums) {
        n = nums.size();

        sum.assign(4 * n, 0);
        sq.assign(4 * n, 0);
        lazy.assign(4 * n, 0);

        vector<int> last(100001, -1);

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            int prev = last[nums[i]];

            // Increase distinct counts for valid starts.
            update(1, 0, n - 1, prev + 1, i, 1);

            // All subarrays ending at i contribute.
            ans = (ans + sq[1]) % MOD;

            last[nums[i]] = i;
        }

        return ans;
    }
};
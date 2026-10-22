class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int ans = INT_MAX;

        // Case 1: Check rotations of the original array
        int pos = 0;
        while (nums[pos] != 0) {
            pos++;
        }

        bool ok = true;

        for (int i = 0; i < n; i++) {
            if (nums[(pos + i) % n] != i) {
                ok = false;
                break;
            }
        }

        if (ok) {
            ans = min(ans, pos);
            ans = min(ans, n - pos + 2);
        }

        // Case 2: Check rotations of the reversed array
        vector<int> rev = nums;
        reverse(rev.begin(), rev.end());

        int pos2 = 0;
        while (rev[pos2] != 0) {
            pos2++;
        }

        ok = true;

        for (int i = 0; i < n; i++) {
            if (rev[(pos2 + i) % n] != i) {
                ok = false;
                break;
            }
        }

        if (ok) {
            ans = min(ans, pos2 + 1);
            ans = min(ans, n - pos2 + 1);
        }

        return ans == INT_MAX ? -1 : ans;
    }
};
class Solution {
public:
    int digitSum(int x) {
        int sum = 0;

        while (x > 0) {
            sum += x % 10;
            x /= 10;
        }

        return sum;
    }

    int minSwaps(vector<int>& nums) {
        int n = nums.size();

        // Store {digit sum, number}
        vector<pair<int, int>> sorted;

        for (int x : nums) {
            sorted.push_back({digitSum(x), x});
        }

        // Sort by digit sum, then by number
        sort(sorted.begin(), sorted.end());

        // Store each number's target index
        unordered_map<int, int> targetIndex;

        for (int i = 0; i < n; i++) {
            targetIndex[sorted[i].second] = i;
        }

        vector<bool> visited(n, false);
        int swaps = 0;

        for (int i = 0; i < n; i++) {
            // Already visited or already in the correct position
            if (visited[i] || targetIndex[nums[i]] == i) {
                continue;
            }

            int cycleLength = 0;
            int j = i;

            // Traverse the cycle
            while (!visited[j]) {
                visited[j] = true;

                j = targetIndex[nums[j]];
                cycleLength++;
            }

            // A cycle of length k needs k - 1 swaps
            swaps += cycleLength - 1;
        }

        return swaps;
    }
};
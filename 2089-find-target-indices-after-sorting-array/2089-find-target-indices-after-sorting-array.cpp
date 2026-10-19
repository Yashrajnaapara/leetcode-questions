class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int smaller = 0;
        int count = 0;

        for (int x : nums) {
            if (x < target)
                smaller++;

            if (x == target)
                count++;
        }

        vector<int> ans;

        for (int i = 0; i < count; i++) {
            ans.push_back(smaller + i);
        }

        return ans;
    }
};
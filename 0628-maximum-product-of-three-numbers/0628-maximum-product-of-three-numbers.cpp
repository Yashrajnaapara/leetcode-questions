class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        int fir = INT_MIN, sec = INT_MIN, thir = INT_MIN;
        int small1 = INT_MAX, small2 = INT_MAX;

        for (int i = 0; i < nums.size(); i++) {

            // Three largest numbers
            if (nums[i] >= fir) {
                thir = sec;
                sec = fir;
                fir = nums[i];
            }
            else if (nums[i] >= sec) {
                thir = sec;
                sec = nums[i];
            }
            else if (nums[i] > thir) {
                thir = nums[i];
            }

            // Two smallest numbers
            if (nums[i] <= small1) {
                small2 = small1;
                small1 = nums[i];
            }
            else if (nums[i] < small2) {
                small2 = nums[i];
            }
        }

        return max(fir * sec * thir, fir * small1 * small2);
    }
};
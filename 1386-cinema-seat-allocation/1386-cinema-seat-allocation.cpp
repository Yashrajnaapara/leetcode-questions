class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        
        // Store reserved seats for only the rows that actually have reservations
        unordered_map<int, int> mp;
        
        for (auto &seat : reservedSeats) {
            int row = seat[0];
            int col = seat[1];
            
            // Use bitmask: bit col represents whether that seat is reserved
            mp[row] |= (1 << col);
        }
        
        // Every completely empty row can accommodate 2 families
        int ans = 2 * n;
        
        // Process only rows having reserved seats
        for (auto &[row, mask] : mp) {
            
            // This row was counted as 2 families initially.
            // We will calculate its actual number and adjust ans.
            
            bool left = true;
            bool middle = true;
            bool right = true;
            
            // Check seats 2,3,4,5
            for (int s = 2; s <= 5; s++) {
                if (mask & (1 << s)) {
                    left = false;
                    break;
                }
            }
            
            // Check seats 4,5,6,7
            for (int s = 4; s <= 7; s++) {
                if (mask & (1 << s)) {
                    middle = false;
                    break;
                }
            }
            
            // Check seats 6,7,8,9
            for (int s = 6; s <= 9; s++) {
                if (mask & (1 << s)) {
                    right = false;
                    break;
                }
            }
            
            int families = 0;
            
            if (left && right) {
                // Can place two groups
                families = 2;
            }
            else if (left || middle || right) {
                // Can place one group
                families = 1;
            }
            
            // We initially counted this row as 2.
            // Replace that with its actual value.
            ans -= 2;
            ans += families;
        }
        
        return ans;
    }
};
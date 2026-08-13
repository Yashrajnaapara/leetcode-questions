class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> ans;
        int n = nums1.size();
        int m = nums2.size();
        int i = 0;
        int j = 0;
        while(i<n && j<m){
            if(nums1[i]<=nums2[j]){
                ans.push_back(nums1[i]);
                i++;
            }
            else{
                ans.push_back(nums2[j]);
                j++;

            }
        
        }
        while(i<n){
            ans.push_back(nums1[i]);
            i++;
        }
        while(j<m){
            ans.push_back(nums2[j]);
            j++;

        }
        int position=  ans.size();
        double mediam;
        if(ans.size()%2==0)mediam = (ans[position/2.0] + ans[(position/2.0)-1])/2.0;
        else{mediam =  ans[position/2.0];}
        return mediam;
        
    }
};
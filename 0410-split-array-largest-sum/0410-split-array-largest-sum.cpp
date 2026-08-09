class Solution {
private:
    int fun(vector<int> &nums,int mid){
        int stu = 1;
        int nums_k = 0;
        for(int i=0;i<nums.size();i++){
            if(nums_k+nums[i]<=mid){
                nums_k += nums[i];
            }
            else{
                stu++;
                nums_k = nums[i];
            }
        }
        return stu;
    }
public:
    int splitArray(vector<int>& nums, int k) {
        int low = *max_element(nums.begin(),nums.end());
        int high = accumulate(nums.begin(),nums.end(),0LL);
        while(low<=high){
            int mid = low +(high-low)/2;
            int no_student = fun(nums,mid);
            if(no_student>k)low = mid+1;
            else{
                high = mid-1;
            }

        }
        return low;
        
    }
};
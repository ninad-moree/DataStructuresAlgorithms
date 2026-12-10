/*
    You are given an integer array nums of length n and an integer k.Initially, updated is a copy of nums. In each step, updated is modified using nums. For each index i, 
    independently apply the following rules: If i > 0 and nums[i] > nums[i - 1], increment updated[i] by 1. If i < n - 1 and nums[i] <= nums[i + 1], decrement updated[i] by 1.
    All updates are performed simultaneously, using only the values from the current array nums to determine the changes. After computing the updated array for the current step
    set nums = updated for the next step. Return nums after exactly k steps.

    Example 1:
    Input: nums = [3,1,2,4,2], k = 1
    Output: [3,0,2,5,2]
    Explanation: Initially, updated = nums = [3, 1, 2, 4, 2]. The Step 1 updates are as follows:
    i	nums[i]	  nums[i] > nums[i - 1]	     nums[i] <= nums[i + 1]	    Change	          updated[i]
    0	3	       No left neighbor	         False	                    0	              3
    1	1	       False	                 True	                    -1	              0
    2	2	       True	                     True	                    (+1) + (-1) = 0	  2
    3	4	       True	                     False	                    +1	              5
    4	2	       False	                 No right neighbor	        0	              2
    After Step 1, nums = updated = [3, 0, 2, 5, 2]. Since k = 1, we return [3, 0, 2, 5, 2].
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    void udpateArr(vector<int>& nums, vector<int>& updated) {
        for(int i=0; i<nums.size(); i++) {
            if(i > 0 && nums[i] > nums[i-1])
                updated[i]++;
            if(i < nums.size() - 1 && nums[i] <= nums[i+1])
                updated[i]--;
        }
    }

    vector<int> simulateArray(vector<int>& nums, int k) {
        vector<int> updated = nums;

        while(k--) {
            udpateArr(nums, updated);
            nums = updated;
        }

        return nums;
    }
};
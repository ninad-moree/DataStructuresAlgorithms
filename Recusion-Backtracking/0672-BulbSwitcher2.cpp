/*
    There is a room with n bulbs labeled from 1 to n that all are turned on initially, & four buttons on the wall. Each of the four buttons has a different functionality where:
    Button 1: Flips the status of all the bulbs. Button 2: Flips the status of all the bulbs with even labels (i.e., 2, 4, ...). Button 3: Flips the status of all the bulbs with
    odd labels (i.e., 1, 3, ...). Button 4: Flips the status of all the bulbs with a label j = 3k + 1 where k = 0, 1, 2, ... (i.e., 1, 4, 7, 10, ...).
    You must make exactly presses button presses in total. For each press, you may pick any of the four buttons to press. Given the two integers n and presses, return the number
    of different possible statuses after performing all presses button presses.

    Example 1:
    Input: n = 1, presses = 1
    Output: 2
    Explanation: Status can be: - [off] by pressing button 1 - [on] by pressing button 2
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    void press(int i, int n, vector<int>& bulb) {
        if(i == 1) {
            for(int b=1; b<=n; b++)
                bulb[b] = !bulb[b];
        } else if(i == 2) {
            for(int b=2; b<=n; b+=2)
                bulb[b] = !bulb[b];
        } else if(i == 3) {
            for(int b=1; b<=n; b+=2)
                bulb[b] = !bulb[b];
        } else {
            for(int b=1; b<=n; b+=3)
                bulb[b] = !bulb[b];
        }
    }

    void dfs(int n, int presses, vector<int>& bulb, set<vector<int>>& st) {
        if(presses == 0) {
            st.insert(bulb);
            return;
        }

        for(int i=1; i<=4; i++) {
            press(i, n, bulb);
            dfs(n, presses - 1, bulb, st);
            press(i, n, bulb);
        }
    }

    int flipLights(int n, int presses) {
        n = min(n, 3);
        presses = min(presses, 3);

        vector<int> bulb(n + 1, 1);
        set<vector<int>> st;

        dfs(n, presses, bulb, st);

        int ans = st.size();

        return ans;
    }
};
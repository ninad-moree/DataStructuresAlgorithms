/*
    You are given an integer array nums. You may perform the following operation any number of times, including zero times: Choose two integers x and y, and replace every 
    occurrence of x in nums with y. Return the minimum number of operations required to transform nums into a palindromic array.

    Example 1:
    Input: nums = [1,2,3,3,1,4]
    Output: 2
    Explanation: One sequence of operations to transform nums into a palindromic array is: Choose x = 1 and y = 4 to transform nums into [4, 2, 3, 3, 4, 4].
    Choose x = 2 and y = 4 to transform nums into [4, 4, 3, 3, 4, 4], which is a palindromic array.
*/

#include<bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> size;
    vector<int> parent;
    int components;

    DSU(int n) {
        size.resize(n+1, 1);
        parent.resize(n+1);
        for(int i=0; i<=n; i++)
            parent[i] = i;
        
        components = n;
    }

    int findUltPar(int u) {
        if(parent[u] == u)
            return u;
        return parent[u] = findUltPar(parent[u]);
    }

    void unionBySize(int u, int v) {
        int ultU = findUltPar(u);
        int ultV = findUltPar(v);

        if(ultU == ultV)
            return;

        components--;

        if(size[ultU] < size[ultV]) {
            parent[ultU] = ultV;
            size[ultV] += size[ultU];
        } else {
            parent[ultV] = ultU;
            size[ultU] += size[ultV];
        }
    }

    int comp() {
        return components;
    }
};

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();

        unordered_map<int, int> mp; // {num -> compressed id}
        for(int i=0; i<n; i++) {
            if(mp.find(nums[i]) == mp.end()) {
                int id = mp.size();
                mp[nums[i]] = id;
            }
        }

        int distinct = mp.size();

        DSU dsu(distinct);

        for(int i=0; i<n / 2; i++) {
            int n1 = mp[nums[i]];
            int n2 = mp[nums[n - i -1]];

            dsu.unionBySize(n1, n2);
        }

        return distinct - dsu.comp();
    }
};
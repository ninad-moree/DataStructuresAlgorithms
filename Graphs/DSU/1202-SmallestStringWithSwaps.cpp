/*
    You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string. You can swap the 
    characters at any pair of indices in the given pairs any number of times. Return the lexicographically smallest string that s can be changed to after using the swaps.

    Example 1:
    Input: s = "dcab", pairs = [[0,3],[1,2]]
    Output: "bacd"
    Explaination: Swap s[0] and s[3], s = "bcad". Swap s[1] and s[2], s = "bacd"
*/

#include<bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> size;
    vector<int> parent;
public:
    DSU(int n) {
        size.resize(n+1, 1);
        parent.resize(n+1);
        
        for(int i=0; i<=n; i++)
            parent[i] = i;
    }

    int findUltParent(int u) {
        if(parent[u] == u)
            return u;
        return parent[u] = findUltParent(parent[u]);
    }

    void unionBySize(int u, int v) {
        int ultU = findUltParent(u);
        int ultV = findUltParent(v);

        if(ultU == ultV)
            return;

        if(size[ultU] < size[ultV]) {
            size[ultV] += size[ultU];
            parent[ultU] = ultV;
        } else {
            size[ultU] += size[ultV];
            parent[ultV] = ultU;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        unordered_map<int, vector<int>> mp; // {ultParent --> {its children (idx)}}

        DSU dsu(n);

        for(auto i : pairs)
            dsu.unionBySize(i[0], i[1]);

        for(int i=0; i<n; i++) {
            int ultPar = dsu.findUltParent(i);
            mp[ultPar].push_back(i);
        }
        
        for(auto i : mp) {
            vector<int> idx = i.second;

            string t = "";
            for(auto j : idx)
                t += s[j];
            
            sort(t.begin(), t.end());

            for(int j=0; j<t.size(); j++)
                s[idx[j]] = t[j];
        }

        return s;
    }
};
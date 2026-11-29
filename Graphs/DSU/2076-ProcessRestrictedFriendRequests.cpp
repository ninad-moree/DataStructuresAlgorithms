/*
    You are given an integer n indicating the number of people in a network. Each person is labeled from 0 to n - 1. You are also given a 0-indexed 2D integer array 
    restrictions, where restrictions[i] = [xi, yi] means that person xi and person yi cannot become friends, either directly or indirectly through other people. Initially, no 
    one is friends with each other. You are given a list of friend requests as a 0-indexed 2D integer array requests, where requests[j] = [uj, vj] is a friend request between 
    person uj and person vj. A friend request is successful if uj and vj can be friends. Each friend request is processed in the given order (i.e., requests[j] occurs before 
    requests[j + 1]), and upon a successful request, uj and vj become direct friends for all future friend requests. Return a boolean array result, where each result[j] is true
    if the jth friend request is successful or false if it is not. Note: If uj and vj are already direct friends, the request is still successful.

    Example 1:
    Input: n = 3, restrictions = [[0,1]], requests = [[0,2],[2,1]]
    Output: [true,false]
    Explanation: Request 0: Person 0 and person 2 can be friends, so they become direct friends. 
    Request 1: Person 2 and person 1 cannot be friends since person 0 and person 1 would be indirect friends (1--2--0).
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
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        int m = requests.size();
        vector<bool> ans(m);

        DSU dsu(n);

        for(int i=0; i<requests.size(); i++) {
            int u = requests[i][0];
            int v = requests[i][1];

            int ultU = dsu.findUltParent(u);
            int ultV = dsu.findUltParent(v);

            if(ultU == ultV) {
                ans[i] = true;
                continue;
            }
            
            bool canMerge = true;
            for(auto j : restrictions) {
                int uj = j[0];
                int vj = j[1];

                int ultUj = dsu.findUltParent(uj);
                int ultVj = dsu.findUltParent(vj);

                if((ultUj == ultU && ultVj == ultV) || (ultUj == ultV && ultVj == ultU)) {
                    canMerge = false;
                    break;
                }
            }

            if(canMerge)
                dsu.unionBySize(u, v);

            ans[i] = canMerge;
        }

        return ans;
    }
};
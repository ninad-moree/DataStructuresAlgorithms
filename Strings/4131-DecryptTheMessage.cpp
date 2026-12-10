/*
    You are given a string s representing an encrypted message consisting of one or more tokens. Each token consists of lowercase English letters, followed by '#' and an 
    integer representing its encryption key. The tokens are separated by single spaces. To decrypt a token, shift each letter backward by the number of positions specified by 
    its key. The alphabet wraps around, so shifting 'a' backward by one position produces 'z'. Return the decrypted message, with the keys removed and the decrypted words in 
    their original order, separated by single spaces.

    Example 1:
    Input: s = "abc#1"
    Output: "zab"
    Explanation: The token "abc#1" has a key of 1, so each letter is shifted backward by one position. The letter 'a' wraps around to 'z', while 'b' and 'c' become 'a' and 'b',
    respectively. Thus, the decrypted message is "zab".
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string decrypt(string s) {
        string str = "";
        int i = 0;

        while(s[i] != '#') {
            str += s[i];
            i++;
        }
        i++;

        string num = "";
        while(i < s.size()) {
            num += s[i];
            i++;
        }

        int n = stoi(num);
        n = n % 26;

        for(int i=0; i<str.size(); i++) 
            str[i] = 'a' + ((str[i] - 'a' - n) % 26 + 26) % 26;
        
        return str;
    }

    string decryptMessage(string s) {
        string ans = "";
        int i = 0;

        while(i < s.size()) {
            string str = "";

            while(s[i] != ' ' && i < s.size()) {
                str += s[i];
                i++;
            }

            ans += decrypt(str);
            ans += " ";
            i++;
        }

        ans.pop_back();

        return ans;
    }
};
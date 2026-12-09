/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: pi[i] = length of the longest proper prefix of s that ends at i (abacaba $\to$ 0010123). compute\_automaton builds aut[i][c] = new match length after reading letter c in state i (lowercase letters).
 * Time: O(n), automaton O(26n)
 */
#pragma once

vector<int> prefix_function(string s) {
    int n = (int)s.length();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

void compute_automaton(string s, vector<vector<int>>& aut){
    int n = s.size();
    vector<int> pi = prefix_function(s);
    aut.assign(n, vector<int>(26));  // 
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
            if (i > 0 && 'a' + c != s[i]) aut[i][c] = aut[pi[i-1]][c];
            else aut[i][c] = i + ('a' + c == s[i]);
        }
    }
}

/* 
    R[i] stores the radius of the longest palindrome at that pos i.
    radius = (len+1)/2
    requires 2*N+1 centres

    if input string is TREE, the string that should be passed to manacher should be
    $T$R$E$E$ -> to account for palindromes of both even and odd length.
    even len palin have centres between 2 chars.
*/
vector<int> manacher(string &S){
    vector<int> R(S.size());
    int i = 0, j = 0;
    while (i < S.size()) {
        while (i-j >= 0 && i+j < S.size() && S[i-j] == S[i+j]) ++j;
        R[i] = j;
        int k = 1;
        while (i-k >= 0 && k+R[i-k] < j) R[i+k] = R[i-k], ++k;
        i += k; j -= k;
    }
    return R;
}

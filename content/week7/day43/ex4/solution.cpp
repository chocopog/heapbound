#include <vector>
using namespace std;

long long solve(int n, vector<long long>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != 0) return memo[n];
    memo[n] = solve(n - 1, memo) + solve(n - 2, memo);
    return memo[n];
}

long long ways(int n) {
    vector<long long> memo(n + 1, 0);
    return solve(n, memo);
}

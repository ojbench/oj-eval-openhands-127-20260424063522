
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // For interval DP, we'll use the technique of adding dummy cards at the beginning and end
    // This handles edge cases when burning the first or last card
    vector<int> cards;
    cards.push_back(1); // dummy card with value 1 at the beginning
    for (int i = 0; i < n; i++) {
        cards.push_back(a[i]);
    }
    cards.push_back(1); // dummy card with value 1 at the end
    
    // dp[i][j] represents the maximum value we can get from burning cards in the interval (i, j)
    // where i and j are the indices of the dummy cards that remain
    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));
    
    // We'll fill the dp table for intervals of increasing length
    // Length represents the number of actual cards in the interval (excluding the boundary dummy cards)
    for (int len = 1; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            // Try burning each card k in the interval [i, j] as the last card
            for (int k = i; k <= j; k++) {
                // When burning card k, the value is cards[i-1] * cards[k] * cards[j+1]
                // because cards[i-1] and cards[j+1] are the boundary cards that remain
                long long value = dp[i][k-1] + dp[k+1][j] + (long long)cards[i-1] * cards[k] * cards[j+1];
                dp[i][j] = max(dp[i][j], value);
            }
        }
    }
    
    // The answer is the maximum value for the entire interval [1, n]
    cout << dp[1][n] << endl;
    
    return 0;
}

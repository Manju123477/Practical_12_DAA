#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int tsp(int mask, int pos, vector<vector<int> > &cost, vector<vector<int> > &dp) {
    int n = cost.size();

    if (mask == (1 << n) - 1) {
        return cost[pos][0];
    }

    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;

    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = cost[pos][city] + tsp(mask | (1 << city), city, cost, dp);
            ans = min(ans, newAns);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    int n;
    cout << "Enter number of cities: ";
    if (!(cin >> n) || n <= 1) {
        cerr << "Invalid input. Number of cities must be greater than 1.\n";
        return 1;
    }

    vector<vector<int> > cost(n, vector<int>(n));

    cout << "Enter cost matrix (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(cin >> cost[i][j]) || cost[i][j] < 0) {
                cerr << "Invalid input. Costs must be non-negative integers.\n";
                return 1;
            }
        }
    }

    vector<vector<int> > dp(1 << n, vector<int>(n, -1));

    int minCost = tsp(1, 0, cost, dp);

    cout << "Minimum cost to visit all cities and return to start: " << minCost << "\n";

    return 0;
}

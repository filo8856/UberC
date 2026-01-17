long maxRevenue(vector<vector<int>>& a, int k) {
    int n = a.size(), m = a[0].size();
    const long NEG = -1e18;

    vector<vector<long>> dp(m, vector<long>(k+1, NEG)),
                         ndp(m, vector<long>(k+1, NEG));

    dp[0][0] = 0;
    if (k > 0) dp[0][1] = a[0][0];

    for (int i = 0; i < n; i++) {
        if (i > 0) {
            // reset on moving down
            for (int j = 0; j < m; j++)
                fill(ndp[j].begin(), ndp[j].end(), NEG);

            for (int j = 0; j < m; j++) {
                for (int c = 0; c <= k; c++) {
                    if (dp[j][c] == NEG) continue;
                    ndp[j][0] = max(ndp[j][0], dp[j][c]);               // skip
                    if (k > 0) ndp[j][1] = max(ndp[j][1], dp[j][c] + a[i][j]); // take
                }
            }
            dp.swap(ndp);
        }

        // move right
        for (int j = 1; j < m; j++) {
            for (int c = 0; c <= k; c++) {
                dp[j][c] = max(dp[j][c], dp[j-1][c]); // skip
                if (c > 0)
                    dp[j][c] = max(dp[j][c], dp[j-1][c-1] + a[i][j]); // take
            }
        }
    }

    return *max_element(dp[m-1].begin(), dp[m-1].end());
}

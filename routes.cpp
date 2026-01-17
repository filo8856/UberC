#include <bits/stdc++.h>
using namespace std;

// rename variables and use long
long countSprecialSegments(string s) {
    int n = s.length();
    vector<int> vowelCount(n + 1, 0);
    auto isVowel = [](char c) {
        return c=='a'||c=='e'||c=='i'||c=='o'||c=='u';
    };
    for (int i = 0; i < n; i++) {
        vowelCount[i + 1] = vowelCount[i] + (isVowel(s[i]) ? 1 : 0);
    }
    string t = "#";
    for (char c : s) {
        t += c;
        t += "#";
    }

    int m = t.length();
    vector<int> dp(m, 0);
    int center = 0, right = 0;
    int ans = 0;
    for (int i = 0; i < m; i++) {
        int mirror = 2 * center - i;
        if (i < right)
            dp[i] = min(right - i, dp[mirror]);

        while (i + dp[i] + 1 < m &&
               i - dp[i] - 1 >= 0 &&
               t[i + dp[i] + 1] == t[i - dp[i] - 1]) {
            dp[i]++;
        }

        if (i + dp[i] > right) {
            center = i;
            right = i + dp[i];
        }
        for (int k = 1; k <= dp[i]; k++) {
            int l = (i - k) / 2;
            int r = (i + k) / 2 - 1;
            if (l <= r && vowelCount[r + 1] - vowelCount[l] > 0) {
                ans++;
            }
        }
    }

    return ans;
}

int32_t main()
{
    cout << fixed << setprecision(10);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, i, j, n, k, m;
    T=1;
    string s;
    cin >> T;
    while (T--)
    {
        cin >> n;
        vector<int> a(n);
        for (i = 0; i < n; i++)
        {
            cin >> a[i];
        }
    }
    return 0;
}
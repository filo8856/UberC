int countSubstrings(string s)
{
    int n = s.size();
    auto v = [&](char c)
    { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };

    vector<int> L(n, -1), R(n, n);
    for (int i = 0, l = -1; i < n; i++)
    {
        if (v(s[i]))
            l = i;
        L[i] = l;
    }
    for (int i = n - 1, r = n; i >= 0; i--)
    {
        if (v(s[i]))
            r = i;
        R[i] = r;
    }

    string t = "#";
    for (char c : s)
        t += c, t += "#";
    int m = t.size(), c = 0, r = 0;
    vector<int> p(m);
    long long ans = 0;

    for (int i = 0; i < m; i++)
    {
        if (i < r)
            p[i] = min(r - i, p[2 * c - i]);
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < m && t[i - p[i] - 1] == t[i + p[i] + 1])
            p[i]++;
        if (i + p[i] > r)
            c = i, r = i + p[i];

        int tot = (p[i] + 1) / 2;
        int l = i / 2, rr = (i - 1) / 2;
        int d = min(l - L[l], R[rr] - rr);
        int bad = (min(p[i], 2 * d - 1) + 1) / 2;
        ans += tot - bad;
    }
    return ans;
}

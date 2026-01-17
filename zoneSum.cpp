#include <bits/stdc++.h>
using namespace std;

vector<long> zoneSum(
    vector<int> parents,
    vector<int> startZone,
    vector<int> resolutionJump
) {
    int n = parents.size();
    int q = startZone.size();

    const int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(n, -1));

    // Base ancestors
    for (int i = 0; i < n; i++) {
        up[0][i] = parents[i];
    }

    // Binary lifting table
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < n; i++) {
            if (up[j - 1][i] != -1)
                up[j][i] = up[j - 1][up[j - 1][i]];
        }
    }

    vector<long> result;

    // Process each query
    for (int i = 0; i < q; i++) {
        int curr = startZone[i];
        int jump = resolutionJump[i];
        long sum = 0;

        while (curr != -1) {
            sum += curr;

            int temp = curr;
            int k = jump;
            for (int b = 0; b < LOG; b++) {
                if (k & (1 << b)) {
                    if (temp == -1) break;
                    temp = up[b][temp];
                }
            }
            curr = temp;
        }

        result.push_back(sum);
    }

    return result;
}

int32_t main()
{
    cout << fixed << setprecision(10);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, i, j, n, k, m;
    T=1;
    string s;
    //cin >> T;
    while (T--)
    {
        cin >> n;
        vector<int> a(n);
        for (i = 0; i < n; i++)
        {
            cin >> a[i];
        }
        vector<int> start(3),res(3);
        for(i=0;i<3;i++)
        {
            cin>>start[i];
        }
        for(i=0;i<3;i++)
        {
            cin>>res[i];
        }
        vector<long> ans=zoneSum(a,start,res);
        for(auto x:ans)
        {
            cout<<x<<" ";
        }
        cout<<endl;
    }
    return 0;
}
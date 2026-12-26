class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();

        vector<pair<int, int>> v;

        for (int i = 0; i < n; i++) {
            v.push_back({arr[i], i});
        }

        sort(v.begin(), v.end());

        int ans = 1;

        for (int i = 1; i < n - 1; i++) {
            if (v[i].second > v[i - 1].second &&
                v[i].second > v[i + 1].second) {
                ans++;
            }
        }

        return ans;
    }
};
class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = static_cast<int>(arr.size());
        deque<int> dq; // indices maintaining decreasing arr values
        long long windowSum = 0;
        long long budget = k;
        int left = 0;
        int ans = 0;

        for (int right = 0; right < n; ++right) {
            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }
            dq.push_back(right);
            windowSum += arr[right];

            while (!dq.empty()) {
                long long len = right - left + 1;
                long long maxVal = arr[dq.front()];
                long long needed = maxVal * len - windowSum;
                if (needed <= budget) break;

                windowSum -= arr[left];
                ++left;
                if (!dq.empty() && dq.front() < left) {
                    dq.pop_front();
                }
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};
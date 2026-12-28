class Solution {
public:
    int subarrayRanges(vector<int>& arr) {
        int n = arr.size();
        vector<int> left(n), right(n);
        stack<int> st;

        long long sumMin = 0, sumMax = 0;

        // 1. Contribution as minimum
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.top()] >= arr[i]) st.pop();
            left[i] = st.empty() ? (i + 1) : (i - st.top());
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.top()] > arr[i]) st.pop();
            right[i] = st.empty() ? (n - i) : (st.top() - i);
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = 0; i < n; ++i) {
            sumMin += 1LL * arr[i] * left[i] * right[i];
        }

        // 2. Contribution as maximum
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.top()] <= arr[i]) st.pop();
            left[i] = st.empty() ? (i + 1) : (i - st.top());
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.top()] < arr[i]) st.pop();
            right[i] = st.empty() ? (n - i) : (st.top() - i);
            st.push(i);
        }

        for (int i = 0; i < n; ++i) {
            sumMax += 1LL * arr[i] * left[i] * right[i];
        }

        return static_cast<int>(sumMax - sumMin);
    }
};
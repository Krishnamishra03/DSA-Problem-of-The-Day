class Solution {
public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> freq;
        int maxFreq = 0;

        for (int x : arr) {
            freq[x]++;
            if (freq[x] > maxFreq) {
                maxFreq = freq[x];
            }
        }

        return maxFreq;
    }
};
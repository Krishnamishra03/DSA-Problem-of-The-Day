class Solution {
public:
    vector<int> rotation(int n) {
        vector<int> ans(n);
        vector<int> bit(n + 1, 0);

        auto add = [&](int idx, int val) {
            for (; idx <= n; idx += idx & -idx)
                bit[idx] += val;
        };

        auto findKth = [&](int k) {
            int idx = 0;
            int mask = 1 << 17; // 2^17 = 131072 > 100000
            for (; mask > 0; mask >>= 1) {
                int next = idx + mask;
                if (next <= n && bit[next] < k) {
                    idx = next;
                    k -= bit[next];
                }
            }
            return idx + 1;
        };

        // Shuru mein saare positions (1 to n) empty hain
        for (int i = 1; i <= n; i++) {
            add(i, 1);
        }

        int pos = 0; // 0-indexed count of remaining cards before current card
        int rem = n;

        for (int k = 1; k <= n; k++) {
            // k steps aage move karo
            pos = (pos + k) % rem;
            // (pos + 1)-th available slot nikalo
            int slot = findKth(pos + 1);
            ans[slot - 1] = k;
            add(slot, -1); // Slot ko occupied mark karo
            rem--;
        }

        return ans;
    }
};
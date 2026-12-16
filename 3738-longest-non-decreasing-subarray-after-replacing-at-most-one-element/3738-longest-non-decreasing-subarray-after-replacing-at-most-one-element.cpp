class Solution {
public:
    int longestSubarray(std::vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        std::vector<int> pref(n, 1);
        std::vector<int> suff(n, 1);

        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                pref[i] = pref[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            ans = std::max(ans, pref[i]);
            if (i > 0) {
                ans = std::max(ans, pref[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = std::max(ans, suff[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = std::max(ans, pref[i - 1] + 1 + suff[i + 1]);
            }
        }

        return ans;
    }
};
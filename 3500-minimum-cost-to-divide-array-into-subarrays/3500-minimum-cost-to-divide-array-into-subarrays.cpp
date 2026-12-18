class Solution {
public:
    long long minimumCost(std::vector<int>& nums, std::vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> pref_nums(n), pref_cost(n);

        for (int i = 0; i < n; ++i) {
            pref_nums[i] = nums[i] + (i > 0 ? pref_nums[i - 1] : 0);
            pref_cost[i] = cost[i] + (i > 0 ? pref_cost[i - 1] : 0);
        }

        long long total_cost = pref_cost[n - 1];
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; --i) {
            long long prev_cost = (i > 0 ? pref_cost[i - 1] : 0);
            for (int j = i; j < n; ++j) {
                long long cur_cost = pref_cost[j] - prev_cost;
                long long penalty = static_cast<long long>(k) * (total_cost - pref_cost[j]);
                long long val = (pref_nums[j] + k) * cur_cost + penalty + dp[j + 1];
                if (val < dp[i]) {
                    dp[i] = val;
                }
            }
        }

        return dp[0];
    }
};
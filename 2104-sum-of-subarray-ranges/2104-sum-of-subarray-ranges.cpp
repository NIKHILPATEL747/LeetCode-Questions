#include <stack>
#include <vector>

class Solution {
public:
    long long subArrayRanges(std::vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        std::vector<int> prev_less(n), next_less_eq(n);
        std::vector<int> prev_greater(n), next_greater_eq(n);
        std::stack<int> st;

        for (int i = 0; i < n; ++i) {
            while (!st.empty() && nums[st.top()] >= nums[i]) {
                st.pop();
            }
            prev_less[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) {
            st.pop();
        }

        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && nums[st.top()] > nums[i]) {
                st.pop();
            }
            next_less_eq[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        while (!st.empty()) {
            st.pop();
        }

        for (int i = 0; i < n; ++i) {
            while (!st.empty() && nums[st.top()] <= nums[i]) {
                st.pop();
            }
            prev_greater[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) {
            st.pop();
        }

        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && nums[st.top()] < nums[i]) {
                st.pop();
            }
            next_greater_eq[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long sum_min = 0;
        long long sum_max = 0;

        for (int i = 0; i < n; ++i) {
            long long min_count = static_cast<long long>(i - prev_less[i]) * (next_less_eq[i] - i);
            long long max_count = static_cast<long long>(i - prev_greater[i]) * (next_greater_eq[i] - i);
            sum_min += min_count * nums[i];
            sum_max += max_count * nums[i];
        }

        return sum_max - sum_min;
    }
};
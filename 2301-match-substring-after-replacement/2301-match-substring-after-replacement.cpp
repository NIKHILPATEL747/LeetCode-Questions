class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        if (m > n) return false;

        bool canReplace[128][128] = {false};
        for (const auto& pair : mappings) {
            canReplace[static_cast<unsigned char>(pair[0])][static_cast<unsigned char>(pair[1])] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                char from = sub[j];
                char to = s[i + j];
                if (from != to && !canReplace[static_cast<unsigned char>(from)][static_cast<unsigned char>(to)]) {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};
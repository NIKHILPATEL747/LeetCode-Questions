

class Solution {
public:
    bool possiblyEquals(std::string s1, std::string s2) {
        n1 = static_cast<int>(s1.size());
        n2 = static_cast<int>(s2.size());
        visited.clear();
        return dfs(s1, s2, 0, 0, 0);
    }

private:
    int n1 = 0;
    int n2 = 0;
    std::unordered_set<long long> visited;

    static long long pack(int i, int j, int diff) {
        return (static_cast<long long>(i) << 32) |
               (static_cast<long long>(j) << 16) |
               static_cast<unsigned short>(diff + 2000);
    }

    bool dfs(const std::string& s1, const std::string& s2, int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        long long key = pack(i, j, diff);
        if (visited.count(key)) {
            return false;
        }

        if (i < n1 && std::isdigit(static_cast<unsigned char>(s1[i]))) {
            int val = 0;
            for (int k = i; k < n1 && k < i + 3 && std::isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    return true;
                }
            }
        } else if (j < n2 && std::isdigit(static_cast<unsigned char>(s2[j]))) {
            int val = 0;
            for (int k = j; k < n2 && k < j + 3 && std::isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    return true;
                }
            }
        } else {
            if (diff == 0) {
                if (i < n1 && j < n2 && s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0)) {
                    return true;
                }
            } else if (diff > 0) {
                if (j < n2 && dfs(s1, s2, i, j + 1, diff - 1)) {
                    return true;
                }
            } else {
                if (i < n1 && dfs(s1, s2, i + 1, j, diff + 1)) {
                    return true;
                }
            }
        }

        visited.insert(key);
        return false;
    }
};
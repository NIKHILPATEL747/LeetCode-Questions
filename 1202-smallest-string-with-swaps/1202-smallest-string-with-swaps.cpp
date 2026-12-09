class Solution {
    vector<int> parent, sz;

    int findSet(int x) {
        if (parent[x] == x) return x;
        return parent[x] = findSet(parent[x]);
    }

    void unite(int a, int b) {
        a = findSet(a);
        b = findSet(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        parent.resize(n);
        sz.assign(n, 1);
        for (int i = 0; i < n; ++i) parent[i] = i;

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<char>> groups;
        groups.reserve(n);
        for (int i = 0; i < n; ++i) {
            groups[findSet(i)].push_back(s[i]);
        }

        for (auto& [root, chars] : groups) {
            sort(chars.rbegin(), chars.rend());
        }

        string ans(n, ' ');
        for (int i = 0; i < n; ++i) {
            auto& chars = groups[findSet(i)];
            ans[i] = chars.back();
            chars.pop_back();
        }
        return ans;
    }
};
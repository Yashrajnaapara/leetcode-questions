class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        vector<vector<int>> tree(n);
        for (int i = 1; i < n; i++) {
            tree[parent[i]].push_back(i);
        }

        vector<int> newParent = parent;
        vector<int> last(26, -1);

        function<void(int)> dfs1 = [&](int u) {
            int c = s[u] - 'a';

            int prev = last[c];

            if (prev != -1) {
                newParent[u] = prev;
            }

            last[c] = u;

            for (int v : tree[u]) {
                dfs1(v);
            }

            last[c] = prev; // Backtrack
        };

        dfs1(0);

        // Build the modified tree
        vector<vector<int>> newTree(n);
        for (int i = 1; i < n; i++) {
            newTree[newParent[i]].push_back(i);
        }

        // Calculate subtree sizes
        vector<int> ans(n, 1);

        function<void(int)> dfs2 = [&](int u) {
            for (int v : newTree[u]) {
                dfs2(v);
                ans[u] += ans[v];
            }
        };

        dfs2(0);

        return ans;
    }
};
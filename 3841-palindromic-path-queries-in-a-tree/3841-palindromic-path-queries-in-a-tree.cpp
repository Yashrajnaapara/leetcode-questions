
class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                               string s, vector<string>& queries) {
        vector<vector<int>> adj(n);
        for (auto &e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        int LOG = 1;
        while ((1 << LOG) <= n) LOG++;

        vector<vector<int>> up(n, vector<int>(LOG, 0));
        vector<int> tin(n), tout(n), depth(n, 0);
        vector<int> val(n);
        int timer = 0;

        auto mask = [](char c) {
            return 1 << (c - 'a');
        };

        for (int i = 0; i < n; i++)
            val[i] = mask(s[i]);

        // Iterative DFS to avoid recursion stack overflow.
        vector<pair<int, int>> st;
        st.push_back({0, 0});

        while (!st.empty()) {
            auto [u, state] = st.back();
            st.pop_back();

            if (state == 0) {
                tin[u] = ++timer;
                st.push_back({u, 1});

                for (int v : adj[u]) {
                    if (v == up[u][0] && u != 0) continue;
                    if (u == 0 && v == 0) continue;

                    up[v][0] = u;
                    depth[v] = depth[u] + 1;

                    for (int j = 1; j < LOG; j++)
                        up[v][j] = up[up[v][j - 1]][j - 1];

                    st.push_back({v, 0});
                }
            } else {
                tout[u] = timer;
            }
        }

        // Fenwick Tree with XOR range updates and point queries.
        vector<int> bit(n + 2, 0);

        auto add = [&](int idx, int x) {
            for (; idx <= n; idx += idx & -idx)
                bit[idx] ^= x;
        };

        auto get = [&](int idx) {
            int res = 0;
            for (; idx > 0; idx -= idx & -idx)
                res ^= bit[idx];
            return res;
        };

        for (int u = 0; u < n; u++) {
            add(tin[u], val[u]);
            add(tout[u] + 1, val[u]);
        }

        auto isAncestor = [&](int u, int v) {
            return tin[u] <= tin[v] && tout[v] <= tout[u];
        };

        auto lca = [&](int u, int v) {
            if (isAncestor(u, v)) return u;
            if (isAncestor(v, u)) return v;

            for (int j = LOG - 1; j >= 0; j--) {
                if (!isAncestor(up[u][j], v))
                    u = up[u][j];
            }
            return up[u][0];
        };

        vector<bool> ans;

        for (string &q : queries) {
            string type;
            stringstream ss(q);
            int u, v;
            ss >> type >> u;

            if (type == "update") {
                char c;
                ss >> c;

                int newMask = mask(c);
                int delta = val[u] ^ newMask;

                add(tin[u], delta);
                add(tout[u] + 1, delta);

                val[u] = newMask;
            } else {
                ss >> v;

                int w = lca(u, v);
                int pathMask = get(tin[u]) ^ get(tin[v]) ^ val[w];

                ans.push_back((pathMask & (pathMask - 1)) == 0);
            }
        }

        return ans;
    }
};

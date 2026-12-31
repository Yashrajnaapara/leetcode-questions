class Solution {
private:
    bool dfsCheck(int node, vector<vector<int>>& graph, vector<int>& vis,
                  vector<int>& pathvis, vector<int>& check) {
        vis[node] = 1;
        pathvis[node] = 1;
        for (auto it : graph[node]) {
            if (!vis[it]) {
                if (dfsCheck(it, graph, vis, pathvis, check) == true) {
                    check[node] = 0;
                    return true;
                }
            } else if (pathvis[it]) {
                check[node] = 0;
                return true;
            }
        }
        pathvis[node] = 0;
        check[node] = 1;
        return false;
    }

public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int V = graph.size();
        vector<int> ans;
        vector<int> check(V,0);
        vector<int> vis(V, 0);
        vector<int> pathvis(V, 0);
        for (int i = 0; i < V; i++) {
            if(!vis[i]){
                dfsCheck(i, graph, vis, pathvis, check);

            }
        }
        for (int i=0;i<V;i++) {
            if (check[i] == 1) {
                ans.push_back(i);
            }
        }
        sort(ans.begin(),ans.end());
        return ans;
    }
};
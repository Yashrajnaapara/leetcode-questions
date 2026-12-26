class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int V = graph.size();
        queue<int> q;
        vector<int> color(V, -1);
        for (int i = 0; i < V; i++) {
            if (color[i] == -1) {
                q.push(i);
                color[i] = 0;

                // BFS here
            }
            while (!q.empty()) {
                int node = q.front();
                q.pop();
                for (auto it : graph[node]) {
                    if (color[it] == -1) {
                        color[it] = !color[node];
                        q.push(it);

                    } 
                    else if (color[it] == color[node]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }
};

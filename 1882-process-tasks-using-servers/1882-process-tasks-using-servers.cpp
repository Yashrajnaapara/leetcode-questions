
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        int n = servers.size();
        int m = tasks.size();

        // Available: {weight, server_index}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > available;

        // Busy: {free_time, weight, server_index}
        priority_queue<
            tuple<long long, int, int>,
            vector<tuple<long long, int, int>>,
            greater<tuple<long long, int, int>>
        > busy;

        // Initially, all servers are available
        for (int i = 0; i < n; i++) {
            available.push({servers[i], i});
        }

        vector<int> ans(m);
        long long currentTime = 0;

        for (int i = 0; i < m; i++) {

            // Task i arrives at second i
            currentTime = max(currentTime, (long long)i);

            // Move all servers that have finished into available
            while (!busy.empty() &&
                   get<0>(busy.top()) <= currentTime) {

                auto [freeTime, weight, idx] = busy.top();
                busy.pop();

                available.push({weight, idx});
            }

            // If no server is available, wait for the next one
            if (available.empty()) {
                currentTime = get<0>(busy.top());

                // Release all servers becoming free at this time
                while (!busy.empty() &&
                       get<0>(busy.top()) <= currentTime) {

                    auto [freeTime, weight, idx] = busy.top();
                    busy.pop();

                    available.push({weight, idx});
                }
            }

            // Select the best available server
            auto [weight, idx] = available.top();
            available.pop();

            ans[i] = idx;

            // Server becomes free after processing this task
            busy.push({
                currentTime + tasks[i],
                weight,
                idx
            });
        }

        return ans;
    }
};

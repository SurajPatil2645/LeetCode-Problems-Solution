class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemInDeg(n, 0);

        vector<vector<int>> groupAdj(nextGroupId);
        vector<int> groupInDeg(nextGroupId, 0);

        for (int v = 0; v < n; ++v) {
            for (int u : beforeItems[v]) {
                itemAdj[u].push_back(v);
                itemInDeg[v]++;

                int gu = group[u];
                int gv = group[v];
                if (gu != gv) {
                    groupAdj[gu].push_back(gv);
                    groupInDeg[gv]++;
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& adj, vector<int> inDeg, int totalNodes) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < totalNodes; ++i) {
                if (inDeg[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(totalNodes);
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                order.push_back(curr);

                for (int nxt : adj[curr]) {
                    if (--inDeg[nxt] == 0) {
                        q.push(nxt);
                    }
                }
            }

            if (static_cast<int>(order.size()) != totalNodes) {
                return {};
            }
            return order;
        };

        vector<int> groupOrder = topoSort(groupAdj, groupInDeg, nextGroupId);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(itemAdj, itemInDeg, n);
        if (itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(nextGroupId);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
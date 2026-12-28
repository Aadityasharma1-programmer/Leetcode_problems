
class BIT {
public:
    int n;
    vector<int> tree;

    BIT(int n) {
        this->n = n;
        tree.assign(n + 1, 0);
    }

    void update(int i, int val) {
        i++;

        while(i <= n) {
            tree[i] ^= val;
            i += i & -i;
        }
    }

    int query(int i) {
        i++;
        int ans = 0;

        while(i > 0) {
            ans ^= tree[i];
            i -= i & -i;
        }

        return ans;
    }
};

class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                                string s, vector<string>& queries) {

        vector<vector<int>> adj(n);

        for(auto &e : edges) {
            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int LOG = 1;
        while((1 << LOG) <= n) LOG++;

        vector<int> parent(n), depth(n);
        vector<int> tin(n), tout(n);
        vector<int> rootMask(n);

        int timer = 0;

        // Iterative DFS for Euler Tour
        stack<tuple<int, int, int>> st;
        st.push({0, 0, 0});

        while(!st.empty()) {
            auto [u, p, state] = st.top();
            st.pop();

            if(state == 0) {
                parent[u] = p;

                if(u == 0) {
                    rootMask[u] = 1 << (s[u] - 'a');
                }
                else {
                    rootMask[u] = rootMask[p] ^ (1 << (s[u] - 'a'));
                }

                tin[u] = timer++;

                st.push({u, p, 1});

                for(int i = adj[u].size() - 1; i >= 0; i--) {
                    int v = adj[u][i];

                    if(v != p) {
                        depth[v] = depth[u] + 1;
                        st.push({v, u, 0});
                    }
                }
            }
            else {
                tout[u] = timer - 1;
            }
        }

        // Binary lifting table
        vector<vector<int>> up(LOG, vector<int>(n));

        for(int i = 0; i < n; i++) {
            up[0][i] = parent[i];
        }

        for(int j = 1; j < LOG; j++) {
            for(int i = 0; i < n; i++) {
                up[j][i] = up[j-1][up[j-1][i]];
            }
        }

        // Find LCA
        auto lca = [&](int u, int v) {
            if(depth[u] < depth[v]) swap(u, v);

            int diff = depth[u] - depth[v];

            for(int j = 0; j < LOG; j++) {
                if(diff & (1 << j)) {
                    u = up[j][u];
                }
            }

            if(u == v) return u;

            for(int j = LOG - 1; j >= 0; j--) {
                if(up[j][u] != up[j][v]) {
                    u = up[j][u];
                    v = up[j][v];
                }
            }

            return parent[u];
        };

        BIT bit(n);

        vector<bool> ans;

        for(string q : queries) {
            stringstream ss(q);

            string op;
            int u;

            ss >> op >> u;

            if(op == "update") {
                char c;
                ss >> c;

                int oldMask = 1 << (s[u] - 'a');
                int newMask = 1 << (c - 'a');

                int change = oldMask ^ newMask;

                // Update the complete subtree of u
                bit.update(tin[u], change);

                if(tout[u] + 1 < n) {
                    bit.update(tout[u] + 1, change);
                }

                s[u] = c;
            }
            else {
                int v;
                ss >> v;

                int w = lca(u, v);

                int maskU = rootMask[u] ^ bit.query(tin[u]);
                int maskV = rootMask[v] ^ bit.query(tin[v]);

                int mask = maskU ^ maskV ^ (1 << (s[w] - 'a'));

                ans.push_back(__builtin_popcount(mask) <= 1);
            }
        }

        return ans;
    }
};

# include <bits/stdc++.h>
# define ll long long
# define lll __int128_t
# define ld long double
# define fi first
# define se second
# define pii pair<int, int>
using namespace std;

// this code is from cp-algorithm

struct MCFP {
	// no negative edges
	struct Edge
	{
	    int from, to, capacity, cost;
	    Edge(int from, int to, int capacity, int cost) {
	    	this->from = from;
	    	this->to = to;
	    	this->capacity = capacity;
	    	this->cost = cost;
		}
		
	};
	
	vector<Edge> edges;
	vector<vector<int>> adj, cost, capacity;
	
	const int INF = 1e9;
	
	void shortest_paths(int n, int v0, vector<int>& d, vector<int>& p) {
	    d.assign(n, INF);
	    d[v0] = 0;
	    vector<bool> inq(n, false);
	    queue<int> q;
	    q.push(v0);
	    p.assign(n, -1);
	
	    while (!q.empty()) {
	        int u = q.front();
	        q.pop();
	        inq[u] = false;
	        for (int v : adj[u]) {
	            if (capacity[u][v] > 0 && d[v] > d[u] + cost[u][v]) {
	                d[v] = d[u] + cost[u][v];
	                p[v] = u;
	                if (!inq[v]) {
	                    inq[v] = true;
	                    q.push(v);
	                }
	            }
	        }
	    }
	}
	
	ll min_cost_flow(int N, int K, int s, int t) {
	    adj.assign(N, vector<int>());
	    cost.assign(N, vector<int>(N, 0));
	    capacity.assign(N, vector<int>(N, 0));
	    for (Edge e : edges) {
	    //	cout<< (e.from) << " " << (e.to) << endl;
	        adj[e.from].push_back(e.to);
	        adj[e.to].push_back(e.from);
	        cost[e.from][e.to] = e.cost;
	        cost[e.to][e.from] = -e.cost;
	        capacity[e.from][e.to] = e.capacity;
	    }
	
	    int flow = 0;
	    ll cost = 0;
	    vector<int> d, p;
	    while (flow < K) {
	    //	cout << flow << endl;
	        shortest_paths(N, s, d, p);
	        if (d[t] == INF)
	            break;
			
	        // find max flow on that path
	        int f = K - flow;
	        int cur = t;
	        while (cur != s) {
	            f = min(f, capacity[p[cur]][cur]);
	            cur = p[cur];
	        }
	
	        // apply flow
	        flow += f;
	        cost += f * d[t];
	        
	        cur = t;
	        while (cur != s) {
	            capacity[p[cur]][cur] -= f;
	            capacity[cur][p[cur]] += f;
	            cur = p[cur];
	        }
	    }
	
	    if (flow < K)
	        return -1;
	    else
	        return cost;
	}
	
	void addEdge(int from, int to, int capacity, int cost) {
		edges.push_back(*(new Edge(from, to, capacity, cost)));
	}
	
	MCFP() {
		
	}
};

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	int cases;
	cin>>cases;
	while(cases--) {
		MCFP* maxflow = new MCFP();
		
		int N;
		cin>>N;
		
		// start 0
		// + 1 - N
		// - (N + 1) - 2N
		// 2N + 1 - 3N for connecting to end
		// end 3N + 1
		// index, 3N + 2 ...
		
		for(int i=1;i<=N;i++) {
			maxflow->addEdge(2 * N + i, 3 * N + 1, 1, 0);
		}
		
		for(int i=1;i<=N;i++) {
			maxflow->addEdge(i, 2 * N + i, 1, i);
			if(i + 1 <= N) maxflow->addEdge(i, i + 1, 1e8, 0);
		}
		
		for(int i=N;i>=1;i--) {
			maxflow->addEdge(i + N, 2 * N + i, 1, -i + N);
			if(i - 1 >= 1) maxflow->addEdge(i + N, i + N - 1, 1e8, 0);
		}
		
		int idx = 3 * N + 2;
		for(int i=0;i<N;i++) {
			string S;
			int x;
			cin>>S>>x;
			
			maxflow->addEdge(0, idx, 1, 0);
			maxflow->addEdge(idx, x, 1, -x + N);
			if(x > 1) maxflow->addEdge(idx, x + N - 1, 1, x);
			
			idx++;
		}
		
		cout << maxflow->min_cost_flow(idx, N, 0, 3 * N + 1) - (1ll * N) * (1ll * N) << "\n";
	}
}
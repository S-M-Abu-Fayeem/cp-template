

// ------------------------------------------------------------//
#define INF 1000000000
int N = 2e5 + 7, M;
const int NN = 7;
vector< vector<pair<int,int> > >adj(NN);

int dist[NN][2]; // change the sates a - > b , a - > c

struct State{
	int node ,cur_available_amount, cost;
	State() {}
    State(int a, int b, int _c) { node = a; cur_available_amount = b; cost = _c; }
    bool operator>(const State &s) const { return cost > s.cost; }
} ;


int dijkstra() {
	for(int i = 0 ; i < N; i++) {
		for(int j = 0 ; j < 2 ; j++) {// no of cur_available_amount
			dist[i][j] = INF;
		}
	}

	priority_queue< State,vector<State>,greater<State> > pq;

	pq.push(State(0,0,0));// start point
	dist[0][0] = 0;

	while(!pq.empty()) {

		State s = pq.top(); pq.pop();
		debug(s.node)
		debug(s.cur_available_amount);
		debug(dist[s.node][s.cur_available_amount]);
		if(dist[s.node][s.cur_available_amount] < s.cost) {
			continue;
		}


		for(auto next_node : adj[s.node]) {
			//iterate through all state

			int v = next_node.first;
			//cout << v << endl;
			int required_amount = next_node.second;

			if(dist[v][s.cur_available_amount^1] > dist[s.node][s.cur_available_amount] + required_amount) {

				dist[v][s.cur_available_amount^1] = dist[s.node][s.cur_available_amount] + required_amount;

				//change state here
				pq.push(State(v, s.cur_available_amount ^ 1 , dist[v][s.cur_available_amount^1]));
			}
		}
	}

	// return the required answer from dist;
	
	debug(dist[N - 1][0])
	return dist[N-1][0];
}


void solve() {
	cin >> N >> M;

	for(int i = 0 ; i < M ; i++) {
		int u, v, w; 
		cin >> u >> v >> w;
		u--; v--;
		
		adj[u].push_back({v,w});
		adj[v].push_back({u,w});
	}
	debug(adj)

	int res = dijkstra();

	cout << (res == 1e9 ? -1 : res);
}




int32_t main() {
	//fast()
#ifndef ONLINE_JUDGE
	freopen("error.txt","w",stderr);
#endif


	int t=1;
	for(int ca =  1; ca <= t ; ca++) {
		//cout << "Case #"<<ca<<": ";
		//debug(ca);
		//cout << ca << endl;
		solve();
		//cout << "\n"; 
	}
}

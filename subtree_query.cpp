
 
// ------------------------------------------------------------//
int n, q;
const int N = 4e5 + 9;
 
int timer = 0 ;
vi in_time(N,0);
vi out_time(N,0);
vvi g(N);
 
vi flat_tree(2*N);
 
void dfs(int u, int p) {
	timer++;
	in_time[u] = timer;
	flat_tree[timer] = u;
	//debug(timer)
 
	for(auto v : g[u]) {
		if(v != p) {
			dfs(v,u);
		}
	}
 
 
	timer++;
	out_time[u] = timer;
	flat_tree[timer] = u;
}
 
int a[N];
vi tt(N);
 
void solve() {
	cin >> n >> q;
	rep(i,1,n + 1){
		cin >> tt[i];
	}
	rep(i,0,n-1) {
		int u, v;
		cin >>u >> v ;
		g[u].pb(v);
		g[v].pb(u);
		
		
	}
	
	dfs(1,-1);
	rep(i,1,n+1) {
		int u = i;
		a[in_time[u]] = tt[u];
		a[out_time[u]] = tt[u];
	}
	t.build(1,1,2*n);
	//rep(i,1,2*n + 1) {
	//	cout << a[i] << " " ;
	//}
	n = 2 * n;
	while(q--) {
		int ty; cin >> ty;
		if(ty == 1) {
			int u, x; cin >> u >> x;
			t.upd(1,1,n,in_time[u],x);
			t.upd(1,1,n,out_time[u],x);
		}
		else{
			int u; cin >> u;
			//debug(in_time[u])
			//debug(out_time[u])
			cout << t.query(1,1,n,in_time[u], out_time[u]) / 2 << endl;
		}
	}
}
 
 
 
 
int32_t main() {
	fast()
#ifndef ONLINE_JUDGE
	freopen("error.txt","w",stderr);
#endif
 
 
	int t = 1;
	for(int ca =  1; ca <= t ; ca++) {
		//cout << "Case #"<<ca<<": ";
		//debug(ca);
		//cout << ca << endl;
		solve();
		//cout << "\n"; 
	}
}

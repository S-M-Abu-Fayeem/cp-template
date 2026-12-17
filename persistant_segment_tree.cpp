template <typename T>
struct PersistentSegTree {
    struct Node {
        int l = 0, r = 0;
        T val = 0;
    };

    int n;
    vector<Node> tree;
    vector<int> roots;

    PersistentSegTree(int n, int max_updates = 0) : n(n) {
        tree.reserve(4 * n + max_updates * (__lg(max(1, n)) + 3) + 5);
        tree.push_back(Node{});
    }

    int new_node(int l, int r, T val) {
        int id = (int)tree.size();
        tree.push_back(Node{l, r, val});
        return id;
    }

    T merge(T a, T b) const {
        return a + b;
    }

    int build(const vector<T>& a, int tl, int tr) {
        if (tl == tr) return new_node(0, 0, a[tl]);
        int tm = (tl + tr) >> 1;
        int lc = build(a, tl, tm);
        int rc = build(a, tm + 1, tr);
        return new_node(lc, rc, merge(tree[lc].val, tree[rc].val));
    }

    int build(const vector<T>& a) {
        int r = build(a, 0, n - 1);
        roots.push_back(r);
        return r;
    }

    int update(int v, int tl, int tr, int pos, T new_val) {
        if (tl == tr) return new_node(0, 0, new_val);
        int tm = (tl + tr) >> 1;
        if (pos <= tm) {
            int lc = update(tree[v].l, tl, tm, pos, new_val);
            int rc = tree[v].r;
            return new_node(lc, rc, merge(tree[lc].val, tree[rc].val));
        } else {
            int lc = tree[v].l;
            int rc = update(tree[v].r, tm + 1, tr, pos, new_val);
            return new_node(lc, rc, merge(tree[lc].val, tree[rc].val));
        }
    }

    int update(int root_v, int pos, T new_val) {
        int r = update(root_v, 0, n - 1, pos, new_val);
        roots.push_back(r);
        return r;
    }

    T query(int v, int tl, int tr, int l, int r) const {
        if (l > r || v == 0) return 0;
        if (l == tl && r == tr) return tree[v].val;
        int tm = (tl + tr) >> 1;
        return merge(
            query(tree[v].l, tl, tm, l, min(r, tm)),
            query(tree[v].r, tm + 1, tr, max(l, tm + 1), r)
        );
    }

    T query(int root_v, int l, int r) const {
        return query(root_v, 0, n - 1, l, r);
    }
};

void solve() {
	int n, q; cin >> n >> q;
	PersistentSegTree<long long> seg(n, q + 2);

	vector<long long> vec(n,0);
	for(int i = 0 ; i < n; i++) {
		cin >>vec[i];

	}
	int v1 = seg.build(vec) ;
	vector<int> versions;
	versions.push_back(v1);

	while(q--){
		int typ; cin >> typ;
		if(typ == 1) {
			int k, a, x; cin >> k >> a >> x;
			int new_version = seg.update(versions[k-1], a - 1, x);
			versions[k-1] = new_version;
		}
		else if(typ == 2) {
			int k, a, b; cin >> k >> a >> b;
			cout << seg.query(versions[k-1], a - 1, b - 1) << endl;
		}
		else{
			int k; cin >> k;
			int cur_version = versions[k - 1];
			versions.push_back(cur_version);
		}
	}


	
}

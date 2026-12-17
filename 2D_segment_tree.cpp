template <typename T>
struct SegTree2D {
    int n, m;
    T identity;
    vector<vector<T>> t;

    static T merge_val(const T& a, const T& b) {
        return max(a, b); // Change to min(a, b) or a + b as needed
    }

    SegTree2D(int rows, int cols, T id_val)
        : n(rows), m(cols), identity(id_val),
          t(n > 0 && m > 0 ? 4 * n + 4 : 0,
            vector<T>(m > 0 ? 4 * m + 4 : 0, id_val)) {}

    void build_y(int vx, int lx, int rx, int vy, int ly, int ry, const vector<vector<T>>& a) {
        if (ly == ry) {
            if (lx == rx) {
                t[vx][vy] = a[lx][ly];
            } else {
                t[vx][vy] = merge_val(t[vx * 2][vy], t[vx * 2 + 1][vy]);
            }
            return;
        }
        int my = ly + (ry - ly) / 2;
        build_y(vx, lx, rx, vy * 2, ly, my, a);
        build_y(vx, lx, rx, vy * 2 + 1, my + 1, ry, a);
        t[vx][vy] = merge_val(t[vx][vy * 2], t[vx][vy * 2 + 1]);
    }

    void build_x(int vx, int lx, int rx, const vector<vector<T>>& a) {
        if (lx != rx) {
            int mx = lx + (rx - lx) / 2;
            build_x(vx * 2, lx, mx, a);
            build_x(vx * 2 + 1, mx + 1, rx, a);
        }
        build_y(vx, lx, rx, 1, 0, m - 1, a);
    }

    void build(const vector<vector<T>>& a) {
        if (n <= 0 || m <= 0) return;
        build_x(1, 0, n - 1, a);
    }

    void update_y(int vx, int lx, int rx, int x, int vy, int ly, int ry, int y, T val) {
        if (ly == ry) {
            if (lx == rx) {
                t[vx][vy] = val; // Use += val for point-add
            } else {
                t[vx][vy] = merge_val(t[vx * 2][vy], t[vx * 2 + 1][vy]);
            }
            return;
        }
        int my = ly + (ry - ly) / 2;
        if (y <= my) update_y(vx, lx, rx, x, vy * 2, ly, my, y, val);
        else         update_y(vx, lx, rx, x, vy * 2 + 1, my + 1, ry, y, val);
        t[vx][vy] = merge_val(t[vx][vy * 2], t[vx][vy * 2 + 1]);
    }

    void update_x(int vx, int lx, int rx, int x, int y, T val) {
        if (lx != rx) {
            int mx = lx + (rx - lx) / 2;
            if (x <= mx) update_x(vx * 2, lx, mx, x, y, val);
            else         update_x(vx * 2 + 1, mx + 1, rx, x, y, val);
        }
        update_y(vx, lx, rx, x, 1, 0, m - 1, y, val);
    }

    // 0-indexed point update at (x, y)
    void update(int x, int y, T val) {
        if (n <= 0 || m <= 0) return;
        if (x < 0 || x >= n || y < 0 || y >= m) return;
        update_x(1, 0, n - 1, x, y, val);
    }

    T query_y(int vx, int vy, int ly, int ry, int qly, int qry) const {
        if (qly > qry) return identity;
        if (qly == ly && qry == ry) return t[vx][vy];
        int my = ly + (ry - ly) / 2;
        return merge_val(
            query_y(vx, vy * 2, ly, my, qly, min(qry, my)),
            query_y(vx, vy * 2 + 1, my + 1, ry, max(qly, my + 1), qry)
        );
    }

    T query_x(int vx, int lx, int rx, int qlx, int qrx, int qly, int qry) const {
        if (qlx > qrx) return identity;
        if (qlx == lx && qrx == rx) return query_y(vx, 1, 0, m - 1, qly, qry);
        int mx = lx + (rx - lx) / 2;
        return merge_val(
            query_x(vx * 2, lx, mx, qlx, min(qrx, mx), qly, qry),
            query_x(vx * 2 + 1, mx + 1, rx, max(qlx, mx + 1), qrx, qly, qry)
        );
    }

    // 0-indexed inclusive rectangle query from (x1, y1) to (x2, y2)
    T query(int x1, int y1, int x2, int y2) const {
        if (n <= 0 || m <= 0) return identity;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);

        int qlx = max(0, x1);
        int qrx = min(n - 1, x2);
        int qly = max(0, y1);
        int qry = min(m - 1, y2);

        if (qlx > qrx || qly > qry) return identity;
        return query_x(1, 0, n - 1, qlx, qrx, qly, qry);
    }
};


void solve() {
	int n; cin >> n;
	vector<int> x(n),y(n);
	set<pair<int,int>> check;
	for(int i = 0 ; i < n; i++) {
		cin>> x[i] >> y[i];
		check.insert(make_pair(x[i],y[i]));
	}
	int mx_x = *max_element(x.begin(),x.end());
	int mx_y = *max_element(y.begin(),y.end());


	vector< vector<long long> > in(mx_x + 1, vector<long long> (mx_y + 1, 0));


	SegTree2D<long long> seg(mx_x + 1,mx_y+1, -1e9 );

	seg.build(in);

	for(int i = 0 ; i < n; i++) {
		seg.update( x[i],y[i],1 + seg.query(x[i],y[i],x[i],y[i]));
	}

	long long mx = 1 ;
	for(int i = 1 ; i <= mx_x ; i++) {
		for(int j = 1 ; j <= mx_y ; j++) {
			if(check.find(make_pair(i,j)) != check.end()) {
				long long ans = max( seg.query(0,0,i - 1,j), seg.query(0,0,i,j -1 )) + seg.query(i,j,i,j);
				seg.update(i , j , ans);
				mx = max(ans,mx);
			}
		}
	}
	cout << mx << endl;

	
}

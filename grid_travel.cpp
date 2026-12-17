int di[] = {0, -1, 0, +1, -1, -1, +1, +1};
	int dj[] = {+1, 0, -1, 0, +1, -1, -1, +1};
	int n, m;
	bool is_valid(int i, int j) {
	  return i >= 0 and i < n and j >= 0 and j < m;
	}
	void dfs(int i, int j) {
	  // node for cell (i, j)
	  vis[i][j] = true;
	  for (int k = 0; k < 8; k++) {
	    int nxt_i = i + di[k];
	    int nxt_j = j + dj[k];
	    if (is_valid(nxt_i, nxt_j) and s[nxt_i][nxt_j] == '@' and !vis[nxt_i][nxt_j]) {
	      dfs(nxt_i, nxt_j);
	    }
	  }
	}
Deque<char> d = new ArrayDeque<>();

d.addFirst("1");
d.addLast("2");


#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAX_N = 200005;

int n, q;
int blockSize;

vector<int> arr;

// --------------------------------------------------
// Query Structure
// --------------------------------------------------

struct Query {
    int left, right;
    int index;
};

// --------------------------------------------------
// Current Range Information
// --------------------------------------------------

ll currentAnswer = 0;

// Add arr[index] into the current range.
void add(int index) {

    int value = arr[index];

    // Update currentAnswer.
    // Example: Count distinct elements.
}

// Remove arr[index] from the current range.
void remove(int index) {

    int value = arr[index];

    // Update currentAnswer.
    // Example: Count distinct elements.
}

// --------------------------------------------------
// Query Sorting (Mo's Ordering)
// --------------------------------------------------

bool compareQueries(const Query &a, const Query &b) {

    int blockA = a.left / blockSize;
    int blockB = b.left / blockSize;

    if (blockA != blockB) {
        return blockA < blockB;
    }

    // Alternate right endpoint ordering
    // to reduce pointer movement.
    if (blockA & 1) {
        return a.right > b.right;
    }

    return a.right < b.right;
}

// --------------------------------------------------
// Mo's Algorithm
// --------------------------------------------------

vector<ll> moAlgorithm(vector<Query> &queries) {

    vector<ll> answers(q);

    blockSize = max(1, (int)sqrt(n));

    // Sort queries in Mo's ordering.
    sort(queries.begin(), queries.end(), compareQueries);

    // Initially, current range is empty.
    int currentLeft = 0;
    int currentRight = -1;

    currentAnswer = 0;

    for (const Query &query : queries) {

        int queryLeft = query.left;
        int queryRight = query.right;

        // Expand range towards left.
        while (currentLeft > queryLeft) {
            --currentLeft;
            add(currentLeft);
        }

        // Expand range towards right.
        while (currentRight < queryRight) {
            ++currentRight;
            add(currentRight);
        }

        // Shrink range from left.
        while (currentLeft < queryLeft) {
            remove(currentLeft);
            ++currentLeft;
        }

        // Shrink range from right.
        while (currentRight > queryRight) {
            remove(currentRight);
            --currentRight;
        }

        // Store answer in original query order.
        answers[query.index] = currentAnswer;
    }

    return answers;
}

// --------------------------------------------------
// Solve
// --------------------------------------------------

void solve() {

    cin >> n >> q;

    arr.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {

        int left, right;
        cin >> left >> right;

        // Assuming input queries are 1-indexed.
        --left;
        --right;

        queries[i] = {left, right, i};
    }

    vector<ll> answers = moAlgorithm(queries);

    for (ll answer : answers) {
        cout << answer << '\n';
    }
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}

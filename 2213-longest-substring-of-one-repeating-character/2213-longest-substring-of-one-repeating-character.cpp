class Solution {
    struct Node {
        char leftChar, rightChar;
        int pref, suff, best, len;

        Node() {
            leftChar = rightChar = '#';
            pref = suff = best = len = 0;
        }

        Node(char c) {
            leftChar = rightChar = c;
            pref = suff = best = len = 1;
        }
    };

    vector<Node> seg;

    Node merge(Node a, Node b) {
        if (a.len == 0) return b;
        if (b.len == 0) return a;

        Node res;

        res.len = a.len + b.len;
        res.leftChar = a.leftChar;
        res.rightChar = b.rightChar;

        // Prefix
        res.pref = a.pref;

        if (a.pref == a.len && a.rightChar == b.leftChar) {
            res.pref = a.len + b.pref;
        }

        // Suffix
        res.suff = b.suff;

        if (b.suff == b.len && a.rightChar == b.leftChar) {
            res.suff = b.len + a.suff;
        }

        // Best inside either half
        res.best = max(a.best, b.best);

        // Best substring crossing the boundary
        if (a.rightChar == b.leftChar) {
            res.best = max(res.best, a.suff + b.pref);
        }

        return res;
    }

    void build(string &s, int idx, int l, int r) {
        if (l == r) {
            seg[idx] = Node(s[l]);
            return;
        }

        int mid = l + (r - l) / 2;

        build(s, idx * 2, l, mid);
        build(s, idx * 2 + 1, mid + 1, r);

        seg[idx] = merge(seg[idx * 2], seg[idx * 2 + 1]);
    }

    void update(int idx, int l, int r, int pos, char c) {
        if (l == r) {
            seg[idx] = Node(c);
            return;
        }

        int mid = l + (r - l) / 2;

        if (pos <= mid)
            update(idx * 2, l, mid, pos, c);
        else
            update(idx * 2 + 1, mid + 1, r, pos, c);

        seg[idx] = merge(seg[idx * 2], seg[idx * 2 + 1]);
    }

public:
    vector<int> longestRepeating(string s, string queryCharacters,
                                 vector<int>& queryIndices) {

        int n = s.size();

        seg.resize(4 * n);

        build(s, 1, 0, n - 1);

        vector<int> ans;

        for (int i = 0; i < queryIndices.size(); i++) {

            int pos = queryIndices[i];
            char c = queryCharacters[i];

            // Update the string
            s[pos] = c;

            update(1, 0, n - 1, pos, c);

            // Root contains answer for entire string
            ans.push_back(seg[1].best);
        }

        return ans;
    }
};
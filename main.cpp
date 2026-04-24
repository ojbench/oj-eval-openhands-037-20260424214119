#include <bits/stdc++.h>
using namespace std;

namespace DoubleLinkList {

struct NODE {
    int data = 0;
    NODE *next = nullptr;
    NODE *pre = nullptr;
    NODE() = default;
    explicit NODE(int val) : data(val), next(nullptr), pre(nullptr) {}
};

static NODE *head = nullptr, *tail = nullptr;
static int len = 0;

void Pre() {
    head = new NODE();
    tail = new NODE();
    head->pre = nullptr;
    tail->next = nullptr;
    head->next = tail;
    tail->pre = head;
    len = 0;
}

// Move to the i-th node (0-indexed). If i == len, returns tail sentinel.
NODE *move_to(int i) {
    // assume 0 <= i <= len
    if (i <= len / 2) {
        NODE *cur = head;
        for (int j = 0; j <= i; ++j) cur = cur->next; // land on index i
        return cur;
    } else {
        NODE *cur = tail; // position len
        for (int j = len; j > i; --j) cur = cur->pre; // land on index i
        return cur;
    }
}

void insert(int i, int x) {
    // insert so that new node will be at position i (before current i)
    // valid i: 0..len
    if (i < 0) i = 0;
    if (i > len) i = len;
    NODE *pos = move_to(i); // node currently at i (or tail if i == len)
    NODE *node = new NODE(x);
    NODE *p = pos->pre;
    node->next = pos;
    node->pre = p;
    p->next = node;
    pos->pre = node;
    ++len;
}

void remove(int i) {
    if (i < 0 || i >= len) return; // invalid, ignore
    NODE *pos = move_to(i);
    NODE *p = pos->pre;
    NODE *n = pos->next;
    p->next = n;
    n->pre = p;
    delete pos;
    --len;
}

int Get_length() { return len; }

int Query(int i) {
    if (i < 0 || i >= len) return -1;
    NODE *pos = move_to(i);
    return pos->data;
}

void Print() {
    if (len == 0) {
        cout << -1 << '\n';
        return;
    }
    NODE *cur = head->next;
    for (int i = 0; i < len; ++i) {
        if (i) cout << ' ';
        cout << cur->data;
        cur = cur->next;
    }
    cout << '\n';
}

void Clear() {
    NODE *cur = head;
    while (cur) {
        NODE *nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = tail = nullptr;
    len = 0;
}

} // namespace DoubleLinkList

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    int op, x, p, ans;
    DoubleLinkList::Pre();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                ans = DoubleLinkList::Get_length();
                cout << ans << '\n';
                break;
            case 1:
                cin >> p >> x;
                DoubleLinkList::insert(p, x);
                break;
            case 2:
                cin >> p;
                ans = DoubleLinkList::Query(p);
                cout << ans << '\n';
                break;
            case 3:
                cin >> p;
                DoubleLinkList::remove(p);
                break;
            case 4:
                DoubleLinkList::Print();
                break;
        }
    }
    DoubleLinkList::Clear();
    return 0;
}

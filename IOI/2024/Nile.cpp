#include "nile.h"
#include <bits/stdc++.h>

using namespace std;


#define all(a) a.begin(),a.end()
const long long INF = 1e18;
using pii = pair<int, int>;


struct SegTree{
    int N;
    vector<long long> seg;
    SegTree(int sz){
        N = sz + 1;
        seg.resize(N * 4, INF);
    }

    void upd(int x, int s, int e, int i, int v){
        if (e < i || i < s) return;
        if (s == e){
            seg[x] = v;
            return;
        }
        int m = (s + e) / 2;
        upd(x * 2, s, m, i, v);
        upd(x * 2 + 1, m + 1, e, i, v);
        seg[x] = min(seg[x * 2], seg[x * 2 + 1]);
    }

    long long qry(int x, int s, int e, int l, int r){
        if (e < l || r < s) return INF;
        if (l <= s && e <= r) return seg[x];
        int m = (s + e) / 2;
        return min(qry(x * 2, s, m, l, r), qry(x * 2 + 1, m + 1, e, l, r));
    }

    void upd(int i, int v){
        i++;
        upd(1, 1, N, i, v);
    }

    long long qry(int l, int r){
        l++; r++;
        return qry(1, 1, N, l, r);
    }
};



struct DSU{
    vector<int> l, r;
    vector<long long> res;
    int N;
    DSU(int sz){
        N = sz;
        l.resize(N);
        r.resize(N);
        res.resize(N);
        iota(all(l),0);
        iota(all(r),0);
    }

    int getLeft(int x){
        if (x == l[x]) return x;
        return l[x] = getLeft(l[x]);
    }

    int getRight(int x){
        if (x == r[x]) return x;
        return r[x] = getRight(r[x]);
    }

    void uni(int x, int y){
        int lx = getLeft(x);
        int rx = getRight(x);
        int ly = getLeft(y);
        int ry = getRight(y);
        if (lx > ly) swap(lx, ly);
        if (rx > ry) swap(rx, ry);
        if (lx != ly){
            l[ly] = lx;
            res[ly] = res[lx];
        }
        if (rx != ry){
            r[rx] = ry;
        }
    }
};



std::vector<long long> calculate_costs(std::vector<int> W, std::vector<int> A,
                                       std::vector<int> B, std::vector<int> E) {
                                    
    int Q = (int)E.size();
    int n = (int)W.size();
    
    vector<array<long long,3> > v(n);
    vector<long long> pb(n + 1);
    for (int i=0;i<n;i++){
        v[i] = {W[i], A[i], B[i]};
    }
    sort(all(v));

    vector<pair<long long, int> > Er(Q);
    for (int i=0;i<Q;i++){
        Er[i] = {E[i], i};
    }
    sort(all(Er));
    
    DSU dsu(n);
    for (int i=0;i<n;i++) dsu.res[i] = v[i][1];
    long long ans = 0;
    for (int i=0;i<n;i++){
        ans += v[i][1];
        pb[i + 1] = pb[i] + v[i][2];
    }

    SegTree s1_odd(n), s2_odd(n), s1_even(n), s2_even(n);
    for (int i=0;i<n;i++){
        if (i & 1) s1_odd.upd(i, v[i][1] - v[i][2]);
        else s1_even.upd(i, v[i][1] - v[i][2]);
    }

    std::vector<long long> R(Q, 0);
    int j1 = 0;
    int j2 = 0;
    vector<array<long long, 2> > gap(n - 1), gap2(max(0, n - 2));
    for (int i=1;i<n;i++) gap[i - 1] = {v[i][0] - v[i - 1][0], i};
    for (int i=1;i<n-1;i++) gap2[i - 1] = {v[i + 1][0] - v[i - 1][0], i};
    sort(all(gap)); sort(all(gap2));

    for (int i=0;i<Q;i++){
        while(j2 < n - 2 && gap2[j2][0] <= Er[i].first){
            int t = gap2[j2][1];
            int le = dsu.getLeft(t);
            int ri = dsu.getRight(t);
            ans -= dsu.res[le];
            if (t & 1) s2_odd.upd(t, v[t][1] - v[t][2]);
            else s2_even.upd(t, v[t][1] - v[t][2]);
            long long cur = INF;
            if (le == ri){
                cur = v[t][1];
            }
            else if ((ri - le + 1) & 1){
                // r is even
                if (le & 1){
                    cur = min(cur, pb[ri + 1] - pb[le] + s1_odd.qry(le, ri));
                }
                else{
                    cur = min(cur, pb[ri + 1] - pb[le] + s1_even.qry(le, ri));
                }

                // r is odd
                if (le & 1){
                    cur = min(cur, pb[ri + 1] - pb[le] + s2_even.qry(le, ri));
                }
                else{
                    cur = min(cur, pb[ri + 1] - pb[le] + s2_odd.qry(le, ri));
                }
            }
            else{
                cur = pb[ri + 1] - pb[le];
            }
            dsu.res[le] = cur;
            ans += cur;
            j2++;
        }

        while (j1 < n - 1 && gap[j1][0] <= Er[i].first){
            int k = gap[j1][1];
            ans -= dsu.res[dsu.getLeft(k)];
            ans -= dsu.res[dsu.getLeft(k - 1)];
            dsu.uni(k - 1, k);
            int le = dsu.getLeft(k);
            int ri = dsu.getRight(k);
            long long cur = INF;
            if ((ri - le + 1) & 1){
                // r is even
                if (le & 1){
                    cur = min(cur, pb[ri + 1] - pb[le] + s1_odd.qry(le, ri));
                }
                else{
                    cur = min(cur, pb[ri + 1] - pb[le] + s1_even.qry(le, ri));
                }

                // r is odd
                if (le & 1){
                    cur = min(cur, pb[ri + 1] - pb[le] + s2_even.qry(le, ri));
                }
                else{
                    cur = min(cur, pb[ri + 1] - pb[le] + s2_odd.qry(le, ri));
                }
            }
            else{
                cur = pb[ri + 1] - pb[le];
            }
            dsu.res[le] = cur;
            ans += cur;
            j1++;

        }
        R[Er[i].second] = ans;
    }

    return R;
}

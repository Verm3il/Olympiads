#include "mosaic.h"

#include <bits/stdc++.h>

using namespace std;
using ll = long long;


std::vector<long long> mosaic(std::vector<int> X, std::vector<int> Y,
                              std::vector<int> T, std::vector<int> B,
                              std::vector<int> L, std::vector<int> R) {

    int n = (int)X.size();
    if (n == 1){
        int Q = (int)T.size();
        std::vector<long long> C(Q, X[0]);
        return C;
    }

    ll LU[3][3];
    LU[1][1] = X[0]; LU[1][2] = X[1];
    LU[2][1] = Y[1]; LU[2][2] = !(X[1] | Y[1]);
    if (n == 2){
        int Q = (int)T.size();
        std::vector<long long> C(Q, 0);
        for (int i=0;i<Q;i++){
            T[i]++;B[i]++;L[i]++;R[i]++;
            for (int x=T[i];x<=B[i];x++){
                for (int y=L[i];y<=R[i];y++){
                    C[i] += LU[x][y];
                }
            }
        }
        return C;
    }
    vector<array<ll, 3> > p_row(n+1, {0, 0, 0}), p_column(n+1, {0, 0, 0});
    vector<ll> pf(n*2+6, 0), ppf(n*2+6, 0);

    for (int i=1;i<=n;i++) p_row[i][1] = X[i - 1] + p_row[i - 1][1];
    p_row[1][2] = Y[1];
    for (int i=2,bef=Y[1];i<=n;i++){
        bef = !(bef | X[i - 1]);
        p_row[i][2] = bef + p_row[i - 1][2];
    }

    for (int i=1;i<=n;i++) p_column[i][1] = Y[i - 1] + p_column[i - 1][1];
    p_column[1][2] = X[1];
    for (int i=2,bef=X[1];i<=n;i++){
        bef = !(bef | Y[i - 1]);
        p_column[i][2] = bef + p_column[i - 1][2];
    }

    map<int, int> mp[max(n + 1, 3)];
    for (int i=1;i<=n;i++) mp[1][i] = X[i - 1];
    for (int i=1;i<=n;i++) mp[i][1] = Y[i - 1];
    for (int i=2;i<=3;i++){
        for (int j=2;j<=n;j++){
            mp[i][j] = !(mp[i - 1][j] | mp[i][j - 1]);
        }
    }
    for (int j=2;j<=3;j++){
        for (int i=2;i<=n;i++){
            mp[i][j] = !(mp[i - 1][j] | mp[i][j - 1]);
        }
    }

    for (int i=3;i<=n;i++) pf[i - 3 + n - 2] = mp[3][i];
    for (int j=3;j<=n;j++) pf[3 - j + n - 2] = mp[j][3];

    int sz = n * 2 - 5;
    for (int i=1;i<=sz;i++) pf[i] += pf[i - 1];
    for (int i=1;i<=sz;i++) ppf[i] = ppf[i - 1] + pf[i];

//    for (int i=1;i<=n;i++){
//        if (i <= 3){
//            for (int j=1;j<=n;j++) cout<<mp[i][j]<<" "; cout<<endl;
//        }
//        else{
//            for (int j=1;j<=3;j++) cout<<mp[i][j]<<" "; cout<<endl;
//        }
//    }

    auto sum_2_by_2 = [&](int lx, int rx, int ly, int ry){
        ll ret = 0;
        for (int i=1;i<=2;i++){
            for (int j=1;j<=2;j++){
                if (lx <= i && i <= rx && ly <= j && j <= ry){
                    ret += LU[i][j];
                }
            }
        }
        return ret;
    };

    auto sum_row = [&](int lx, int rx, int ly, int ry){
        ll ret = 0;
        for (int i=1;i<=2;i++){
            if (lx <= i && i <= rx){
                ret += p_row[ry][i] - p_row[ly - 1][i];
            }
        }
        return ret;
    };

    auto sum_column = [&](int lx, int rx, int ly, int ry){
        ll ret = 0;
        for (int i=1;i<=2;i++){
            if (ly <= i && i <= ry){
                ret += p_column[rx][i] - p_column[lx - 1][i];
            }
        }
        return ret;
    };

    auto sum_other = [&](int lx, int rx, int ly, int ry){
        ll ret = 0;
        if (rx <= 2) return 0ll;
        if (ry <= 2) return 0ll;
        lx = max(lx, 3);
        ly = max(ly, 3);
        int s = ly - rx + n - 2;
        int e = ly - lx + n - 2;
        int len = ry - ly;
        ret = (ppf[e + len] - ppf[s + len - 1]) - (ppf[max(0, e - 1)] - ppf[max(0, s - 2)]);
        return ret;
    };

    int Q = (int)T.size();
    std::vector<long long> C(Q, 0);
    for (int i=0;i<Q;i++){
        T[i]++;B[i]++;L[i]++;R[i]++;
        ll ans = sum_other(T[i], B[i], L[i], R[i]);
//        cout<<"!"<<ans<<endl;
        ans += sum_row(T[i], B[i], L[i], R[i]);
//        cout<<"!"<<ans<<endl;
        ans += sum_column(T[i], B[i], L[i], R[i]);
//        cout<<"!"<<ans<<endl;
        ans -= sum_2_by_2(T[i], B[i], L[i], R[i]);
//        cout<<"!"<<ans<<endl;
        C[i] = ans;
    }
    return C;
}

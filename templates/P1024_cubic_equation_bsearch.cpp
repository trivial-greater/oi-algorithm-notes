// Luogu P1024 [NOIP 2001 提高组] 一元三次方程求解
// 算法：单位区间枚举 + 实数二分（固定 100 次迭代防精度死循环）
#include <cmath>
#include <cstdio>
#include <iostream>
using namespace std;

double coef[4];

double f(double x) {
    double ret = 0.0;
    for (int i = 0; i < 4; i++) ret = ret * x + coef[i]; // 秦九韶算法
    return ret;
}

int main() {
    for (int i = 0; i < 4; i++) cin >> coef[i];

    for (int i = -100; i <= 100; i++) {
        double l = i, r = i + 1;
        double fl = f(l), fr = f(r);
        if (fabs(fl) < 1e-7) {
            printf("%.2f ", fabs(l) < 0.005 ? 0.0 : l);
            continue;
        }
        if (i < 100 && fl * fr < 0 && fabs(fr) >= 1e-7) {
            for (int k = 0; k < 100; k++) {
                double mid = (l + r) / 2.0;
                double fm = f(mid);
                if (fl * fm <= 0) r = mid, fr = fm;
                else l = mid, fl = fm;
            }
            double root = (l + r) / 2.0;
            printf("%.2f ", fabs(root) < 0.005 ? 0.0 : root);
        }
    }
    putchar('\n');
    return 0;
}

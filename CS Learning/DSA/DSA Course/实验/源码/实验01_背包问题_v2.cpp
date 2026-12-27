#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct SeqStack {
    int* sz;
    int zd;

    SeqStack(int rl) {
        sz = new int[rl];
        zd = 0;
    }
    ~SeqStack() {
        delete[] sz;
    }
    void push(int x) {
        sz[zd++] = x;
    }
    void pop() {
        zd--;
    }
};

// 价值那一行可以不写，不写的话 jz 是空的
bool readData(ifstream& sr, ofstream& sc, int& n, int& T, vector<int>& tj, vector<int>& jz) {
    if (!(sr >> n >> T) || n < 0 || T < 0) {
        sc << "输入有误：物品数和背包容量应为非负整数\n";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(sr >> x) || x <= 0) {
            sc << "输入有误：第 " << i + 1 << " 件物品的体积应为正整数\n";
            return false;
        }
        tj.push_back(x);
    }

    sr >> ws;
    if (sr.eof()) return true;
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(sr >> x) || x <= 0) {
            sc << "输入有误：第 " << i + 1 << " 件物品的价值应为正整数\n";
            return false;
        }
        jz.push_back(x);
    }
    string dy;
    if (sr >> dy) {
        sc << "输入有误：" << n << " 件物品的数据后面还有多余内容 " << dy << "\n";
        return false;
    }
    return true;
}

void printSolution(const SeqStack& zh, int fa, ofstream& sc) {
    sc << "方案 " << fa << ": [";
    for (int i = 0; i < zh.zd; ++i) {
        if (i > 0) sc << ", ";
        sc << zh.sz[i];
    }
    sc << "]\n";
}

// sy 是背包还剩的容量，hzh[i] 是第 i 件到最后一件的体积和
void dfs(const vector<int>& tj, const vector<long long>& hzh, int ks, int sy,
         SeqStack& zh, int& fa, ofstream& sc) {
    if (sy == 0) {
        fa++;
        printSolution(zh, fa, sc);
        return;
    }
    int n = tj.size();
    for (int i = ks; i < n; ++i) {
        if (hzh[i] < sy) return;        // 剪枝，后面全装上也不够
        if (tj[i] > sy) continue;       // 太大，装不下
        zh.push(tj[i]);
        dfs(tj, hzh, i + 1, sy - tj[i], zh, fa, sc);
        zh.pop();                       // 拿出来，换下一件
    }
}

// zy[j] 是容量为 j 时的最大总价值，xz 记下每一步选没选，最后倒着找回选了哪几件
long long knapsack(const vector<int>& tj, const vector<int>& jz, const vector<int>& hx, int T,
                   vector<int>& yx) {
    int m = hx.size();
    if (m == 0) return 0;
    size_t kd = (size_t)T + 1;
    vector<long long> zy(kd, 0);
    vector<unsigned char> xz(m * kd, 0);
    for (int i = 0; i < m; ++i) {
        int tj1 = tj[hx[i]], jz1 = jz[hx[i]];
        for (int j = T; j >= tj1; --j) {    // 倒着来，每件只会用一次
            if (zy[j - tj1] + jz1 > zy[j]) {
                zy[j] = zy[j - tj1] + jz1;
                xz[i * kd + j] = 1;
            }
        }
    }
    int j = T;
    for (int i = m - 1; i >= 0; --i) {
        if (xz[i * kd + j]) {
            yx.push_back(hx[i]);
            j -= tj[hx[i]];
        }
    }
    reverse(yx.begin(), yx.end());
    return zy[T];
}

// 容量太大开不下表，就按 价值/体积 从大到小装，得到近似解
long long greedy(const vector<int>& tj, const vector<int>& jz, vector<int> hx, int T,
                 vector<int>& yx) {
    sort(hx.begin(), hx.end(), [&](int a, int b) {
        long long x = (long long)jz[a] * tj[b], y = (long long)jz[b] * tj[a];
        return x != y ? x > y : a < b;
    });
    long long zj = 0;
    int sy = T;
    for (int k : hx) {
        if (tj[k] > sy) continue;
        yx.push_back(k);
        sy -= tj[k];
        zj += jz[k];
    }
    sort(yx.begin(), yx.end());
    return zj;
}

// 把选中的几件重新加一遍，件数多时只写总和
void printSum(const vector<int>& a, const vector<int>& yx, ofstream& sc) {
    long long he = 0;
    for (size_t i = 0; i < yx.size(); ++i) {
        he += a[yx[i]];
        if (yx.size() <= 20) sc << (i > 0 ? " + " : "") << a[yx[i]];
    }
    if (yx.size() <= 20) sc << " = ";
    sc << he;
}

void solveValue(const vector<int>& tj, const vector<int>& jz, int T, ofstream& sc) {
    int n = tj.size();
    if (jz.size() != tj.size()) {
        sc << "未提供物品价值，跳过最大价值求解\n";
        return;
    }
    int zs = n <= 40 ? n : 10;      // 物品太多就只列前几件
    sc << "物品(体积, 价值): [";
    for (int i = 0; i < zs; ++i) {
        if (i > 0) sc << (i % 10 == 0 ? ",\n                   " : ", ");
        sc << "(" << tj[i] << ", " << jz[i] << ")";
    }
    sc << (zs < n ? ", ...]\n" : "]\n");

    vector<int> hx, yx;
    for (int i = 0; i < n; ++i)
        if (tj[i] <= T) hx.push_back(i);   // 比背包还大的不用考虑

    long long zj, zyt = 0;
    string bz;
    if ((long long)hx.size() * ((long long)T + 1) <= 50000000LL) {
        zj = knapsack(tj, jz, hx, T, yx);
    } else {
        zj = greedy(tj, jz, hx, T, yx);
        bz = "（近似解）";
        sc << "容量太大，动态规划的表开不下，改用性价比贪心求近似解\n";
    }
    for (int k : yx) zyt += tj[k];

    sc << "最大总价值" << bz << ": " << zj << "\n";
    sc << "占用总体积: " << zyt << " / " << T << "\n";
    sc << "最优选取方案" << bz << ":";
    if (yx.empty()) {
        sc << " []\n";
        return;
    }
    for (size_t i = 0; i < yx.size(); ++i) {
        int k = yx[i];
        sc << (yx.size() > 4 && i % 4 == 0 ? "\n  " : " ");
        sc << "第 " << k + 1 << " 件(体积 " << tj[k] << ", 价值 " << jz[k] << ")";
    }
    sc << "\n校验: 共 " << yx.size() << " 件，体积 ";
    printSum(tj, yx, sc);
    sc << "，价值 ";
    printSum(jz, yx, sc);
    sc << "\n";
}

int main(int argc, char* argv[]) {
    string srm = "input.txt", scm = "output.txt";
    if (argc > 1) srm = argv[1];
    if (argc > 2) scm = argv[2];

    ifstream sr(srm);
    if (!sr) {
        cout << "打不开输入文件 " << srm << endl;
        return 1;
    }
    ofstream sc(scm);
    if (!sc) {
        cout << "打不开输出文件 " << scm << endl;
        return 1;
    }

    int n, T;
    vector<int> tj, jz;
    if (!readData(sr, sc, n, T, tj, jz)) return 1;

    sc << "【背包求解结果】容量 T = " << T << "，物品数 n = " << n << "\n";
    sc << "物品体积: [";
    for (int i = 0; i < n; ++i) {
        if (i > 0) sc << (i % 20 == 0 ? ",\n           " : ", ");
        sc << tj[i];
    }
    sc << "]\n\n";

    sc << "[一] 恰好装满背包的所有组合（顺序栈回溯）\n";
    vector<long long> hzh(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) hzh[i] = hzh[i + 1] + tj[i];

    SeqStack zh(n);
    int fa = 0;
    dfs(tj, hzh, 0, T, zh, fa, sc);

    if (fa == 0) sc << "未找到可恰好装满的方案\n";
    else sc << "\n累计找到 " << fa << " 种装满方案\n";

    sc << "\n[二] 带价值背包最大总价值求解（0-1 背包动态规划，总体积不超过 T）\n";
    solveValue(tj, jz, T, sc);
    return 0;
}

/*
输入第一行是 n 和 T，第二行是 n 件物品的体积，第三行是对应的价值（可以不写），比如：
6 10
1 8 4 3 5 2
2 10 9 6 12 3
文件名可以跟在命令后面：先输入，后输出
*/

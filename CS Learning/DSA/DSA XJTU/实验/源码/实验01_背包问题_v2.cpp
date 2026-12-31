#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct SeqStack {
    int* data;
    int top;

    SeqStack(int size) {
        data = new int[size];
        top = 0;
    }
    ~SeqStack() {
        delete[] data;
    }
    void push(int x) {
        data[top++] = x;
    }
    void pop() {
        top--;
    }
};

// 价值那一行可以不写，不写的话 v 是空的
bool readData(ifstream& fin, ofstream& fout, int& n, int& T, vector<int>& w, vector<int>& v) {
    if (!(fin >> n >> T) || n < 0 || T < 0) {
        fout << "输入有误：物品数和背包容量应为非负整数\n";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(fin >> x) || x <= 0) {
            fout << "输入有误：第 " << i + 1 << " 件物品的体积应为正整数\n";
            return false;
        }
        w.push_back(x);
    }

    fin >> ws;
    if (fin.eof()) return true;
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(fin >> x) || x <= 0) {
            fout << "输入有误：第 " << i + 1 << " 件物品的价值应为正整数\n";
            return false;
        }
        v.push_back(x);
    }
    string more;
    if (fin >> more) {
        fout << "输入有误：" << n << " 件物品的数据后面还有多余内容 " << more << "\n";
        return false;
    }
    return true;
}

void printSolution(const SeqStack& st, int cnt, ofstream& fout) {
    fout << "方案 " << cnt << ": [";
    for (int i = 0; i < st.top; ++i) {
        if (i > 0) fout << ", ";
        fout << st.data[i];
    }
    fout << "]\n";
}

// left 是背包还剩的容量，remSum[i] 是第 i 件到最后一件的体积和
void dfs(const vector<int>& w, const vector<long long>& remSum, int start, int left,
         SeqStack& st, int& cnt, ofstream& fout) {
    if (left == 0) {
        cnt++;
        printSolution(st, cnt, fout);
        return;
    }
    int n = w.size();
    for (int i = start; i < n; ++i) {
        if (remSum[i] < left) return;   // 剪枝，后面全装上也不够
        if (w[i] > left) continue;      // 太大，装不下
        st.push(w[i]);
        dfs(w, remSum, i + 1, left - w[i], st, cnt, fout);
        st.pop();                       // 拿出来，换下一件
    }
}

// best[j] 是容量为 j 时的最大总价值，take 记下每一步选没选，最后倒着找回选了哪几件
long long knapsack(const vector<int>& w, const vector<int>& v, const vector<int>& cand, int T,
                   vector<int>& sel) {
    int m = cand.size();
    if (m == 0) return 0;
    size_t row = (size_t)T + 1;
    vector<long long> best(row, 0);
    vector<unsigned char> take(m * row, 0);
    for (int i = 0; i < m; ++i) {
        int wi = w[cand[i]], vi = v[cand[i]];
        for (int j = T; j >= wi; --j) {     // 倒着来，每件只会用一次
            if (best[j - wi] + vi > best[j]) {
                best[j] = best[j - wi] + vi;
                take[i * row + j] = 1;
            }
        }
    }
    int j = T;
    for (int i = m - 1; i >= 0; --i) {
        if (take[i * row + j]) {
            sel.push_back(cand[i]);
            j -= w[cand[i]];
        }
    }
    reverse(sel.begin(), sel.end());
    return best[T];
}

// 容量太大开不下表，就按 价值/体积 从大到小装，得到近似解
long long greedy(const vector<int>& w, const vector<int>& v, vector<int> cand, int T,
                 vector<int>& sel) {
    sort(cand.begin(), cand.end(), [&](int a, int b) {
        long long x = (long long)v[a] * w[b], y = (long long)v[b] * w[a];
        return x != y ? x > y : a < b;
    });
    long long total = 0;
    int left = T;
    for (int k : cand) {
        if (w[k] > left) continue;
        sel.push_back(k);
        left -= w[k];
        total += v[k];
    }
    sort(sel.begin(), sel.end());
    return total;
}

// 把选中的几件重新加一遍，件数多时只写总和
void printSum(const vector<int>& a, const vector<int>& sel, ofstream& fout) {
    long long sum = 0;
    for (size_t i = 0; i < sel.size(); ++i) {
        sum += a[sel[i]];
        if (sel.size() <= 20) fout << (i > 0 ? " + " : "") << a[sel[i]];
    }
    if (sel.size() <= 20) fout << " = ";
    fout << sum;
}

void solveValue(const vector<int>& w, const vector<int>& v, int T, ofstream& fout) {
    int n = w.size();
    if (v.size() != w.size()) {
        fout << "未提供物品价值，跳过最大价值求解\n";
        return;
    }
    int show = n <= 40 ? n : 10;            // 物品太多就只列前几件
    fout << "物品(体积, 价值): [";
    for (int i = 0; i < show; ++i) {
        if (i > 0) fout << (i % 10 == 0 ? ",\n                   " : ", ");
        fout << "(" << w[i] << ", " << v[i] << ")";
    }
    fout << (show < n ? ", ...]\n" : "]\n");

    vector<int> cand, sel;
    for (int i = 0; i < n; ++i)
        if (w[i] <= T) cand.push_back(i);   // 比背包还大的不用考虑

    long long total, used = 0;
    string note;
    if ((long long)cand.size() * ((long long)T + 1) <= 50000000LL) {
        total = knapsack(w, v, cand, T, sel);
    } else {
        total = greedy(w, v, cand, T, sel);
        note = "（近似解）";
        fout << "容量太大，动态规划的表开不下，改用性价比贪心求近似解\n";
    }
    for (int k : sel) used += w[k];

    fout << "最大总价值" << note << ": " << total << "\n";
    fout << "占用总体积: " << used << " / " << T << "\n";
    fout << "最优选取方案" << note << ":";
    if (sel.empty()) {
        fout << " []\n";
        return;
    }
    for (size_t i = 0; i < sel.size(); ++i) {
        int k = sel[i];
        fout << (sel.size() > 4 && i % 4 == 0 ? "\n  " : " ");
        fout << "第 " << k + 1 << " 件(体积 " << w[k] << ", 价值 " << v[k] << ")";
    }
    fout << "\n校验: 共 " << sel.size() << " 件，体积 ";
    printSum(w, sel, fout);
    fout << "，价值 ";
    printSum(v, sel, fout);
    fout << "\n";
}

int main(int argc, char* argv[]) {
    string inName = "input.txt", outName = "output.txt";
    if (argc > 1) inName = argv[1];
    if (argc > 2) outName = argv[2];

    ifstream fin(inName);
    if (!fin) {
        cout << "打不开输入文件 " << inName << endl;
        return 1;
    }
    ofstream fout(outName);
    if (!fout) {
        cout << "打不开输出文件 " << outName << endl;
        return 1;
    }

    int n, T;
    vector<int> w, v;
    if (!readData(fin, fout, n, T, w, v)) return 1;

    fout << "【背包求解结果】容量 T = " << T << "，物品数 n = " << n << "\n";
    fout << "物品体积: [";
    for (int i = 0; i < n; ++i) {
        if (i > 0) fout << (i % 20 == 0 ? ",\n           " : ", ");
        fout << w[i];
    }
    fout << "]\n\n";

    fout << "[一] 恰好装满背包的所有组合（顺序栈回溯）\n";
    vector<long long> remSum(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) remSum[i] = remSum[i + 1] + w[i];

    SeqStack st(n);
    int cnt = 0;
    dfs(w, remSum, 0, T, st, cnt, fout);

    if (cnt == 0) fout << "未找到可恰好装满的方案\n";
    else fout << "\n累计找到 " << cnt << " 种装满方案\n";

    fout << "\n[二] 带价值背包最大总价值求解（0-1 背包动态规划，总体积不超过 T）\n";
    solveValue(w, v, T, fout);
    return 0;
}

/*
输入第一行是 n 和 T，第二行是 n 件物品的体积，第三行是对应的价值（可以不写），比如：
6 10
1 8 4 3 5 2
2 10 9 6 12 3
文件名可以跟在命令后面：先输入，后输出
*/

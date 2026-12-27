#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAXN = 12;

int hh[MAXN + 1];            // 第 r 行的皇后放在第几列
bool lie[MAXN + 1];
bool zx[2 * MAXN + 1];       // \ 方向 r-c 相同，加 n 防止下标为负
bool fx[2 * MAXN + 1];       // / 方向 r+c 相同
int zs = 0;

bool readN(ifstream& sr, int& n) {
    if (!(sr >> n)) return false;
    string dy;
    if (sr >> dy) return false;
    return n >= 1 && n <= MAXN;
}

void printQueen(int n, ofstream& sc) {
    sc << "解 #" << zs << ": [";
    for (int r = 1; r <= n; r++) {
        if (r > 1) sc << ", ";
        sc << hh[r];
    }
    sc << "]\n";
}

void dfs(int r, int n, ofstream& sc) {
    if (r > n) {
        zs++;
        printQueen(n, sc);
        return;
    }
    for (int c = 1; c <= n; c++) {
        if (lie[c] || zx[r - c + n] || fx[r + c]) continue;
        hh[r] = c;
        lie[c] = zx[r - c + n] = fx[r + c] = true;
        dfs(r + 1, n, sc);
        lie[c] = zx[r - c + n] = fx[r + c] = false;   // 回溯
    }
}

int main(int argc, char* argv[]) {
    string srm = "input.txt", scm = "output.txt";
    int wjs = 0;
    for (int i = 1; i < argc; i++) {
        string cs = argv[i];
        if (cs == "--all") {
            continue;
        } else if (cs == "-o") {
            if (i + 1 >= argc) {
                cout << "-o 后面要写输出文件名" << endl;
                return 1;
            }
            i++;
            scm = argv[i];
        } else if (wjs == 0) {
            srm = cs;
            wjs++;
        } else {
            scm = cs;
        }
    }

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

    int n;
    if (!readN(sr, n)) {
        sc << "输入有误：文件里应只有一个 1 到 " << MAXN << " 的整数\n";
        return 1;
    }

    sc << "【N 皇后求解】棋盘大小: " << n << " x " << n << "\n";
    dfs(1, n, sc);
    sc << "合法方案总数: " << zs << "\n";
    return 0;
}

/*
输入文件里只写一个 n，1 到 12
每组解的第 i 个数是第 i 行皇后的列号
queen [输入文件] [输出文件]，输出文件也可以用 -o 指定
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAXN = 12;

int queen[MAXN + 1];            // 第 r 行的皇后放在第几列
bool colUsed[MAXN + 1];
bool diag1[2 * MAXN + 1];       // \ 方向 r-c 相同，加 n 防止下标为负
bool diag2[2 * MAXN + 1];       // / 方向 r+c 相同
int total = 0;

bool readN(ifstream& fin, int& n) {
    if (!(fin >> n)) return false;
    string other;
    if (fin >> other) return false;
    return n >= 1 && n <= MAXN;
}

void printQueen(int n, ofstream& fout) {
    fout << "解 #" << total << ": [";
    for (int r = 1; r <= n; r++) {
        if (r > 1) fout << ", ";
        fout << queen[r];
    }
    fout << "]\n";
}

void dfs(int r, int n, ofstream& fout) {
    if (r > n) {
        total++;
        printQueen(n, fout);
        return;
    }
    for (int c = 1; c <= n; c++) {
        if (colUsed[c] || diag1[r - c + n] || diag2[r + c]) continue;
        queen[r] = c;
        colUsed[c] = diag1[r - c + n] = diag2[r + c] = true;
        dfs(r + 1, n, fout);
        colUsed[c] = diag1[r - c + n] = diag2[r + c] = false;   // 回溯
    }
}

int main(int argc, char* argv[]) {
    string inName = "input.txt", outName = "output.txt";
    int fileCnt = 0;
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--all") {
            continue;
        } else if (arg == "-o") {
            if (i + 1 >= argc) {
                cout << "-o 后面要写输出文件名" << endl;
                return 1;
            }
            i++;
            outName = argv[i];
        } else if (fileCnt == 0) {
            inName = arg;
            fileCnt++;
        } else {
            outName = arg;
        }
    }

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

    int n;
    if (!readN(fin, n)) {
        fout << "输入有误：文件里应只有一个 1 到 " << MAXN << " 的整数\n";
        return 1;
    }

    fout << "【N 皇后求解】棋盘大小: " << n << " x " << n << "\n";
    dfs(1, n, fout);
    fout << "合法方案总数: " << total << "\n";
    return 0;
}

/*
输入文件里只写一个 n，1 到 12
每组解的第 i 个数是第 i 行皇后的列号
n_queens [输入文件] [输出文件]，输出文件也可以用 -o 指定
*/

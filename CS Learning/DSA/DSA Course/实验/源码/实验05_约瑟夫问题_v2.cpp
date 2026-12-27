#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int bh;
    int mm;
    Node* hj;
};

bool readData(ifstream& sr, ofstream& sc, int& n, int& m, vector<int>& mm) {
    if (!(sr >> n >> m) || n <= 0 || m <= 0) {
        sc << "输入有误：人数和初始报数值应为正整数\n";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(sr >> x) || x <= 0) {
            sc << "输入有误：第 " << i + 1 << " 个人的密码应为正整数\n";
            return false;
        }
        mm.push_back(x);
    }
    return true;
}

// 不带头结点的循环链表，返回尾结点，它的 hj 就是 1 号
Node* createRing(const vector<int>& mm) {
    Node* tou = NULL;
    Node* wei = NULL;
    int n = mm.size();
    for (int i = 0; i < n; ++i) {
        Node* p = new Node;
        p->bh = i + 1;
        p->mm = mm[i];
        if (tou == NULL) tou = p;
        else wei->hj = p;
        wei = p;
    }
    wei->hj = tou;
    return wei;
}

// qq 是下一个报 1 的人的前一个，删结点要用前驱
void solveJosephus(Node* qq, int n, int m, ofstream& sc) {
    int kd = n > 20 ? to_string(n).size() : 1;
    for (int sy = n; sy > 0; --sy) {
        int bs = (m - 1) % sy;      // 整圈的不用真走
        for (int i = 0; i < bs; ++i) qq = qq->hj;

        Node* dq = qq->hj;
        int yc = n - sy;
        if (yc > 0) sc << (yc % 20 == 0 ? " ->\n" : " -> ");   // 20 个一行
        sc << setw(kd) << dq->bh;
        m = dq->mm;
        qq->hj = dq->hj;
        delete dq;
    }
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

    int n, m;
    vector<int> mm;
    if (!readData(sr, sc, n, m, mm)) return 1;

    Node* wei = createRing(mm);
    sc << "【约瑟夫环出列结果】总人数: " << n << "，初始上限: " << m << "\n";
    sc << "出列顺序:\n";
    solveJosephus(wei, n, m, sc);
    return 0;
}

/*
输入第一行是人数 n 和初始上限 m，第二行是 n 个人的密码，比如：
7 20
3 1 7 2 4 8 4
文件名可以跟在命令后面：先输入，后输出
*/

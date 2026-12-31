#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int id;
    int pwd;
    Node* next;
};

bool readData(ifstream& fin, ofstream& fout, int& n, int& m, vector<int>& pwd) {
    if (!(fin >> n >> m) || n <= 0 || m <= 0) {
        fout << "输入有误：人数和初始报数值应为正整数\n";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(fin >> x) || x <= 0) {
            fout << "输入有误：第 " << i + 1 << " 个人的密码应为正整数\n";
            return false;
        }
        pwd.push_back(x);
    }
    return true;
}

// 不带头结点的循环链表，返回尾结点，它的 next 就是 1 号
Node* createRing(const vector<int>& pwd) {
    Node* first = NULL;
    Node* tail = NULL;
    int n = pwd.size();
    for (int i = 0; i < n; ++i) {
        Node* p = new Node;
        p->id = i + 1;
        p->pwd = pwd[i];
        if (first == NULL) first = p;
        else tail->next = p;
        tail = p;
    }
    tail->next = first;
    return tail;
}

// pre 是下一个报 1 的人的前一个，删结点要用前驱
void solveJosephus(Node* pre, int n, int m, ofstream& fout) {
    int width = n > 20 ? to_string(n).size() : 1;
    for (int left = n; left > 0; --left) {
        int step = (m - 1) % left;      // 整圈的不用真走
        for (int i = 0; i < step; ++i) pre = pre->next;

        Node* cur = pre->next;
        int done = n - left;
        if (done > 0) fout << (done % 20 == 0 ? " ->\n" : " -> ");   // 20 个一行
        fout << setw(width) << cur->id;
        m = cur->pwd;
        pre->next = cur->next;
        delete cur;
    }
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

    int n, m;
    vector<int> pwd;
    if (!readData(fin, fout, n, m, pwd)) return 1;

    Node* tail = createRing(pwd);
    fout << "【约瑟夫环出列结果】总人数: " << n << "，初始上限: " << m << "\n";
    fout << "出列顺序:\n";
    solveJosephus(tail, n, m, fout);
    return 0;
}

/*
输入第一行是人数 n 和初始上限 m，第二行是 n 个人的密码，比如：
7 20
3 1 7 2 4 8 4
文件名可以跟在命令后面：先输入，后输出
*/

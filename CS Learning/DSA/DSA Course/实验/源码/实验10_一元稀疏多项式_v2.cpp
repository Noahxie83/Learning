#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// 头结点 xs 存项数
struct TermNode {
    int xs;
    int zs;
    TermNode* hj;
};

TermNode* newTerm(int xs, int zs) {
    TermNode* p = new TermNode;
    p->xs = xs;
    p->zs = zs;
    p->hj = nullptr;
    return p;
}

TermNode* createPoly() {
    return newTerm(0, 0);
}

void freePoly(TermNode* tou) {
    while (tou != nullptr) {
        TermNode* hj = tou->hj;
        delete tou;
        tou = hj;
    }
}

// 按指数降序插，指数相同就合并
void insertTerm(TermNode* tou, int xs, int zs) {
    if (xs == 0) return;
    TermNode* qq = tou;
    while (qq->hj != nullptr && qq->hj->zs > zs)
        qq = qq->hj;

    TermNode* dq = qq->hj;
    if (dq == nullptr || dq->zs < zs) {
        TermNode* xjd = newTerm(xs, zs);
        xjd->hj = dq;
        qq->hj = xjd;
        tou->xs++;
        return;
    }
    dq->xs += xs;
    if (dq->xs == 0) {
        // 合并后为 0 就删掉
        qq->hj = dq->hj;
        delete dq;
        tou->xs--;
    }
}

TermNode* appendTerm(TermNode* tou, TermNode* wei, int xs, int zs) {
    if (xs == 0) return wei;
    wei->hj = newTerm(xs, zs);
    tou->xs++;
    return wei->hj;
}

// 两个都是降序，归并着加
TermNode* addPoly(TermNode* a, TermNode* b) {
    TermNode* jg = createPoly();
    TermNode* wei = jg;
    TermNode* p = a->hj;
    TermNode* q = b->hj;
    while (p != nullptr && q != nullptr) {
        if (p->zs > q->zs) {
            wei = appendTerm(jg, wei, p->xs, p->zs);
            p = p->hj;
        } else if (p->zs < q->zs) {
            wei = appendTerm(jg, wei, q->xs, q->zs);
            q = q->hj;
        } else {
            wei = appendTerm(jg, wei, p->xs + q->xs, p->zs);
            p = p->hj;
            q = q->hj;
        }
    }
    if (p == nullptr) p = q;
    while (p != nullptr) {
        wei = appendTerm(jg, wei, p->xs, p->zs);
        p = p->hj;
    }
    return jg;
}

// b 的系数取反再加
TermNode* subPoly(TermNode* a, TermNode* b) {
    TermNode* qf = createPoly();
    TermNode* wei = qf;
    for (TermNode* p = b->hj; p != nullptr; p = p->hj)
        wei = appendTerm(qf, wei, -p->xs, p->zs);
    TermNode* jg = addPoly(a, qf);
    freePoly(qf);
    return jg;
}

// 快速幂
double calcPower(double ds, int zs) {
    double jg = 1;
    while (zs > 0) {
        if (zs % 2 == 1) jg *= ds;
        ds *= ds;
        zs /= 2;
    }
    return jg;
}

double evalPoly(TermNode* tou, double x) {
    double zh = 0;
    for (TermNode* p = tou->hj; p != nullptr; p = p->hj)
        zh += p->xs * calcPower(x, p->zs);
    return zh;
}

bool readPoly(ifstream& sr, TermNode* tou) {
    string yh;
    if (!getline(sr, yh)) return false;
    istringstream hl(yh);
    int n;
    if (!(hl >> n) || n < 0) return false;
    for (int i = 0; i < n; i++) {
        int xs, zs;
        if (!(hl >> xs >> zs) || zs < 0) return false;
        insertTerm(tou, xs, zs);
    }
    // 后面还有数说明和 n 对不上
    string dy;
    return !(hl >> dy);
}

bool readX(ifstream& sr, double& x) {
    string yh, dy;
    if (!getline(sr, yh)) return false;
    istringstream hl(yh);
    return (hl >> x) && !(hl >> dy);
}

void printAlgebra(ofstream& sc, TermNode* tou) {
    if (tou->hj == nullptr) sc << "0";
    for (TermNode* p = tou->hj; p != nullptr; p = p->hj) {
        long long c = p->xs;
        if (p != tou->hj) sc << (c > 0 ? " + " : " - ");
        else if (c < 0) sc << "-";
        if (c < 0) c = -c;
        if (c != 1 || p->zs == 0) sc << c;    // 系数是 1 就只写 x，常数项除外
        if (p->zs > 0) sc << "x";
        if (p->zs > 1) sc << "^" << p->zs;
    }
    sc << "\n";
}

void printPoly(ofstream& sc, const string& mz, TermNode* tou, double x) {
    sc << "[多项式 " << mz << "]\n  序列表示: " << tou->xs;
    for (TermNode* p = tou->hj; p != nullptr; p = p->hj)
        sc << "," << p->xs << "," << p->zs;
    sc << "\n  代数形式: ";
    printAlgebra(sc, tou);
    sc << "  代入 x = " << setprecision(6) << x << " 的结果: "
       << setprecision(10) << evalPoly(tou, x) << "\n\n";
}

int main(int argc, char* argv[]) {
    string srm = argc > 1 ? argv[1] : "input.txt";
    string scm = argc > 2 ? argv[2] : "output.txt";
    if (srm == scm) {
        cout << "输入文件和输出文件不能同名" << endl;
        return 1;
    }
    ifstream sr(srm);
    if (!sr) {
        cout << "打不开输入文件 " << srm << endl;
        return 1;
    }
    TermNode* a = createPoly();
    TermNode* b = createPoly();
    double x;
    bool zq = readPoly(sr, a) && readPoly(sr, b) && readX(sr, x);
    sr.close();

    ofstream sc(scm);
    if (!sc) {
        cout << "无法写入 " << scm << endl;
        freePoly(a);
        freePoly(b);
        return 1;
    }
    if (zq) {
        TermNode* he = addPoly(a, b);
        TermNode* cha = subPoly(a, b);
        printPoly(sc, "a", a, x);
        printPoly(sc, "b", b, x);
        printPoly(sc, "a+b", he, x);
        printPoly(sc, "a-b", cha, x);
        freePoly(he);
        freePoly(cha);
    } else {
        sc << "输入有误：前两行是“项数 系数 指数 ...”，第三行是 x\n";
    }

    freePoly(a);
    freePoly(b);
    return zq ? 0 : 1;
}

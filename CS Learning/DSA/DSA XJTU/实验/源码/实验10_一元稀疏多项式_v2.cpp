#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// 头结点 coef 存项数
struct TermNode {
    int coef;
    int exp;
    TermNode* next;
};

TermNode* newTerm(int coef, int exp) {
    TermNode* p = new TermNode;
    p->coef = coef;
    p->exp = exp;
    p->next = nullptr;
    return p;
}

TermNode* createPoly() {
    return newTerm(0, 0);
}

void freePoly(TermNode* head) {
    while (head != nullptr) {
        TermNode* next = head->next;
        delete head;
        head = next;
    }
}

// 按指数降序插，指数相同就合并
void insertTerm(TermNode* head, int coef, int exp) {
    if (coef == 0) return;
    TermNode* prev = head;
    while (prev->next != nullptr && prev->next->exp > exp)
        prev = prev->next;

    TermNode* cur = prev->next;
    if (cur == nullptr || cur->exp < exp) {
        TermNode* node = newTerm(coef, exp);
        node->next = cur;
        prev->next = node;
        head->coef++;
        return;
    }
    cur->coef += coef;
    if (cur->coef == 0) {
        // 合并后为 0 就删掉
        prev->next = cur->next;
        delete cur;
        head->coef--;
    }
}

TermNode* appendTerm(TermNode* head, TermNode* tail, int coef, int exp) {
    if (coef == 0) return tail;
    tail->next = newTerm(coef, exp);
    head->coef++;
    return tail->next;
}

// 两个都是降序，归并着加
TermNode* addPoly(TermNode* a, TermNode* b) {
    TermNode* sum = createPoly();
    TermNode* tail = sum;
    TermNode* p = a->next;
    TermNode* q = b->next;
    while (p != nullptr && q != nullptr) {
        if (p->exp > q->exp) {
            tail = appendTerm(sum, tail, p->coef, p->exp);
            p = p->next;
        } else if (p->exp < q->exp) {
            tail = appendTerm(sum, tail, q->coef, q->exp);
            q = q->next;
        } else {
            tail = appendTerm(sum, tail, p->coef + q->coef, p->exp);
            p = p->next;
            q = q->next;
        }
    }
    if (p == nullptr) p = q;
    while (p != nullptr) {
        tail = appendTerm(sum, tail, p->coef, p->exp);
        p = p->next;
    }
    return sum;
}

// b 的系数取反再加
TermNode* subPoly(TermNode* a, TermNode* b) {
    TermNode* neg = createPoly();
    TermNode* tail = neg;
    for (TermNode* p = b->next; p != nullptr; p = p->next)
        tail = appendTerm(neg, tail, -p->coef, p->exp);
    TermNode* diff = addPoly(a, neg);
    freePoly(neg);
    return diff;
}

// 快速幂
double calcPower(double base, int exp) {
    double result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) result *= base;
        base *= base;
        exp /= 2;
    }
    return result;
}

double evalPoly(TermNode* head, double x) {
    double sum = 0;
    for (TermNode* p = head->next; p != nullptr; p = p->next)
        sum += p->coef * calcPower(x, p->exp);
    return sum;
}

bool readPoly(ifstream& fin, TermNode* head) {
    string line;
    if (!getline(fin, line)) return false;
    istringstream iss(line);
    int n;
    if (!(iss >> n) || n < 0) return false;
    for (int i = 0; i < n; i++) {
        int coef, exp;
        if (!(iss >> coef >> exp) || exp < 0) return false;
        insertTerm(head, coef, exp);
    }
    // 后面还有数说明和 n 对不上
    string extra;
    return !(iss >> extra);
}

bool readX(ifstream& fin, double& x) {
    string line, extra;
    if (!getline(fin, line)) return false;
    istringstream iss(line);
    return (iss >> x) && !(iss >> extra);
}

void printAlgebra(ofstream& fout, TermNode* head) {
    if (head->next == nullptr) fout << "0";
    for (TermNode* p = head->next; p != nullptr; p = p->next) {
        long long c = p->coef;
        if (p != head->next) fout << (c > 0 ? " + " : " - ");
        else if (c < 0) fout << "-";
        if (c < 0) c = -c;
        if (c != 1 || p->exp == 0) fout << c;    // 系数是 1 就只写 x，常数项除外
        if (p->exp > 0) fout << "x";
        if (p->exp > 1) fout << "^" << p->exp;
    }
    fout << "\n";
}

void printPoly(ofstream& fout, const string& name, TermNode* head, double x) {
    fout << "[多项式 " << name << "]\n  序列表示: " << head->coef;
    for (TermNode* p = head->next; p != nullptr; p = p->next)
        fout << "," << p->coef << "," << p->exp;
    fout << "\n  代数形式: ";
    printAlgebra(fout, head);
    fout << "  代入 x = " << setprecision(6) << x << " 的结果: "
         << setprecision(10) << evalPoly(head, x) << "\n\n";
}

int main(int argc, char* argv[]) {
    string inName = argc > 1 ? argv[1] : "input.txt";
    string outName = argc > 2 ? argv[2] : "output.txt";
    if (inName == outName) {
        cout << "输入文件和输出文件不能同名" << endl;
        return 1;
    }
    ifstream fin(inName);
    if (!fin) {
        cout << "打不开输入文件 " << inName << endl;
        return 1;
    }
    TermNode* a = createPoly();
    TermNode* b = createPoly();
    double x;
    bool ok = readPoly(fin, a) && readPoly(fin, b) && readX(fin, x);
    fin.close();

    ofstream fout(outName);
    if (!fout) {
        cout << "无法写入 " << outName << endl;
        freePoly(a);
        freePoly(b);
        return 1;
    }
    if (ok) {
        TermNode* sum = addPoly(a, b);
        TermNode* diff = subPoly(a, b);
        printPoly(fout, "a", a, x);
        printPoly(fout, "b", b, x);
        printPoly(fout, "a+b", sum, x);
        printPoly(fout, "a-b", diff, x);
        freePoly(sum);
        freePoly(diff);
    } else {
        fout << "输入有误：前两行是“项数 系数 指数 ...”，第三行是 x\n";
    }

    freePoly(a);
    freePoly(b);
    return ok ? 0 : 1;
}

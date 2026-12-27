#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int MAXN = 5000;

struct TreeNode {
    int zhi;
    int gd;     // 只有 AVL 用
    TreeNode* zz;
    TreeNode* yz;
};

// 静态链表，zz、yz 存下标，0 为空
struct StaticNode {
    int zhi;
    int zz;
    int yz;
};

StaticNode jts[MAXN + 1];
int jds = 0;

TreeNode* newNode(int gjz) {
    TreeNode* p = new TreeNode;
    p->zhi = gjz;
    p->gd = 1;
    p->zz = p->yz = nullptr;
    return p;
}

TreeNode* insertNode(TreeNode* gen, int gjz) {
    if (gen == nullptr) return newNode(gjz);
    if (gjz < gen->zhi) gen->zz = insertNode(gen->zz, gjz);
    else if (gjz > gen->zhi) gen->yz = insertNode(gen->yz, gjz);
    return gen;
}

void inorder(TreeNode* gen, ofstream& sc) {
    if (gen == nullptr) return;
    inorder(gen->zz, sc);
    sc << gen->zhi << " ";
    inorder(gen->yz, sc);
}

void sumDepth(TreeNode* gen, int sd, int& zh, int& gs) {
    if (gen == nullptr) return;
    zh += sd;
    gs++;
    sumDepth(gen->zz, sd + 1, zh, gs);
    sumDepth(gen->yz, sd + 1, zh, gs);
}

double getASL(TreeNode* gen) {
    int zh = 0, gs = 0;
    sumDepth(gen, 1, zh, gs);
    return gs == 0 ? 0 : (double)zh / gs;
}

bool deleteNode(TreeNode*& gen, int scz) {
    TreeNode* p = gen;
    TreeNode* fq = nullptr;
    while (p != nullptr && p->zhi != scz) {
        fq = p;
        p = scz < p->zhi ? p->zz : p->yz;
    }
    if (p == nullptr) return false;

    if (p->zz != nullptr && p->yz != nullptr) {
        // 双孩子用右子树最小结点替换
        TreeNode* hj = p->yz;
        fq = p;
        while (hj->zz != nullptr) {
            fq = hj;
            hj = hj->zz;
        }
        p->zhi = hj->zhi;
        p = hj;
    }

    // 到这里 p 最多一个孩子，直接接到父结点上
    TreeNode* hz = p->zz != nullptr ? p->zz : p->yz;
    if (fq == nullptr) gen = hz;
    else if (fq->zz == p) fq->zz = hz;
    else fq->yz = hz;
    delete p;
    return true;
}

void freeTree(TreeNode* gen) {
    if (gen == nullptr) return;
    freeTree(gen->zz);
    freeTree(gen->yz);
    delete gen;
}

int insertStatic(int gen, int gjz) {
    if (gen == 0) {
        jds++;
        jts[jds].zhi = gjz;
        jts[jds].zz = jts[jds].yz = 0;
        return jds;
    }
    if (gjz < jts[gen].zhi) jts[gen].zz = insertStatic(jts[gen].zz, gjz);
    else if (gjz > jts[gen].zhi) jts[gen].yz = insertStatic(jts[gen].yz, gjz);
    return gen;
}

void inorderStatic(int gen, ofstream& sc) {
    if (gen == 0) return;
    inorderStatic(jts[gen].zz, sc);
    sc << jts[gen].zhi << " ";
    inorderStatic(jts[gen].yz, sc);
}

void sumDepthStatic(int gen, int sd, int& zh, int& gs) {
    if (gen == 0) return;
    zh += sd;
    gs++;
    sumDepthStatic(jts[gen].zz, sd + 1, zh, gs);
    sumDepthStatic(jts[gen].yz, sd + 1, zh, gs);
}

double getASLStatic(int gen) {
    int zh = 0, gs = 0;
    sumDepthStatic(gen, 1, zh, gs);
    return gs == 0 ? 0 : (double)zh / gs;
}

bool deleteStatic(int& gen, int scz) {
    int p = gen, fq = 0;
    while (p != 0 && jts[p].zhi != scz) {
        fq = p;
        p = scz < jts[p].zhi ? jts[p].zz : jts[p].yz;
    }
    if (p == 0) return false;

    if (jts[p].zz != 0 && jts[p].yz != 0) {
        int hj = jts[p].yz;
        fq = p;
        while (jts[hj].zz != 0) {
            fq = hj;
            hj = jts[hj].zz;
        }
        jts[p].zhi = jts[hj].zhi;
        p = hj;
    }

    int hz = jts[p].zz != 0 ? jts[p].zz : jts[p].yz;
    if (fq == 0) gen = hz;
    else if (jts[fq].zz == p) jts[fq].zz = hz;
    else jts[fq].yz = hz;
    return true;
}

int getHeight(TreeNode* p) {
    return p == nullptr ? 0 : p->gd;
}

void updateHeight(TreeNode* p) {
    int l = getHeight(p->zz), r = getHeight(p->yz);
    p->gd = (l > r ? l : r) + 1;
}

TreeNode* rotateRight(TreeNode* gen) {
    TreeNode* p = gen->zz;
    gen->zz = p->yz;
    p->yz = gen;
    updateHeight(gen);
    updateHeight(p);
    return p;
}

TreeNode* rotateLeft(TreeNode* gen) {
    TreeNode* p = gen->yz;
    gen->yz = p->zz;
    p->zz = gen;
    updateHeight(gen);
    updateHeight(p);
    return p;
}

TreeNode* insertAVL(TreeNode* gen, int gjz) {
    if (gen == nullptr) return newNode(gjz);
    if (gjz < gen->zhi) gen->zz = insertAVL(gen->zz, gjz);
    else if (gjz > gen->zhi) gen->yz = insertAVL(gen->yz, gjz);
    else return gen;

    updateHeight(gen);
    int ph = getHeight(gen->zz) - getHeight(gen->yz);
    if (ph > 1) {
        // LR，先左旋变成 LL
        if (gjz > gen->zz->zhi) gen->zz = rotateLeft(gen->zz);
        gen = rotateRight(gen);
    } else if (ph < -1) {
        // RL，先右旋变成 RR
        if (gjz < gen->yz->zhi) gen->yz = rotateRight(gen->yz);
        gen = rotateLeft(gen);
    }
    return gen;
}

// 读一行整数，太多或有非法字符返回 -1
int readInts(ifstream& sr, int a[], int sx) {
    string yh;
    if (!getline(sr, yh)) return 0;
    istringstream hl(yh);
    int n = 0, v;
    while (hl >> v) {
        if (n == sx) return -1;
        a[n++] = v;
    }
    if (!hl.eof()) return -1;
    return n;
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
    static int xl[MAXN];
    int scz;
    int n = readInts(sr, xl, MAXN);
    bool zq = n > 0 && readInts(sr, &scz, 1) == 1;
    sr.close();

    ofstream sc(scm);
    if (!sc) {
        cout << "无法写入 " << scm << endl;
        return 1;
    }
    if (!zq) {
        sc << "输入有误：第一行应为整数数列，第二行应为要删除的一个整数\n";
        return 1;
    }

    TreeNode* pxs = nullptr;
    TreeNode* phs = nullptr;
    int gen = 0;
    for (int i = 0; i < n; i++) {
        pxs = insertNode(pxs, xl[i]);
        gen = insertStatic(gen, xl[i]);
        phs = insertAVL(phs, xl[i]);
    }

    sc << fixed << setprecision(3);

    sc << "[一] 二叉链表 - 二叉排序树\n中序结果: ";
    inorder(pxs, sc);
    sc << "\n平均查找长度(ASL): " << getASL(pxs) << "\n";
    if (deleteNode(pxs, scz)) {
        sc << "删除 " << scz << " 后中序: ";
        if (pxs == nullptr) sc << "(空)";
        inorder(pxs, sc);
        sc << "\n";
    } else {
        sc << "无" << scz << "\n";
    }

    sc << "\n[二] 静态链表 - 二叉排序树\n中序结果: ";
    inorderStatic(gen, sc);
    sc << "\n平均查找长度(ASL): " << getASLStatic(gen) << "\n";
    if (deleteStatic(gen, scz)) {
        sc << "删除 " << scz << " 后中序: ";
        if (gen == 0) sc << "(空)";
        inorderStatic(gen, sc);
        sc << "\n";
    } else {
        sc << "无" << scz << "\n";
    }

    sc << "\n[三] 平衡二叉树 (AVL)\n中序结果: ";
    inorder(phs, sc);
    sc << "\n平均查找长度(ASL): " << getASL(phs) << "\n";

    freeTree(pxs);
    freeTree(phs);
    return 0;
}

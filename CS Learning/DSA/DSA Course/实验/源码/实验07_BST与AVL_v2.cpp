#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int MAXN = 5000;

struct TreeNode {
    int data;
    int height;     // 只有 AVL 用
    TreeNode* left;
    TreeNode* right;
};

// 静态链表，left、right 存下标，0 为空
struct StaticNode {
    int data;
    int left;
    int right;
};

StaticNode st[MAXN + 1];
int stCount = 0;

TreeNode* newNode(int key) {
    TreeNode* p = new TreeNode;
    p->data = key;
    p->height = 1;
    p->left = p->right = nullptr;
    return p;
}

TreeNode* insertNode(TreeNode* root, int key) {
    if (root == nullptr) return newNode(key);
    if (key < root->data) root->left = insertNode(root->left, key);
    else if (key > root->data) root->right = insertNode(root->right, key);
    return root;
}

void inorder(TreeNode* root, ofstream& fout) {
    if (root == nullptr) return;
    inorder(root->left, fout);
    fout << root->data << " ";
    inorder(root->right, fout);
}

void sumDepth(TreeNode* root, int depth, int& sum, int& count) {
    if (root == nullptr) return;
    sum += depth;
    count++;
    sumDepth(root->left, depth + 1, sum, count);
    sumDepth(root->right, depth + 1, sum, count);
}

double getASL(TreeNode* root) {
    int sum = 0, count = 0;
    sumDepth(root, 1, sum, count);
    return count == 0 ? 0 : (double)sum / count;
}

bool deleteNode(TreeNode*& root, int key) {
    TreeNode* p = root;
    TreeNode* parent = nullptr;
    while (p != nullptr && p->data != key) {
        parent = p;
        p = key < p->data ? p->left : p->right;
    }
    if (p == nullptr) return false;

    if (p->left != nullptr && p->right != nullptr) {
        // 双孩子用右子树最小结点替换
        TreeNode* next = p->right;
        parent = p;
        while (next->left != nullptr) {
            parent = next;
            next = next->left;
        }
        p->data = next->data;
        p = next;
    }

    // 到这里 p 最多一个孩子，直接接到父结点上
    TreeNode* child = p->left != nullptr ? p->left : p->right;
    if (parent == nullptr) root = child;
    else if (parent->left == p) parent->left = child;
    else parent->right = child;
    delete p;
    return true;
}

void freeTree(TreeNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int insertStatic(int root, int key) {
    if (root == 0) {
        stCount++;
        st[stCount].data = key;
        st[stCount].left = st[stCount].right = 0;
        return stCount;
    }
    if (key < st[root].data) st[root].left = insertStatic(st[root].left, key);
    else if (key > st[root].data) st[root].right = insertStatic(st[root].right, key);
    return root;
}

void inorderStatic(int root, ofstream& fout) {
    if (root == 0) return;
    inorderStatic(st[root].left, fout);
    fout << st[root].data << " ";
    inorderStatic(st[root].right, fout);
}

void sumDepthStatic(int root, int depth, int& sum, int& count) {
    if (root == 0) return;
    sum += depth;
    count++;
    sumDepthStatic(st[root].left, depth + 1, sum, count);
    sumDepthStatic(st[root].right, depth + 1, sum, count);
}

double getASLStatic(int root) {
    int sum = 0, count = 0;
    sumDepthStatic(root, 1, sum, count);
    return count == 0 ? 0 : (double)sum / count;
}

bool deleteStatic(int& root, int key) {
    int p = root, parent = 0;
    while (p != 0 && st[p].data != key) {
        parent = p;
        p = key < st[p].data ? st[p].left : st[p].right;
    }
    if (p == 0) return false;

    if (st[p].left != 0 && st[p].right != 0) {
        int next = st[p].right;
        parent = p;
        while (st[next].left != 0) {
            parent = next;
            next = st[next].left;
        }
        st[p].data = st[next].data;
        p = next;
    }

    int child = st[p].left != 0 ? st[p].left : st[p].right;
    if (parent == 0) root = child;
    else if (st[parent].left == p) st[parent].left = child;
    else st[parent].right = child;
    return true;
}

int getHeight(TreeNode* p) {
    return p == nullptr ? 0 : p->height;
}

void updateHeight(TreeNode* p) {
    int l = getHeight(p->left), r = getHeight(p->right);
    p->height = (l > r ? l : r) + 1;
}

TreeNode* rotateRight(TreeNode* root) {
    TreeNode* p = root->left;
    root->left = p->right;
    p->right = root;
    updateHeight(root);
    updateHeight(p);
    return p;
}

TreeNode* rotateLeft(TreeNode* root) {
    TreeNode* p = root->right;
    root->right = p->left;
    p->left = root;
    updateHeight(root);
    updateHeight(p);
    return p;
}

TreeNode* insertAVL(TreeNode* root, int key) {
    if (root == nullptr) return newNode(key);
    if (key < root->data) root->left = insertAVL(root->left, key);
    else if (key > root->data) root->right = insertAVL(root->right, key);
    else return root;

    updateHeight(root);
    int balance = getHeight(root->left) - getHeight(root->right);
    if (balance > 1) {
        // LR，先左旋变成 LL
        if (key > root->left->data) root->left = rotateLeft(root->left);
        root = rotateRight(root);
    } else if (balance < -1) {
        // RL，先右旋变成 RR
        if (key < root->right->data) root->right = rotateRight(root->right);
        root = rotateLeft(root);
    }
    return root;
}

// 读一行整数，太多或有非法字符返回 -1
int readInts(ifstream& fin, int a[], int maxCount) {
    string line;
    if (!getline(fin, line)) return 0;
    istringstream iss(line);
    int n = 0, v;
    while (iss >> v) {
        if (n == maxCount) return -1;
        a[n++] = v;
    }
    if (!iss.eof()) return -1;
    return n;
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
    static int num[MAXN];
    int x;
    int n = readInts(fin, num, MAXN);
    bool ok = n > 0 && readInts(fin, &x, 1) == 1;
    fin.close();

    ofstream fout(outName);
    if (!fout) {
        cout << "无法写入 " << outName << endl;
        return 1;
    }
    if (!ok) {
        fout << "输入有误：第一行应为整数数列，第二行应为要删除的一个整数\n";
        return 1;
    }

    TreeNode* bst = nullptr;
    TreeNode* avl = nullptr;
    int root = 0;
    for (int i = 0; i < n; i++) {
        bst = insertNode(bst, num[i]);
        root = insertStatic(root, num[i]);
        avl = insertAVL(avl, num[i]);
    }

    fout << fixed << setprecision(3);

    fout << "[一] 二叉链表 - 二叉排序树\n中序结果: ";
    inorder(bst, fout);
    fout << "\n平均查找长度(ASL): " << getASL(bst) << "\n";
    if (deleteNode(bst, x)) {
        fout << "删除 " << x << " 后中序: ";
        if (bst == nullptr) fout << "(空)";
        inorder(bst, fout);
        fout << "\n";
    } else {
        fout << "无" << x << "\n";
    }

    fout << "\n[二] 静态链表 - 二叉排序树\n中序结果: ";
    inorderStatic(root, fout);
    fout << "\n平均查找长度(ASL): " << getASLStatic(root) << "\n";
    if (deleteStatic(root, x)) {
        fout << "删除 " << x << " 后中序: ";
        if (root == 0) fout << "(空)";
        inorderStatic(root, fout);
        fout << "\n";
    } else {
        fout << "无" << x << "\n";
    }

    fout << "\n[三] 平衡二叉树 (AVL)\n中序结果: ";
    inorder(avl, fout);
    fout << "\n平均查找长度(ASL): " << getASL(avl) << "\n";

    freeTree(bst);
    freeTree(avl);
    return 0;
}

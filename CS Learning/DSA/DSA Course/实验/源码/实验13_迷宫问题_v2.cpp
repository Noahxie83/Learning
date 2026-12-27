#include <fstream>
#include <iostream>
#include <string>
using namespace std;

const int ROWS = 6, COLS = 8;

// 0 能走，1 是墙
const int mg[ROWS][COLS] = {
    {0, 0, 0, 1, 0, 0, 0, 1},
    {0, 1, 0, 1, 0, 1, 0, 1},
    {0, 1, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 1, 0},
    {1, 0, 1, 0, 1, 0, 0, 0},
    {1, 0, 1, 0, 1, 1, 1, 0}
};

// 右、下、左、上
const int fh[4] = {0, 1, 0, -1};
const int fl[4] = {1, 0, -1, 0};

struct Position {
    int h, l;
    int fx;    // 下一个要试的方向
};

struct PathStack {
    Position sz[ROWS * COLS];
    int gs = 0;

    bool empty() { return gs == 0; }
    Position& top() { return sz[gs - 1]; }
    void pop() { gs--; }
    void push(int h, int l) {
        sz[gs].h = h;
        sz[gs].l = l;
        sz[gs].fx = 0;
        gs++;
    }
};

bool inMaze(int h, int l) {
    return h >= 1 && h <= ROWS && l >= 1 && l <= COLS;
}

bool isOpen(int h, int l) {
    return inMaze(h, l) && mg[h - 1][l - 1] == 0;
}

bool readEntry(ifstream& sr, int& qdh, int& qdl) {
    string dy;
    if (!(sr >> qdh >> qdl)) return false;
    if (sr >> dy) return false;
    return inMaze(qdh, qdl);
}

bool findPath(int qdh, int qdl, PathStack& lj) {
    bool fw[ROWS + 1][COLS + 1] = {};
    if (!isOpen(qdh, qdl)) return false;
    lj.push(qdh, qdl);
    fw[qdh][qdl] = true;

    while (!lj.empty()) {
        Position& dq = lj.top();
        if (dq.h == ROWS && dq.l == COLS) return true;
        if (dq.fx == 4) {
            lj.pop();    // 四个方向都试过了，退一格
            continue;
        }
        int xyh = dq.h + fh[dq.fx];
        int xyl = dq.l + fl[dq.fx];
        dq.fx++;
        if (isOpen(xyh, xyl) && !fw[xyh][xyl]) {
            fw[xyh][xyl] = true;    // 退栈后保留标记，避免重复进死路
            lj.push(xyh, xyl);
        }
    }
    return false;
}

void printPath(ofstream& sc, PathStack& lj) {
    sc << "状态: 已找到通路，共 " << lj.gs - 1 << " 步" << endl;
    sc << "行进路线: ";
    for (int i = 0; i < lj.gs; i++) {
        if (i > 0) sc << (i % 8 == 0 ? " ->\n          " : " -> ");
        sc << "[" << lj.sz[i].h << "," << lj.sz[i].l << "]";
    }
    sc << endl;

    char dt[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            dt[i][j] = mg[i][j] == 1 ? '#' : '.';
    for (int i = 0; i < lj.gs; i++)
        dt[lj.sz[i].h - 1][lj.sz[i].l - 1] = '*';
    dt[lj.sz[0].h - 1][lj.sz[0].l - 1] = 'S';
    dt[ROWS - 1][COLS - 1] = 'E';

    sc << endl << "路线图（S 起点，E 终点，* 路径，. 空地，# 墙）:" << endl;
    for (int i = 0; i < ROWS; i++) {
        sc << " ";
        for (int j = 0; j < COLS; j++) sc << ' ' << dt[i][j];
        sc << endl;
    }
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
    int qdh, qdl;
    bool zq = readEntry(sr, qdh, qdl);
    sr.close();

    ofstream sc(scm);
    if (!sc) {
        cout << "无法写入 " << scm << endl;
        return 1;
    }
    sc << "\xEF\xBB\xBF";    // UTF-8 文件头，Windows 下中文不乱码
    if (!zq) {
        sc << "入口坐标有误，应为迷宫内的行号和列号，例如 1 1" << endl;
        return 1;
    }

    sc << "【迷宫求解结果】入口: (" << qdh << "," << qdl << ")  出口: (" << ROWS << "," << COLS << ")" << endl;
    PathStack lj;
    if (findPath(qdh, qdl, lj)) printPath(sc, lj);
    else sc << "状态: 没有通路" << endl;
    return 0;
}

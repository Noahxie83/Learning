#include <fstream>
#include <iostream>
#include <string>
using namespace std;

const int ROWS = 6, COLS = 8;

// 0 能走，1 是墙
const int maze[ROWS][COLS] = {
    {0, 0, 0, 1, 0, 0, 0, 1},
    {0, 1, 0, 1, 0, 1, 0, 1},
    {0, 1, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 1, 0},
    {1, 0, 1, 0, 1, 0, 0, 0},
    {1, 0, 1, 0, 1, 1, 1, 0}
};

// 右、下、左、上
const int dRow[4] = {0, 1, 0, -1};
const int dCol[4] = {1, 0, -1, 0};

struct Position {
    int row, col;
    int dir;    // 下一个要试的方向
};

struct PathStack {
    Position data[ROWS * COLS];
    int size = 0;

    bool empty() { return size == 0; }
    Position& top() { return data[size - 1]; }
    void pop() { size--; }
    void push(int row, int col) {
        data[size].row = row;
        data[size].col = col;
        data[size].dir = 0;
        size++;
    }
};

bool inMaze(int row, int col) {
    return row >= 1 && row <= ROWS && col >= 1 && col <= COLS;
}

bool isOpen(int row, int col) {
    return inMaze(row, col) && maze[row - 1][col - 1] == 0;
}

bool readEntry(ifstream& fin, int& row, int& col) {
    string extra;
    if (!(fin >> row >> col)) return false;
    if (fin >> extra) return false;
    return inMaze(row, col);
}

bool findPath(int row, int col, PathStack& path) {
    bool visited[ROWS + 1][COLS + 1] = {};
    if (!isOpen(row, col)) return false;
    path.push(row, col);
    visited[row][col] = true;

    while (!path.empty()) {
        Position& cur = path.top();
        if (cur.row == ROWS && cur.col == COLS) return true;
        if (cur.dir == 4) {
            path.pop();    // 四个方向都试过了，退一格
            continue;
        }
        int nextRow = cur.row + dRow[cur.dir];
        int nextCol = cur.col + dCol[cur.dir];
        cur.dir++;
        if (isOpen(nextRow, nextCol) && !visited[nextRow][nextCol]) {
            visited[nextRow][nextCol] = true;    // 退栈后保留标记，避免重复进死路
            path.push(nextRow, nextCol);
        }
    }
    return false;
}

void printPath(ofstream& fout, PathStack& path) {
    fout << "状态: 已找到通路，共 " << path.size - 1 << " 步" << endl;
    fout << "行进路线: ";
    for (int i = 0; i < path.size; i++) {
        if (i > 0) fout << (i % 8 == 0 ? " ->\n          " : " -> ");
        fout << "[" << path.data[i].row << "," << path.data[i].col << "]";
    }
    fout << endl;

    char map[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            map[i][j] = maze[i][j] == 1 ? '#' : '.';
    for (int i = 0; i < path.size; i++)
        map[path.data[i].row - 1][path.data[i].col - 1] = '*';
    map[path.data[0].row - 1][path.data[0].col - 1] = 'S';
    map[ROWS - 1][COLS - 1] = 'E';

    fout << endl << "路线图（S 起点，E 终点，* 路径，. 空地，# 墙）:" << endl;
    for (int i = 0; i < ROWS; i++) {
        fout << " ";
        for (int j = 0; j < COLS; j++) fout << ' ' << map[i][j];
        fout << endl;
    }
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
    int row, col;
    bool ok = readEntry(fin, row, col);
    fin.close();

    ofstream fout(outName);
    if (!fout) {
        cout << "无法写入 " << outName << endl;
        return 1;
    }
    fout << "\xEF\xBB\xBF";    // UTF-8 文件头，Windows 下中文不乱码
    if (!ok) {
        fout << "入口坐标有误，应为迷宫内的行号和列号，例如 1 1" << endl;
        return 1;
    }

    fout << "【迷宫求解结果】入口: (" << row << "," << col << ")  出口: (" << ROWS << "," << COLS << ")" << endl;
    PathStack path;
    if (findPath(row, col, path)) printPath(fout, path);
    else fout << "状态: 没有通路" << endl;
    return 0;
}

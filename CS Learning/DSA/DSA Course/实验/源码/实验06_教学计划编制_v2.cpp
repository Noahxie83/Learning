#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int MAX_COURSE = 100;
const int MAX_TERM = 12;

struct CourseInfo {
    string kch;
    int xf;
    int xx[MAX_COURSE];
    int xxs;
    int sd;     // 从这门课往后最少还要几个学期
    int xq;
};

struct PlanLimit {
    int mxq;
    int zdf;
    int zgf;
};

CourseInfo kc[MAX_COURSE];
int xqs, sxf, kcs;
int cl = 0;     // 0 是两种都排，1 均匀，2 靠前
long long zxf = 0;

int kcx[MAX_COURSE];
int gys[MAX_COURSE + 1];   // 第 i 门到最后一门学分的最大公约数
int xqf[MAX_TERM + 1];

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int findCourse(const string& kch) {
    for (int i = 0; i < kcs; i++)
        if (kc[i].kch == kch) return i;
    return -1;
}

bool validId(const string& kch) {
    if (kch.size() != 3) return false;
    for (int i = 0; i < 3; i++)
        if (!isalnum((unsigned char)kch[i])) return false;
    return true;
}

bool readLine(ifstream& sr, string& yh) {
    while (getline(sr, yh))
        if (yh.find_first_not_of(" \t\r") != string::npos) return true;
    return false;
}

bool readData(ifstream& sr, string& ts) {
    string yh, xxw[MAX_COURSE];
    ts = "输入有误：数据格式或范围不对。";

    if (!readLine(sr, yh)) return false;
    istringstream sh(yh);
    if (!(sh >> xqs >> sxf >> kcs)) return false;
    if (xqs < 1 || xqs > MAX_TERM || sxf < 1) return false;
    if (kcs < 1 || kcs >= MAX_COURSE) return false;
    string lx;
    if (sh >> lx) {             // 没写第 4 个数就按 0 算
        if (lx != "0" && lx != "1" && lx != "2") return false;
        cl = lx[0] - '0';
    }

    for (int i = 0; i < kcs; i++) {
        if (!readLine(sr, yh)) return false;
        istringstream hl(yh);
        if (!(hl >> kc[i].kch >> kc[i].xf)) return false;
        if (!validId(kc[i].kch) || kc[i].xf <= 0) return false;
        for (int j = 0; j < i; j++) {
            if (kc[j].kch == kc[i].kch) {
                ts = "输入有误：课程号 " + kc[i].kch + " 重复。";
                return false;
            }
        }
        getline(hl, xxw[i]);
        zxf += kc[i].xf;
    }

    // 先修课可能写在后面，读完再转下标
    for (int i = 0; i < kcs; i++) {
        CourseInfo& c = kc[i];
        istringstream hl(xxw[i]);
        string mz;
        c.xxs = 0;
        while (hl >> mz) {
            int k = findCourse(mz);
            if (k == -1) {
                ts = "输入有误：" + c.kch + " 的先修课 " + mz + " 不在课程表中。";
                return false;
            }
            for (int j = 0; j < c.xxs; j++)
                if (c.xx[j] == k) return false;
            c.xx[c.xxs++] = k;
        }
    }
    return true;
}

// 倒着拓扑排序，先放没有后续课的，有环就返回 false
bool sortCourses() {
    int hxs[MAX_COURSE] = {0};
    bool wc[MAX_COURSE] = {false};
    for (int i = 0; i < kcs; i++) {
        kc[i].sd = 1;
        for (int j = 0; j < kc[i].xxs; j++)
            hxs[kc[i].xx[j]]++;
    }

    gys[kcs] = 0;
    for (int wz = kcs - 1; wz >= 0; wz--) {
        int k = -1;
        for (int i = 0; i < kcs; i++) {
            if (wc[i] || hxs[i] > 0) continue;
            if (k == -1 || kc[i].sd < kc[k].sd ||
                (kc[i].sd == kc[k].sd && kc[i].xf < kc[k].xf))
                k = i;
        }
        if (k == -1) return false;

        wc[k] = true;
        kcx[wz] = k;
        gys[wz] = gcd(kc[k].xf, gys[wz + 1]);
        for (int j = 0; j < kc[k].xxs; j++) {
            CourseInfo& p = kc[kc[k].xx[j]];
            hxs[kc[k].xx[j]]--;
            if (p.sd < kc[k].sd + 1) p.sd = kc[k].sd + 1;
        }
    }
    return true;
}

// 剪枝：剩下的学分都是 dw 的倍数，看各学期还能不能正好放下
bool hasRoom(int wz, long long syf, const PlanLimit& xz) {
    long long dw = wz == kcs ? 1 : gys[wz];
    long long zs = 0, zd = 0;
    for (int t = 1; t <= xz.mxq; t++) {
        long long kf = (xz.zgf - xqf[t]) / dw;
        long long qs = 0;
        if (xqf[t] < xz.zdf)
            qs = (xz.zdf - xqf[t] + dw - 1) / dw;
        if (qs > kf) return false;
        zs += qs * dw;
        zd += kf * dw;
    }
    return zs <= syf && syf <= zd;
}

bool placeCourse(int wz, long long syf, const PlanLimit& xz, int dcl) {
    if (!hasRoom(wz, syf, xz)) return false;
    if (wz == kcs) return true;

    CourseInfo& c = kc[kcx[wz]];
    int zz = 1;
    int zw = xz.mxq - c.sd + 1;    // 要给后续课留出学期
    for (int j = 0; j < c.xxs; j++)
        if (kc[c.xx[j]].xq >= zz) zz = kc[c.xx[j]].xq + 1;

    long long pjf = zxf / xqs;
    bool ysg[MAX_TERM + 1] = {false};
    while (true) {
        // 均匀安排先挑没到平均学分的学期，都到了就挑学分最少的
        int t = 0;
        for (int i = zz; i <= zw; i++) {
            if (ysg[i] || c.xf > xz.zgf - xqf[i]) continue;
            if (t == 0) t = i;
            else if (dcl == 1 && xqf[t] >= pjf && xqf[i] < xqf[t]) t = i;
        }
        if (t == 0) return false;

        ysg[t] = true;
        c.xq = t;
        xqf[t] += c.xf;
        if (placeCourse(wz + 1, syf - c.xf, xz, dcl)) return true;
        xqf[t] -= c.xf;
    }
}

// 策略 1 的 mb 是离平均学分的最大偏差，策略 2 的是用几个学期
bool tryPlan(int mb, int dcl) {
    PlanLimit xz = {xqs, 0, sxf};
    if (dcl == 1) {
        long long zdf = zxf / xqs - mb;
        long long zgf = (zxf + xqs - 1) / xqs + mb;
        if (zdf > 0) xz.zdf = (int)zdf;
        if (zgf < sxf) xz.zgf = (int)zgf;
    } else {
        xz.mxq = mb;
    }

    if (kc[kcx[0]].sd > xz.mxq) return false;
    for (int i = 0; i < kcs; i++) {
        int gs = 0;
        for (int j = 0; j < kcs; j++)
            if (kc[j].xf >= kc[i].xf) gs++;
        if (gs > (long long)xz.mxq * (xz.zgf / kc[i].xf)) return false;
    }

    for (int t = 1; t <= xqs; t++) xqf[t] = 0;
    return placeCourse(0, zxf, xz, dcl);
}

bool makePlan(int dcl) {
    int zb = dcl == 1 ? 0 : 1;
    int yb = dcl == 1 ? sxf : xqs;
    if (!tryPlan(yb, dcl)) return false;
    while (zb < yb) {
        int zj = zb + (yb - zb) / 2;
        if (tryPlan(zj, dcl)) yb = zj;
        else zb = zj + 1;
    }
    return tryPlan(zb, dcl);
}

void printPlan(ofstream& sc, int dcl) {
    int zgf = *max_element(xqf + 1, xqf + xqs + 1);
    int zdf = *min_element(xqf + 1, xqf + xqs + 1);
    int yys = 0;
    for (int t = 1; t <= xqs; t++)
        if (xqf[t] > 0) yys++;

    sc << "策略 " << dcl << ": ";
    sc << (dcl == 1 ? "各学期负担均匀" : "课程尽量集中在前几个学期");
    sc << "（实际使用 " << yys << " 个学期）" << endl;
    if (dcl == 1) {
        double pjf = (double)zxf / xqs;
        sc << "每学期 " << zdf << " ~ " << zgf << " 学分，平均 " << fixed << setprecision(2)
           << pjf << "，最大偏差 " << max(zgf - pjf, pjf - zdf) << endl;
    }

    // 一个汉字占两格，"学分/上限" 正好 9 格
    string hx(68, '-');
    int kd = max(9, (int)(to_string(zgf) + "/" + to_string(sxf)).size());
    sc << hx << endl;
    sc << "学期 | 学分/上限" << string(kd - 9, ' ') << " | 开设课程" << endl;
    sc << hx << endl;
    for (int t = 1; t <= xqs; t++) {
        sc << setw(4) << t << " | ";
        sc << setw(kd) << to_string(xqf[t]) + "/" + to_string(sxf) << " |";
        int gs = 0;
        for (int i = 0; i < kcs; i++) {
            if (kc[i].xq != t) continue;
            if (gs > 0 && gs % 6 == 0) sc << endl << string(4, ' ') << " | " << string(kd, ' ') << " |";
            sc << " " << kc[i].kch << "(" << kc[i].xf << ")";
            gs++;
        }
        if (gs == 0) sc << " 无";
        sc << endl;
    }
    sc << hx << endl;
    sc << "总计: " << kcs << " 门课程，" << zxf << " 学分" << endl;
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
    string ts;
    bool zq = readData(sr, ts);
    sr.close();

    ofstream sc(scm);
    if (!sc) {
        cout << "无法写入 " << scm << endl;
        return 1;
    }
    if (!zq) {
        sc << ts << endl;
        return 0;
    }
    if (!sortCourses()) {
        sc << "无解：先修关系中有环。" << endl;
        return 0;
    }
    if (zxf > (long long)xqs * sxf) {
        sc << "无解：总学分 " << zxf << " 超过了所有学期的学分上限之和。" << endl;
        return 0;
    }

    // 策略 0 就两种各排一遍，每次 makePlan 都会重新排
    int cl1 = cl == 2 ? 2 : 1, cl2 = cl == 1 ? 1 : 2;
    for (int s = cl1; s <= cl2; s++) {
        if (!makePlan(s)) {
            sc << "无解：在给定的学期数和学分上限内排不下所有课程。" << endl;
            return 0;
        }
        if (s == cl1) {
            sc << "【教学计划编排结果】学期数: " << xqs << " | 学分上限: " << sxf;
            sc << " | 课程数: " << kcs << endl;
        }
        sc << endl;
        printPlan(sc, s);
    }
    return 0;
}

/*
输入第一行：学期数 学分上限 课程数 策略（0 两种都排，1 均匀，2 靠前，不写当 0）
后面每行一门课：课程号 学分 先修课...
*/

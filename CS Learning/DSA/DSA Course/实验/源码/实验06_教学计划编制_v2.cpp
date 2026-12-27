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
    string id;
    int credit;
    int pre[MAX_COURSE];
    int preCount;
    int deep;               // 从这门课往后最少还要几个学期
    int term;
};

struct PlanLimit {
    int lastTerm;
    int low;
    int high;
};

CourseInfo course[MAX_COURSE];
int termNum, creditLimit, courseNum;
int strategy = 0;               // 0 是两种都排，1 均匀，2 靠前
long long totalCredit = 0;

int courseOrder[MAX_COURSE];
int creditGcd[MAX_COURSE + 1];   // 第 i 门到最后一门学分的最大公约数
int termCredit[MAX_TERM + 1];

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int findCourse(const string& id) {
    for (int i = 0; i < courseNum; i++)
        if (course[i].id == id) return i;
    return -1;
}

bool validId(const string& id) {
    if (id.size() != 3) return false;
    for (int i = 0; i < 3; i++)
        if (!isalnum((unsigned char)id[i])) return false;
    return true;
}

bool readLine(ifstream& fin, string& line) {
    while (getline(fin, line))
        if (line.find_first_not_of(" \t\r") != string::npos) return true;
    return false;
}

bool readData(ifstream& fin, string& msg) {
    string line, preText[MAX_COURSE];
    msg = "输入有误：数据格式或范围不对。";

    if (!readLine(fin, line)) return false;
    istringstream head(line);
    if (!(head >> termNum >> creditLimit >> courseNum)) return false;
    if (termNum < 1 || termNum > MAX_TERM || creditLimit < 1) return false;
    if (courseNum < 1 || courseNum >= MAX_COURSE) return false;
    string kind;
    if (head >> kind) {             // 没写第 4 个数就按 0 算
        if (kind != "0" && kind != "1" && kind != "2") return false;
        strategy = kind[0] - '0';
    }

    for (int i = 0; i < courseNum; i++) {
        if (!readLine(fin, line)) return false;
        istringstream row(line);
        if (!(row >> course[i].id >> course[i].credit)) return false;
        if (!validId(course[i].id) || course[i].credit <= 0) return false;
        for (int j = 0; j < i; j++) {
            if (course[j].id == course[i].id) {
                msg = "输入有误：课程号 " + course[i].id + " 重复。";
                return false;
            }
        }
        getline(row, preText[i]);
        totalCredit += course[i].credit;
    }

    // 先修课可能写在后面，读完再转下标
    for (int i = 0; i < courseNum; i++) {
        CourseInfo& c = course[i];
        istringstream row(preText[i]);
        string name;
        c.preCount = 0;
        while (row >> name) {
            int k = findCourse(name);
            if (k == -1) {
                msg = "输入有误：" + c.id + " 的先修课 " + name + " 不在课程表中。";
                return false;
            }
            for (int j = 0; j < c.preCount; j++)
                if (c.pre[j] == k) return false;
            c.pre[c.preCount++] = k;
        }
    }
    return true;
}

// 倒着拓扑排序，先放没有后续课的，有环就返回 false
bool sortCourses() {
    int nextCount[MAX_COURSE] = {0};
    bool done[MAX_COURSE] = {false};
    for (int i = 0; i < courseNum; i++) {
        course[i].deep = 1;
        for (int j = 0; j < course[i].preCount; j++)
            nextCount[course[i].pre[j]]++;
    }

    creditGcd[courseNum] = 0;
    for (int pos = courseNum - 1; pos >= 0; pos--) {
        int k = -1;
        for (int i = 0; i < courseNum; i++) {
            if (done[i] || nextCount[i] > 0) continue;
            if (k == -1 || course[i].deep < course[k].deep ||
                (course[i].deep == course[k].deep && course[i].credit < course[k].credit))
                k = i;
        }
        if (k == -1) return false;

        done[k] = true;
        courseOrder[pos] = k;
        creditGcd[pos] = gcd(course[k].credit, creditGcd[pos + 1]);
        for (int j = 0; j < course[k].preCount; j++) {
            CourseInfo& p = course[course[k].pre[j]];
            nextCount[course[k].pre[j]]--;
            if (p.deep < course[k].deep + 1) p.deep = course[k].deep + 1;
        }
    }
    return true;
}

// 剪枝：剩下的学分都是 unit 的倍数，看各学期还能不能正好放下
bool hasRoom(int pos, long long remain, const PlanLimit& limit) {
    long long unit = pos == courseNum ? 1 : creditGcd[pos];
    long long least = 0, most = 0;
    for (int t = 1; t <= limit.lastTerm; t++) {
        long long room = (limit.high - termCredit[t]) / unit;
        long long lack = 0;
        if (termCredit[t] < limit.low)
            lack = (limit.low - termCredit[t] + unit - 1) / unit;
        if (lack > room) return false;
        least += lack * unit;
        most += room * unit;
    }
    return least <= remain && remain <= most;
}

bool placeCourse(int pos, long long remain, const PlanLimit& limit, int curStrategy) {
    if (!hasRoom(pos, remain, limit)) return false;
    if (pos == courseNum) return true;

    CourseInfo& c = course[courseOrder[pos]];
    int first = 1;
    int last = limit.lastTerm - c.deep + 1;    // 要给后续课留出学期
    for (int j = 0; j < c.preCount; j++)
        if (course[c.pre[j]].term >= first) first = course[c.pre[j]].term + 1;

    long long average = totalCredit / termNum;
    bool tried[MAX_TERM + 1] = {false};
    while (true) {
        // 均匀安排先挑没到平均学分的学期，都到了就挑学分最少的
        int t = 0;
        for (int i = first; i <= last; i++) {
            if (tried[i] || c.credit > limit.high - termCredit[i]) continue;
            if (t == 0) t = i;
            else if (curStrategy == 1 && termCredit[t] >= average && termCredit[i] < termCredit[t]) t = i;
        }
        if (t == 0) return false;

        tried[t] = true;
        c.term = t;
        termCredit[t] += c.credit;
        if (placeCourse(pos + 1, remain - c.credit, limit, curStrategy)) return true;
        termCredit[t] -= c.credit;
    }
}

// 策略 1 的 value 是离平均学分的最大偏差，策略 2 的是用几个学期
bool tryPlan(int value, int curStrategy) {
    PlanLimit limit = {termNum, 0, creditLimit};
    if (curStrategy == 1) {
        long long low = totalCredit / termNum - value;
        long long high = (totalCredit + termNum - 1) / termNum + value;
        if (low > 0) limit.low = (int)low;
        if (high < creditLimit) limit.high = (int)high;
    } else {
        limit.lastTerm = value;
    }

    if (course[courseOrder[0]].deep > limit.lastTerm) return false;
    for (int i = 0; i < courseNum; i++) {
        int count = 0;
        for (int j = 0; j < courseNum; j++)
            if (course[j].credit >= course[i].credit) count++;
        if (count > (long long)limit.lastTerm * (limit.high / course[i].credit)) return false;
    }

    for (int t = 1; t <= termNum; t++) termCredit[t] = 0;
    return placeCourse(0, totalCredit, limit, curStrategy);
}

bool makePlan(int curStrategy) {
    int left = curStrategy == 1 ? 0 : 1;
    int right = curStrategy == 1 ? creditLimit : termNum;
    if (!tryPlan(right, curStrategy)) return false;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (tryPlan(mid, curStrategy)) right = mid;
        else left = mid + 1;
    }
    return tryPlan(left, curStrategy);
}

void printPlan(ofstream& fout, int curStrategy) {
    int most = *max_element(termCredit + 1, termCredit + termNum + 1);
    int least = *min_element(termCredit + 1, termCredit + termNum + 1);
    int used = 0;
    for (int t = 1; t <= termNum; t++)
        if (termCredit[t] > 0) used++;

    fout << "策略 " << curStrategy << ": ";
    fout << (curStrategy == 1 ? "各学期负担均匀" : "课程尽量集中在前几个学期");
    fout << "（实际使用 " << used << " 个学期）" << endl;
    if (curStrategy == 1) {
        double average = (double)totalCredit / termNum;
        fout << "每学期 " << least << " ~ " << most << " 学分，平均 " << fixed << setprecision(2)
             << average << "，最大偏差 " << max(most - average, average - least) << endl;
    }

    // 一个汉字占两格，"学分/上限" 正好 9 格
    string line(68, '-');
    int width = max(9, (int)(to_string(most) + "/" + to_string(creditLimit)).size());
    fout << line << endl;
    fout << "学期 | 学分/上限" << string(width - 9, ' ') << " | 开设课程" << endl;
    fout << line << endl;
    for (int t = 1; t <= termNum; t++) {
        fout << setw(4) << t << " | ";
        fout << setw(width) << to_string(termCredit[t]) + "/" + to_string(creditLimit) << " |";
        int cnt = 0;
        for (int i = 0; i < courseNum; i++) {
            if (course[i].term != t) continue;
            if (cnt > 0 && cnt % 6 == 0) fout << endl << string(4, ' ') << " | " << string(width, ' ') << " |";
            fout << " " << course[i].id << "(" << course[i].credit << ")";
            cnt++;
        }
        if (cnt == 0) fout << " 无";
        fout << endl;
    }
    fout << line << endl;
    fout << "总计: " << courseNum << " 门课程，" << totalCredit << " 学分" << endl;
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
    string msg;
    bool ok = readData(fin, msg);
    fin.close();

    ofstream fout(outName);
    if (!fout) {
        cout << "无法写入 " << outName << endl;
        return 1;
    }
    if (!ok) {
        fout << msg << endl;
        return 0;
    }
    if (!sortCourses()) {
        fout << "无解：先修关系中有环。" << endl;
        return 0;
    }
    if (totalCredit > (long long)termNum * creditLimit) {
        fout << "无解：总学分 " << totalCredit << " 超过了所有学期的学分上限之和。" << endl;
        return 0;
    }

    // 策略 0 就两种各排一遍，每次 makePlan 都会重新排
    int from = strategy == 2 ? 2 : 1, to = strategy == 1 ? 1 : 2;
    for (int s = from; s <= to; s++) {
        if (!makePlan(s)) {
            fout << "无解：在给定的学期数和学分上限内排不下所有课程。" << endl;
            return 0;
        }
        if (s == from) {
            fout << "【教学计划编排结果】学期数: " << termNum << " | 学分上限: " << creditLimit;
            fout << " | 课程数: " << courseNum << endl;
        }
        fout << endl;
        printPlan(fout, s);
    }
    return 0;
}

/*
输入第一行：学期数 学分上限 课程数 策略（0 两种都排，1 均匀，2 靠前，不写当 0）
后面每行一门课：课程号 学分 先修课...
*/

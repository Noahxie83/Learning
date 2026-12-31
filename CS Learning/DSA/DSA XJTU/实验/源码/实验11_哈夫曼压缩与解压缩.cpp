#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

struct HTNode {
	uint64_t weight;
	int parent, left, right;
	int ch;		// 叶子存字节值，内部结点为 -1
};

HTNode tree[512];	// 256 个叶子最多 511 个结点

void writeNum(ostream &out, uint64_t x, int bytes) {
	for (int i = 0; i < bytes; i++) {
		out.put((char)(x & 0xFF));
		x >>= 8;
	}
}

bool readNum(istream &in, uint64_t &x, int bytes) {
	x = 0;
	for (int i = 0; i < bytes; i++) {
		int b = in.get();
		if (b == EOF) return false;
		x |= (uint64_t)b << (8 * i);
	}
	return true;
}

// 权值相同取下标小的，这样压缩和解压建的树才一样
void selectTwoMin(int n, int &s1, int &s2) {
	s1 = s2 = -1;
	for (int i = 0; i < n; i++) {
		if (tree[i].parent != -1) continue;
		if (s1 == -1 || tree[i].weight < tree[s1].weight) {
			s2 = s1;
			s1 = i;
		} else if (s2 == -1 || tree[i].weight < tree[s2].weight) {
			s2 = i;
		}
	}
}

int buildTree(const uint64_t freq[]) {
	int n = 0;
	for (int i = 0; i < 256; i++) {
		if (freq[i] == 0) continue;
		tree[n] = {freq[i], -1, -1, -1, i};
		n++;
	}
	int leaf = n;
	for (int k = 1; k < leaf; k++) {
		int a, b;
		selectTwoMin(n, a, b);
		tree[n] = {tree[a].weight + tree[b].weight, -1, a, b, -1};
		tree[a].parent = tree[b].parent = n;
		n++;
	}
	return n - 1;
}

void makeCode(int root, string code[]) {
	for (int i = 0; i <= root; i++) {
		if (tree[i].ch == -1) break;
		string s;
		int cur = i;
		while (tree[cur].parent != -1) {
			int p = tree[cur].parent;
			s = (tree[p].left == cur ? "0" : "1") + s;
			cur = p;
		}
		if (s.empty()) s = "0";		// 只有一种字节时编码定为0
		code[tree[i].ch] = s;
	}
}

bool compress(const string &src, const string &dst, uint64_t freq[], string code[]) {
	ifstream in(src, ios::binary);
	if (!in) {
		cout << "打不开文件 " << src << "\n";
		return false;
	}

	char c;
	uint64_t total = 0;
	int kinds = 0;
	while (in.get(c)) {
		int b = (unsigned char)c;
		if (freq[b] == 0) kinds++;
		freq[b]++;
		total++;
	}
	if (in.bad()) {
		cout << "读取 " << src << " 出错\n";
		return false;
	}
	makeCode(buildTree(freq), code);

	ofstream out(dst, ios::binary);
	if (!out) {
		cout << "无法写入 " << dst << "\n";
		return false;
	}
	out.write("HUF1", 4);
	writeNum(out, total, 8);
	writeNum(out, kinds, 2);
	for (int i = 0; i < 256; i++) {
		if (freq[i] == 0) continue;
		writeNum(out, i, 1);
		writeNum(out, freq[i], 8);
	}

	// 先来的位放高位，满 8 位写一个字节
	in.clear();
	in.seekg(0);
	int buf = 0, len = 0;
	uint64_t done = 0;
	while (in.get(c)) {
		const string &s = code[(unsigned char)c];
		for (size_t i = 0; i < s.size(); i++) {
			buf = buf * 2 + (s[i] - '0');
			len++;
			if (len == 8) {
				out.put((char)buf);
				buf = 0;
				len = 0;
			}
		}
		done++;
	}
	if (len > 0) out.put((char)(buf << (8 - len)));
	out.close();
	if (!out || done != total) {
		cout << "写入 " << dst << " 出错\n";
		return false;
	}
	return true;
}

bool readHead(istream &in, uint64_t &total, uint64_t freq[]) {
	char magic[4];
	uint64_t kinds, sum = 0;
	if (!in.read(magic, 4) || memcmp(magic, "HUF1", 4) != 0) return false;
	if (!readNum(in, total, 8) || !readNum(in, kinds, 2) || kinds > 256) return false;
	for (uint64_t i = 0; i < kinds; i++) {
		uint64_t b, f;
		if (!readNum(in, b, 1) || !readNum(in, f, 8)) return false;
		if (f == 0 || freq[b] != 0 || f > total - sum) return false;
		freq[b] = f;
		sum += f;
	}
	return sum == total;
}

bool decompress(const string &src, const string &dst) {
	ifstream in(src, ios::binary);
	if (!in) {
		cout << "打不开文件 " << src << "\n";
		return false;
	}
	uint64_t total, freq[256] = {0};
	if (!readHead(in, total, freq)) {
		cout << src << " 不是合法的 HUF1 文件，或者文件头已损坏\n";
		return false;
	}
	int root = buildTree(freq);

	ofstream out(dst, ios::binary);
	if (!out) {
		cout << "无法写入 " << dst << "\n";
		return false;
	}
	int buf = 0, len = 0, p = root;
	uint64_t done = 0;
	while (done < total) {
		if (len == 0) {
			buf = in.get();
			if (buf == EOF) break;
			len = 8;
		}
		len--;
		// 只有一种字节时根就是叶子，不用往下走
		if (tree[p].ch == -1) {
			if ((buf >> len) & 1) p = tree[p].right;
			else p = tree[p].left;
		}
		if (tree[p].ch != -1) {
			out.put((char)tree[p].ch);
			done++;
			p = root;
		}
	}
	out.close();
	if (done < total) {
		cout << src << " 数据不完整，只还原出 " << done << " / " << total << " 字节\n";
		remove(dst.c_str());
		return false;
	}
	if (!out) {
		cout << "写入 " << dst << " 出错\n";
		return false;
	}
	return true;
}

bool sameContent(const string &a, const string &b) {
	ifstream fa(a, ios::binary), fb(b, ios::binary);
	if (!fa || !fb) return false;
	int x, y;
	do {
		x = fa.get();
		y = fb.get();
		if (x != y) return false;
	} while (x != EOF);
	return true;
}

uint64_t fileSize(const string &name) {
	ifstream in(name, ios::binary);
	in.seekg(0, ios::end);
	return in.tellg();
}

string showChar(int b) {
	if (b == ' ') return "空格  ";	// 汉字占 3 字节，setw 对不齐，手动补两格
	if (b == '\n') return "\\n";
	if (b == '\r') return "\\r";
	if (b == '\t') return "\\t";
	if (b > 32 && b < 127) return string(1, (char)b);
	return "-";
}

bool writeReport(const string &name, const string &src, const string &huf,
				 const uint64_t freq[], const string code[], const string &check) {
	ofstream out(name);
	if (!out) {
		cout << "无法写入 " << name << "\n";
		return false;
	}
	int kinds = 0;
	uint64_t total = 0;
	double bits = 0;
	for (int i = 0; i < 256; i++) {
		if (freq[i] == 0) continue;
		kinds++;
		total += freq[i];
		bits += (double)freq[i] * code[i].size();
	}
	uint64_t size = fileSize(huf);
	int head = 14 + 9 * kinds;

	out << fixed << setprecision(2);
	out << "[哈夫曼编译码报告]\n";
	out << "  原始文件: " << src << "\n";
	out << "  压缩文件: " << huf << "\n";
	out << "  解压校验: " << check << "\n\n";

	out << "[文件与压缩统计]\n";
	out << "  原始大小: " << total << " 字节\n";
	out << "  压缩大小: " << size << " 字节（文件头 " << head << " + 数据 " << size - head << "）\n";
	out << "  字节种类: " << kinds << " 种\n";
	if (total == 0) {
		out << "  压缩率:   空文件，不计算\n";
	} else {
		out << "  压缩率:   " << 100.0 * size / total << "%（压缩后 / 原文件）\n";
		out << "  平均码长: " << bits / total << " 位\n";
	}

	out << "\n[字节频率与编码表]\n";
	if (total == 0) out << "  （无）\n";
	else out << "  字节  字符        次数      频率  编码\n";
	for (int i = 0; i < 256; i++) {
		if (freq[i] == 0) continue;
		out << "  0x" << hex << uppercase << setfill('0') << setw(2) << i << dec << setfill(' ');
		out << "  " << left << setw(6) << showChar(i) << right << setw(10) << freq[i];
		out << setw(9) << 100.0 * freq[i] / total << "%  " << code[i] << "\n";
	}
	out.close();
	if (!out) {
		cout << "写入 " << name << " 出错\n";
		return false;
	}
	return true;
}

// 去掉开头的 ./ 再比，免得输出把输入冲掉
bool sameName(string a, string b) {
	while (a.substr(0, 2) == "./" || a.substr(0, 2) == ".\\") a = a.substr(2);
	while (b.substr(0, 2) == "./" || b.substr(0, 2) == ".\\") b = b.substr(2);
	return a == b;
}

int main(int argc, char *argv[]) {
	string mode = argc > 1 ? argv[1] : "";
	uint64_t freq[256] = {0};
	string code[256];

	if (mode == "-d") {
		if (argc != 4) {
			cout << "用法: huffman -d <压缩文件> <还原文件>\n";
			return 1;
		}
		if (sameName(argv[2], argv[3])) {
			cout << "输入和输出不能是同一个文件\n";
			return 1;
		}
		return decompress(argv[2], argv[3]) ? 0 : 1;
	}

	if (mode == "-c") {
		if (argc != 4 && argc != 5) {
			cout << "用法: huffman -c <原文件> <压缩文件> [报告文件]\n";
			return 1;
		}
		string src = argv[2], huf = argv[3];
		string report = argc == 5 ? argv[4] : "output.txt";
		if (sameName(src, huf) || sameName(src, report) || sameName(huf, report)) {
			cout << "原文件、压缩文件、报告文件不能同名\n";
			return 1;
		}
		if (!compress(src, huf, freq, code)) return 1;
		return writeReport(report, src, huf, freq, code, "只压缩，未校验") ? 0 : 1;
	}

	if (argc > 2) {
		cout << "用法: huffman [文件]\n";
		cout << "      huffman -c <原文件> <压缩文件> [报告文件]\n";
		cout << "      huffman -d <压缩文件> <还原文件>\n";
		return 1;
	}

	string src = argc == 2 ? argv[1] : "input.txt";
	string huf = "compressed.huf";
	string back = argc == 2 ? "decoded.out" : "decoded.txt";
	string report = "output.txt";
	if (sameName(src, huf) || sameName(src, back) || sameName(src, report)) {
		cout << src << " 会被输出文件覆盖，请换个文件名\n";
		return 1;
	}
	if (!compress(src, huf, freq, code)) return 1;
	bool ok = decompress(huf, back) && sameContent(src, back);
	if (!writeReport(report, src, huf, freq, code, ok ? "一致，还原文件是 " + back : "不一致")) return 1;
	return ok ? 0 : 1;
}

/*
压缩文件格式（整数都是低位字节在前）：
  4 字节 "HUF1" | 8 字节 原文件字节数 | 2 字节 字节种数
  每种字节占 9 字节：1 字节 字节值 + 8 字节 出现次数
  后面全是编码，每个字节先放高位，最后不够 8 位的补 0
*/

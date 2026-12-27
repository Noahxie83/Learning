#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

struct HTNode {
	uint64_t qz;
	int fq, zz, yz;
	int zj;		// 叶子存字节值，内部结点为 -1
};

HTNode hfs[512];	// 256 个叶子最多 511 个结点

void writeNum(ostream &sc, uint64_t x, int zjs) {
	for (int i = 0; i < zjs; i++) {
		sc.put((char)(x & 0xFF));
		x >>= 8;
	}
}

bool readNum(istream &sr, uint64_t &x, int zjs) {
	x = 0;
	for (int i = 0; i < zjs; i++) {
		int b = sr.get();
		if (b == EOF) return false;
		x |= (uint64_t)b << (8 * i);
	}
	return true;
}

// 权值相同取下标小的，这样压缩和解压建的树才一样
void selectTwoMin(int n, int &zx1, int &zx2) {
	zx1 = zx2 = -1;
	for (int i = 0; i < n; i++) {
		if (hfs[i].fq != -1) continue;
		if (zx1 == -1 || hfs[i].qz < hfs[zx1].qz) {
			zx2 = zx1;
			zx1 = i;
		} else if (zx2 == -1 || hfs[i].qz < hfs[zx2].qz) {
			zx2 = i;
		}
	}
}

int buildTree(const uint64_t pl[]) {
	int n = 0;
	for (int i = 0; i < 256; i++) {
		if (pl[i] == 0) continue;
		hfs[n] = {pl[i], -1, -1, -1, i};
		n++;
	}
	int yzs = n;
	for (int k = 1; k < yzs; k++) {
		int a, b;
		selectTwoMin(n, a, b);
		hfs[n] = {hfs[a].qz + hfs[b].qz, -1, a, b, -1};
		hfs[a].fq = hfs[b].fq = n;
		n++;
	}
	return n - 1;
}

void makeCode(int gen, string bm[]) {
	for (int i = 0; i <= gen; i++) {
		if (hfs[i].zj == -1) break;
		string s;
		int dq = i;
		while (hfs[dq].fq != -1) {
			int p = hfs[dq].fq;
			s = (hfs[p].zz == dq ? "0" : "1") + s;
			dq = p;
		}
		if (s.empty()) s = "0";		// 只有一种字节时编码定为0
		bm[hfs[i].zj] = s;
	}
}

bool compress(const string &ywm, const string &ysm, uint64_t pl[], string bm[]) {
	ifstream sr(ywm, ios::binary);
	if (!sr) {
		cout << "打不开文件 " << ywm << "\n";
		return false;
	}

	char c;
	uint64_t zcd = 0;
	int zls = 0;
	while (sr.get(c)) {
		int b = (unsigned char)c;
		if (pl[b] == 0) zls++;
		pl[b]++;
		zcd++;
	}
	if (sr.bad()) {
		cout << "读取 " << ywm << " 出错\n";
		return false;
	}
	makeCode(buildTree(pl), bm);

	ofstream sc(ysm, ios::binary);
	if (!sc) {
		cout << "无法写入 " << ysm << "\n";
		return false;
	}
	sc.write("HUF1", 4);
	writeNum(sc, zcd, 8);
	writeNum(sc, zls, 2);
	for (int i = 0; i < 256; i++) {
		if (pl[i] == 0) continue;
		writeNum(sc, i, 1);
		writeNum(sc, pl[i], 8);
	}

	// 先来的位放高位，满 8 位写一个字节
	sr.clear();
	sr.seekg(0);
	int hc = 0, wgs = 0;
	uint64_t ywc = 0;
	while (sr.get(c)) {
		const string &s = bm[(unsigned char)c];
		for (size_t i = 0; i < s.size(); i++) {
			hc = hc * 2 + (s[i] - '0');
			wgs++;
			if (wgs == 8) {
				sc.put((char)hc);
				hc = 0;
				wgs = 0;
			}
		}
		ywc++;
	}
	if (wgs > 0) sc.put((char)(hc << (8 - wgs)));
	sc.close();
	if (!sc || ywc != zcd) {
		cout << "写入 " << ysm << " 出错\n";
		return false;
	}
	return true;
}

bool readHead(istream &sr, uint64_t &zcd, uint64_t pl[]) {
	char bz[4];
	uint64_t zls, lj = 0;
	if (!sr.read(bz, 4) || memcmp(bz, "HUF1", 4) != 0) return false;
	if (!readNum(sr, zcd, 8) || !readNum(sr, zls, 2) || zls > 256) return false;
	for (uint64_t i = 0; i < zls; i++) {
		uint64_t b, f;
		if (!readNum(sr, b, 1) || !readNum(sr, f, 8)) return false;
		if (f == 0 || pl[b] != 0 || f > zcd - lj) return false;
		pl[b] = f;
		lj += f;
	}
	return lj == zcd;
}

bool decompress(const string &ysm, const string &jym) {
	ifstream sr(ysm, ios::binary);
	if (!sr) {
		cout << "打不开文件 " << ysm << "\n";
		return false;
	}
	uint64_t zcd, pl[256] = {0};
	if (!readHead(sr, zcd, pl)) {
		cout << ysm << " 不是合法的 HUF1 文件，或者文件头已损坏\n";
		return false;
	}
	int gen = buildTree(pl);

	ofstream sc(jym, ios::binary);
	if (!sc) {
		cout << "无法写入 " << jym << "\n";
		return false;
	}
	int hc = 0, wgs = 0, p = gen;
	uint64_t ywc = 0;
	while (ywc < zcd) {
		if (wgs == 0) {
			hc = sr.get();
			if (hc == EOF) break;
			wgs = 8;
		}
		wgs--;
		// 只有一种字节时根就是叶子，不用往下走
		if (hfs[p].zj == -1) {
			if ((hc >> wgs) & 1) p = hfs[p].yz;
			else p = hfs[p].zz;
		}
		if (hfs[p].zj != -1) {
			sc.put((char)hfs[p].zj);
			ywc++;
			p = gen;
		}
	}
	sc.close();
	if (ywc < zcd) {
		cout << ysm << " 数据不完整，只还原出 " << ywc << " / " << zcd << " 字节\n";
		remove(jym.c_str());
		return false;
	}
	if (!sc) {
		cout << "写入 " << jym << " 出错\n";
		return false;
	}
	return true;
}

bool sameContent(const string &a, const string &b) {
	ifstream wj1(a, ios::binary), wj2(b, ios::binary);
	if (!wj1 || !wj2) return false;
	int x, y;
	do {
		x = wj1.get();
		y = wj2.get();
		if (x != y) return false;
	} while (x != EOF);
	return true;
}

uint64_t fileSize(const string &wjm) {
	ifstream sr(wjm, ios::binary);
	sr.seekg(0, ios::end);
	return sr.tellg();
}

string showChar(int b) {
	if (b == ' ') return "空格  ";	// 汉字占 3 字节，setw 对不齐，手动补两格
	if (b == '\n') return "\\n";
	if (b == '\r') return "\\r";
	if (b == '\t') return "\\t";
	if (b > 32 && b < 127) return string(1, (char)b);
	return "-";
}

bool writeReport(const string &bgm, const string &ywm, const string &ysm,
				 const uint64_t pl[], const string bm[], const string &jy) {
	ofstream sc(bgm);
	if (!sc) {
		cout << "无法写入 " << bgm << "\n";
		return false;
	}
	int zls = 0;
	uint64_t zcd = 0;
	double zws = 0;
	for (int i = 0; i < 256; i++) {
		if (pl[i] == 0) continue;
		zls++;
		zcd += pl[i];
		zws += (double)pl[i] * bm[i].size();
	}
	uint64_t dx = fileSize(ysm);
	int tcd = 14 + 9 * zls;

	sc << fixed << setprecision(2);
	sc << "[哈夫曼编译码报告]\n";
	sc << "  原始文件: " << ywm << "\n";
	sc << "  压缩文件: " << ysm << "\n";
	sc << "  解压校验: " << jy << "\n\n";

	sc << "[文件与压缩统计]\n";
	sc << "  原始大小: " << zcd << " 字节\n";
	sc << "  压缩大小: " << dx << " 字节（文件头 " << tcd << " + 数据 " << dx - tcd << "）\n";
	sc << "  字节种类: " << zls << " 种\n";
	if (zcd == 0) {
		sc << "  压缩率:   空文件，不计算\n";
	} else {
		sc << "  压缩率:   " << 100.0 * dx / zcd << "%（压缩后 / 原文件）\n";
		sc << "  平均码长: " << zws / zcd << " 位\n";
	}

	sc << "\n[字节频率与编码表]\n";
	if (zcd == 0) sc << "  （无）\n";
	else sc << "  字节  字符        次数      频率  编码\n";
	for (int i = 0; i < 256; i++) {
		if (pl[i] == 0) continue;
		sc << "  0x" << hex << uppercase << setfill('0') << setw(2) << i << dec << setfill(' ');
		sc << "  " << left << setw(6) << showChar(i) << right << setw(10) << pl[i];
		sc << setw(9) << 100.0 * pl[i] / zcd << "%  " << bm[i] << "\n";
	}
	sc.close();
	if (!sc) {
		cout << "写入 " << bgm << " 出错\n";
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
	string ms = argc > 1 ? argv[1] : "";
	uint64_t pl[256] = {0};
	string bm[256];

	if (ms == "-d") {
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

	if (ms == "-c") {
		if (argc != 4 && argc != 5) {
			cout << "用法: huffman -c <原文件> <压缩文件> [报告文件]\n";
			return 1;
		}
		string ywm = argv[2], ysm = argv[3];
		string bgm = argc == 5 ? argv[4] : "output.txt";
		if (sameName(ywm, ysm) || sameName(ywm, bgm) || sameName(ysm, bgm)) {
			cout << "原文件、压缩文件、报告文件不能同名\n";
			return 1;
		}
		if (!compress(ywm, ysm, pl, bm)) return 1;
		return writeReport(bgm, ywm, ysm, pl, bm, "只压缩，未校验") ? 0 : 1;
	}

	if (argc > 2) {
		cout << "用法: huffman [文件]\n";
		cout << "      huffman -c <原文件> <压缩文件> [报告文件]\n";
		cout << "      huffman -d <压缩文件> <还原文件>\n";
		return 1;
	}

	string ywm = argc == 2 ? argv[1] : "input.txt";
	string ysm = "compressed.huf";
	string jym = argc == 2 ? "decoded.out" : "decoded.txt";
	string bgm = "output.txt";
	if (sameName(ywm, ysm) || sameName(ywm, jym) || sameName(ywm, bgm)) {
		cout << ywm << " 会被输出文件覆盖，请换个文件名\n";
		return 1;
	}
	if (!compress(ywm, ysm, pl, bm)) return 1;
	bool zq = decompress(ysm, jym) && sameContent(ywm, jym);
	if (!writeReport(bgm, ywm, ysm, pl, bm, zq ? "一致，还原文件是 " + jym : "不一致")) return 1;
	return zq ? 0 : 1;
}

/*
压缩文件格式（整数都是低位字节在前）：
  4 字节 "HUF1" | 8 字节 原文件字节数 | 2 字节 字节种数
  每种字节占 9 字节：1 字节 字节值 + 8 字节 出现次数
  后面全是编码，每个字节先放高位，最后不够 8 位的补 0
*/

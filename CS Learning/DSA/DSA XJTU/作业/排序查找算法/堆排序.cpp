#include <iostream>
#include <utility>
#include <vector>

using namespace std;

void SD(vector<int>& a,int r,int hs) {
	while (r<hs/2) {
		int lc = 2*r+1;
		const int rc = lc+1;
		if (rc<hs && a[rc] > a[lc]) lc = rc;
		if (a[r] >= a[lc]) break;
		swap(a[r],a[lc]);
		r = lc;
	}
}

int main() {
	int n;
	if (!(cin >> n) || n<0) return 0;

	vector<int> a(n);
	for (int& value : a) cin >> value;

	for (int pt = n/2;pt > 0;pt--) SD(a,pt-1,n);

	for (int hs=n;hs > 1;hs--) {
		swap(a[0],a[hs-1]);
		SD(a,0,hs-1);
	}

	for (int i=0;i<n;i++) {
		if (i > 0) cout << ' ';
		cout << a[i];
	}
	cout << '\n';
	return 0;
}

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Term {
	double coefficient;
	int exponent;
	Term* next;

	Term(double c, int e) : coefficient(c), exponent(e), next(nullptr) {}
};

void appendTerm(Term*& head, Term*& tail, double coefficient, int exponent) {
	Term* term = new Term(coefficient, exponent);
	if (head == nullptr) {
		head = tail = term;
	} else {
		tail->next = term;
		tail = term;
	}
}

void insertAndCombine(Term*& head, double coefficient, int exponent) {
	if (fabs(coefficient) < 1e-9) return;

	Term* previous = nullptr;
	Term* current = head;
	while (current != nullptr && current->exponent > exponent) {
		previous = current;
		current = current->next;
	}

	if (current != nullptr && current->exponent == exponent) {
		current->coefficient += coefficient;
		if (fabs(current->coefficient) < 1e-9) {
			if (previous == nullptr) head = current->next;
			else previous->next = current->next;
			delete current;
		}
		return;
	}

	Term* term = new Term(coefficient, exponent);
	term->next = current;
	if (previous == nullptr) head = term;
	else previous->next = term;
}

Term* readPolynomial(const string& line) {
	istringstream input(line);
	Term* head = nullptr;
	Term* tail = nullptr;
	double coefficient;
	int exponent;
	while (input >> coefficient >> exponent) {
		appendTerm(head, tail, coefficient, exponent);
	}
	return head;
}

Term* addPolynomials(const Term* a, const Term* b) {
	Term* sum = nullptr;
	for (const Term* term = a; term != nullptr; term = term->next) {
		insertAndCombine(sum, term->coefficient, term->exponent);
	}
	for (const Term* term = b; term != nullptr; term = term->next) {
		insertAndCombine(sum, term->coefficient, term->exponent);
	}
	return sum;
}

void destroyPolynomial(Term* head) {
	while (head != nullptr) {
		Term* next = head->next;
		delete head;
		head = next;
	}
}

int main() {
	string lineA, lineB, lineK;
	if (!getline(cin, lineA) || !getline(cin, lineB) || !getline(cin, lineK)) {
		return 0;
	}

	Term* polynomialA = readPolynomial(lineA);
	Term* polynomialB = readPolynomial(lineB);
	Term* sum = addPolynomials(polynomialA, polynomialB);

	istringstream kInput(lineK);
	int k;
	if (kInput >> k && k > 0) {
		Term* term = sum;
		for (int position = 1; term != nullptr && position < k; ++position) {
			term = term->next;
		}
		if (term != nullptr) {
			cout << fixed << setprecision(1) << term->coefficient << ' '
				 << term->exponent << '\n';
		}
	}

	destroyPolynomial(polynomialA);
	destroyPolynomial(polynomialB);
	destroyPolynomial(sum);
	return 0;
}

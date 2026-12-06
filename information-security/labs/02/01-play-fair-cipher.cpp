#include <cctype>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using std::cin;
using std::cout;
using std::endl;
using std::getline;
using std::pair;
using std::string;
using std::vector;

string cleanKey(const string&);
string cleanText(const string&);
vector<pair<char, char>> makePairs(const string&);
void createMatrix(const string&, char[5][5]);
void findPosition(char[5][5], char, int&, int&);
string transformPair(pair<char, char>, char[5][5], int);
string playFairEncrypt(const string&, const string&);
string playFairDecrypt(const string&, const string&);

int main() {
	string text;
	string key;
	char mode;

	cout << "\n--- Playfair Cipher ---" << endl;

	cout << "Encrypt or decrypt? (e/d): ";
	cin >> mode;
	cin.ignore();

	cout << "Enter text: ";
	getline(cin, text);

	cout << "Enter key: ";
	getline(cin, key);

	if (tolower(static_cast<unsigned char>(mode)) == 'd') {
		cout << "Decrypted: " << playFairDecrypt(text, key) << endl;
	} else {
		cout << "Encrypted: " << playFairEncrypt(text, key) << endl;
	}
	return 0;
}

// Clean key: keep letters only, J becomes I, remove duplicate letters
string cleanKey(const string& text) {
	string cleaned = "";
	for (char c : text) {
		if (isalpha(static_cast<unsigned char>(c))) {
			c = toupper(static_cast<unsigned char>(c));
			if (c == 'J') {
				c = 'I';
			}
			if (cleaned.find(c) == string::npos) {
				cleaned += c;
			}
		}
	}
	return cleaned;
}

// Clean plaintext: keep letters only, J becomes I, keep duplicates
string cleanText(const string& text) {
	string cleaned = "";
	for (char c : text) {
		if (isalpha(static_cast<unsigned char>(c))) {
			c = toupper(static_cast<unsigned char>(c));
			if (c == 'J') {
				c = 'I';
			}
			cleaned += c;
		}
	}
	return cleaned;
}

// Split text into pairs, inserting filler between repeats and at the end
vector<pair<char, char>> makePairs(const string& text) {
	vector<pair<char, char>> pairs;

	for (size_t i = 0; i < text.length();) {
		char first = text[i];
		char second;

		if (i + 1 >= text.length() || text[i] == text[i + 1]) {
			second = (first == 'X') ? 'Q' : 'X';
			i++;
		} else {
			second = text[i + 1];
			i += 2;
		}
		pairs.push_back({first, second});
	}
	return pairs;
}

// Build the 5x5 matrix: key letters first, then the rest of the alphabet without J
void createMatrix(const string& key, char matrix[5][5]) {
	bool used[26] = {false};
	int count = 0;

	for (char c : key) {
		if (!used[c - 'A']) {
			used[c - 'A'] = true;
			matrix[count / 5][count % 5] = c;
			count++;
		}
	}

	for (char c = 'A'; c <= 'Z'; c++) {
		if (c != 'J' && !used[c - 'A']) {
			used[c - 'A'] = true;
			matrix[count / 5][count % 5] = c;
			count++;
		}
	}
}

// Find the position of a character in the matrix
void findPosition(char matrix[5][5], char c, int& row, int& col) {
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			if (matrix[i][j] == c) {
				row = i;
				col = j;
				return;
			}
		}
	}
}

// Transform a pair. step = 1 encrypts (shift right/down), step = 4 decrypts (shift left/up)
string transformPair(pair<char, char> p, char matrix[5][5], int step) {
	int r1, c1, r2, c2;

	findPosition(matrix, p.first, r1, c1);
	findPosition(matrix, p.second, r2, c2);

	// Same row
	if (r1 == r2) {
		return string(1, matrix[r1][(c1 + step) % 5]) + matrix[r2][(c2 + step) % 5];
	}

	// Same column
	if (c1 == c2) {
		return string(1, matrix[(r1 + step) % 5][c1]) + matrix[(r2 + step) % 5][c2];
	}

	// Rectangle: swap columns
	return string(1, matrix[r1][c2]) + matrix[r2][c1];
}

// Encrypt the plaintext using the Playfair cipher
string playFairEncrypt(const string& text, const string& key) {
	char matrix[5][5];
	createMatrix(cleanKey(key), matrix);

	string ciphertext = "";
	for (pair<char, char> p : makePairs(cleanText(text))) {
		ciphertext += transformPair(p, matrix, 1);
	}
	return ciphertext;
}

// Decrypt the ciphertext. Filler letters (X/Q) from encryption remain in the output
string playFairDecrypt(const string& text, const string& key) {
	char matrix[5][5];
	createMatrix(cleanKey(key), matrix);

	string plaintext = "";
	for (pair<char, char> p : makePairs(cleanText(text))) {
		plaintext += transformPair(p, matrix, 4);
	}
	return plaintext;
}

// ====================================================================

#include <cctype>
#include <string>
#include <vector>

using namespace std;

// Generate 25-char key matrix (combining I and J)
string prepareKey(string key) {
	string cleaned = "";
	for (char c : key) {
		if (isalpha(c)) {
			c = toupper(c);
			if (c == 'J') {
				c = 'I';
			}
			if (cleaned.find(c) == string::npos) {
				cleaned += c;
			}
		}
	}

	for (char i = 'A'; i <= 'Z'; i++) {
		if (i == 'J') continue;
		if (cleaned.find(i) == string::npos) {
			cleaned += i;
		}
	}
	return cleaned;
}

// Prepare plaintext (handle double letters & odd lengths)
string prepareText(string text) {
	string clean = "";
	for (char c : text) {
		if (isalpha(c)) {
			char u = toupper(c);
			if (u == 'J') u = 'I';
			clean += u;
		}
	}
	string prepared = "";
	for (size_t i = 0; i < clean.length(); i++) {
		prepared += clean[i];
		if (i + 1 < clean.length()) {
			if (clean[i] == clean[i + 1]) {
				prepared += 'X';
			} else {
				prepared += clean[i + 1];
				i++;
			}
		}
	}
	if (prepared.length() % 2 != 0) prepared += 'X';
	return prepared;
}
vector<pair<char, char>> prepareText(const string& text, bool encrypt) {
	string clean = "";
	for (char c : text) {
		if (isalpha(c)) {
			char u = toupper(c);
			clean += (u == 'J') ? 'I' : u;
		}
	}

	vector<pair<char, char>> pairs;
	size_t i = 0;
	while (i < clean.size()) {
		char a = clean[i];

		if (!encrypt) {
			if (clean.size() % 2 != 0) {
				clean += 'X';
			}

			if (i + 1 < clean.size()) {
				pairs.push_back({a, clean[i + 1]});
			}
			i += 2;
		} else if (i + 1 >= clean.size() || clean[i] == clean[i + 1]) {
			pairs.push_back({a, a == 'X' ? 'Q' : 'X'});
			i++;
		} else {
			pairs.push_back({a, clean[i + 1]});
			i += 2;
		}
	}
	return pairs;
}

// Find row and column of a character in the matrix
pair<int, int> findPos(const string& matrix, char c) {
	int idx = matrix.find(c);
	return {idx / 5, idx % 5};
}

// Playfair Encryption & Decryption
string playFair(const string& text, const string& key, bool encrypt) {
	string matrix = prepareKey(key);
	int shift = encrypt ? 1 : 4;
	string result = "";

	vector<pair<char, char>> pairs = prepareText(text, encrypt);

	for (auto [a, b] : pairs) {
		auto [r1, c1] = findPos(matrix, a);
		auto [r2, c2] = findPos(matrix, b);

		if (r1 == r2) {
			result += matrix[r1 * 5 + (c1 + shift) % 5];
			result += matrix[r2 * 5 + (c2 + shift) % 5];
		} else if (c1 == c2) {
			result += matrix[((r1 + shift) % 5) * 5 + c1];
			result += matrix[((r2 + shift) % 5) * 5 + c2];
		} else {
			result += matrix[r1 * 5 + c2];
			result += matrix[r2 * 5 + c1];
		}
	}
	return result;
}

// int main() {
// 	string text = "MONARCHY";
// 	string key = "KEYWORD";
//
// 	string encrypted = playFair(text, key, true);
// 	string decrypted = playFair(encrypted, key, false);
//
// 	cout << "Plaintext:  " << text << "\n";
// 	cout << "Encrypted:  " << encrypted << "\n";
// 	cout << "Decrypted:  " << decrypted << "\n";
//
// 	return 0;
// }
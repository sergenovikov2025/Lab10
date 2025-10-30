// Serge Novikov 10/27/2025 Lab 10

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <set>
#include <cctype>
using namespace std;

// Function prototypes
bool isCommonWord(string word);
string processWord(string word);
map<string, vector<int>> createInvertedWordIndex(ifstream &inputFile);
void saveInvertedWordIndex(const map<string, vector<int>> &wordMap, const string &filename);

int main() {
	string inputPath;
	// Get input file path from the user
	cout << "Write path to your file, including file name (Ex: C:/othello.txt): ";
	getline(cin, inputPath);

	ifstream inputFile(inputPath);
	if (!inputFile) {
		cerr << "Cannot open input file, check the path.\n";
		return 1;
	}

	auto invertedWordIndex = createInvertedWordIndex(inputFile);
	saveInvertedWordIndex(invertedWordIndex, "invertedWordIndex.txt");

	cout << "Inverted word index saved to invertedWordIndex.txt\n";
}

// Function to to ignore the common words
bool isCommonWord(string word) {
	static const set<string> commonWords = {"a","and","the","they","to","for","you","your"}; // Create only once
	return commonWords.count(word) > 0;
}

// Function to keep only letters and hyphenated words, all converted to lower case
string processWord(string word) {
	string result;

	for (char c : word) {
		if (isalpha(c) || c == '-') { // Keep only letters and hyphenated words
			result += tolower(c);
		} else if (c == '—') { // some special dash just convert to space
			result += ' ';
		}
	}
	return result;
}

// Read words from file and create the inverted word index
map<string, vector<int>> createInvertedWordIndex(ifstream &inputFile) {
	map<string, vector<int>> wordMap;
	string word;
	int position = 0;

	while (inputFile >> word) {
		string processed = processWord(word);
		if (!processed.empty() && !isCommonWord(processed)) {
			wordMap[processed].push_back(position);
		}
		++position;
	}
	return wordMap;
}

// Save file
void saveInvertedWordIndex(const map<string, vector<int>> &wordMap, const string &filename) {
	ofstream outputFile(filename);
	for (const auto &pair : wordMap) {
		outputFile << "\"" << pair.first << "\": [";
		for (int i = 0; i < pair.second.size(); ++i) {
			outputFile << pair.second[i];
			if (i < pair.second.size() - 1) outputFile << ", ";
		}
		outputFile << "]\n";
	}
}
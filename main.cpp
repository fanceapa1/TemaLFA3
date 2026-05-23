#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <set>
#include <queue>

using namespace std;

int main()
{
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        return 1;
    }

    string line;

    vector<char> nonTerminals;
    getline(fin, line);
    stringstream ss_nt(line);
    char nt;
    while (ss_nt >> nt) {
        nonTerminals.push_back(nt);
    }

    vector<char> terminals;
    getline(fin, line);
    stringstream ss_t(line);
    char t;
    while (ss_t >> t) {
        terminals.push_back(t);
    }

    int numProductions;
    fin >> numProductions;

    vector<pair<char, string>> productions;
    bool hasLambda = false;
    for (int i = 0; i < numProductions; ++i) {
        char leftSide;
        string rightSide;
        fin >> leftSide >> rightSide;

        if (rightSide == "λ" || rightSide == "lambda") {
            hasLambda = true;
        }
        productions.emplace_back(leftSide, rightSide);
    }

    char startSymbol;
    fin >> startSymbol;

    int targetLength;
    fin >> targetLength;

    set<string> finalWords;
    queue<string> q;
    set<string> visited;

    string startStr(1, startSymbol);
    q.push(startStr);
    visited.insert(startStr);

    while (!q.empty()) {
        string curr = q.front();
        q.pop();

        bool isTerminalOnly = true;
        int firstNtPos = -1;
        int terminalCount = 0;

        for (size_t i = 0; i < curr.length(); ++i) {
            if (find(nonTerminals.begin(), nonTerminals.end(), curr[i]) != nonTerminals.end()) {
                if (isTerminalOnly) {
                    isTerminalOnly = false;
                    firstNtPos = static_cast<int>(i);
                }
            } else {
                terminalCount++;
            }
        }

        if (isTerminalOnly) {
            if (curr.length() == static_cast<size_t>(targetLength)) {
                finalWords.insert(curr);
            }
            continue;
        }

        if (terminalCount > targetLength) {
            continue;
        }

        if (!hasLambda && curr.length() > static_cast<size_t>(targetLength)) {
            continue;
        }

        char ntToReplace = curr[firstNtPos];
        for (const auto& prod : productions) {
            if (prod.first == ntToReplace) {
                string nextStr = curr;
                string rhs = prod.second;

                if (rhs == "λ" || rhs == "lambda") {
                    rhs = "";
                }

                nextStr.replace(firstNtPos, 1, rhs);

                if (visited.find(nextStr) == visited.end()) {
                    visited.insert(nextStr);
                    q.push(nextStr);
                }
            }
        }
    }

    if (finalWords.empty()) {
        fout << "NU EXISTA\n";
    } else {
        for (const string& word : finalWords) {
            fout << word << "\n";
        }
    }

    fin.close();
    fout.close();

    return 0;
}
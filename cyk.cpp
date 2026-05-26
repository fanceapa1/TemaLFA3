#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>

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
    for (int i = 0; i < numProductions; ++i) {
        char leftSide;
        string rightSide;
        fin >> leftSide >> rightSide;
        productions.emplace_back(leftSide, rightSide);
    }

    char startSymbol;
    fin >> startSymbol;

    string w;
    fin >> w;

    int n = static_cast<int>(w.length());

    vector<vector<set<char>>> table(n + 1, vector<set<char>>(n));

    for (int i = 0; i < n; ++i) {
        for (const auto& p : productions) {
            if (p.second.length() == 1 && p.second[0] == w[i]) {
                table[1][i].insert(p.first);
            }
        }
    }

    for (int l = 2; l <= n; ++l) {
        for (int i = 0; i <= n - l; ++i) {
            for (int k = 1; k < l; ++k) {
                const set<char>& leftSet = table[k][i];
                const set<char>& rightSet = table[l - k][i + k];

                for (char B : leftSet) {
                    for (char C : rightSet) {
                        for (const auto& p : productions) {
                            if (p.second.length() == 2 && p.second[0] == B && p.second[1] == C) {
                                table[l][i].insert(p.first);
                            }
                        }
                    }
                }
            }
        }
    }

    if (table[n][0].find(startSymbol) != table[n][0].end()) {
        fout << "DA\n";
    } else {
        fout << "NU\n";
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i > j) {
                fout << "- ";
            } else {
                int l = j - i + 1;
                int start = i;
                if (table[l][start].empty()) {
                    fout << "- ";
                } else {
                    for (char c : table[l][start]) {
                        fout << c;
                    }
                    fout << " ";
                }
            }
        }
        fout << "\n";
    }

    return 0;
}
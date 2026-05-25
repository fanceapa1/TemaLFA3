#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

void generateCombinations(const string& rhs, const set<char>& nullables, size_t index, const string& current, set<string>& results) {
    if (index == rhs.length()) {
        if (!current.empty()) {
            results.insert(current);
        }
        return;
    }

    const char c = rhs[index];

    if (nullables.find(c) != nullables.end()) {
        generateCombinations(rhs, nullables, index + 1, current, results);
        generateCombinations(rhs, nullables, index + 1, current + c, results);
    } else {
        generateCombinations(rhs, nullables, index + 1, current + c, results);
    }
}

int main()
{
    ifstream fin("input.txt");
    ofstream fout("output.txt");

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

    int targetLength;
    fin >> targetLength;

    set<char> nullables;
    bool changed = true;

    while (changed) {
        changed = false;
        for (const auto& p : productions) {
            if (nullables.find(p.first) == nullables.end()) {
                if (p.second == "lambda") {
                    nullables.insert(p.first);
                    changed = true;
                } else {
                    bool all_null = true;
                    for (char c : p.second) {
                        if (find(terminals.begin(), terminals.end(), c) != terminals.end() ||
                            nullables.find(c) == nullables.end()) {
                            all_null = false;
                            break;
                        }
                    }
                    if (all_null) {
                        nullables.insert(p.first);
                        changed = true;
                    }
                }
            }
        }
    }

    set<pair<char, string>> newProductions;

    for (const auto& p : productions) {
        if (p.second == "lambda") continue;

        set<string> combinations;
        generateCombinations(p.second, nullables, 0, "", combinations);

        for (const string& new_rhs : combinations) {
            newProductions.insert({p.first, new_rhs});
        }
    }

    map<char, set<char>> reachable;
    for (char n : nonTerminals) {
        reachable[n].insert(n);
    }

    bool unit_changed = true;
    while (unit_changed) {
        unit_changed = false;
        for (char A : nonTerminals) {
            for (char B : reachable[A]) {
                for (const auto& p : newProductions) {
                    if (p.first == B && p.second.length() == 1 &&
                        find(nonTerminals.begin(), nonTerminals.end(), p.second[0]) != nonTerminals.end()) {

                        if (reachable[A].insert(p.second[0]).second) {
                            unit_changed = true;
                        }
                    }
                }
            }
        }
    }

    set<pair<char, string>> finalProductions;
    for (char A : nonTerminals) {
        for (char B : reachable[A]) {
            for (const auto& p : newProductions) {
                if (p.first == B) {
                    bool is_unit = (p.second.length() == 1 &&
                                    find(nonTerminals.begin(), nonTerminals.end(), p.second[0]) != nonTerminals.end());

                    if (!is_unit) {
                        finalProductions.insert({A, p.second});
                    }
                }
            }
        }
    }

    for (size_t i = 0; i < nonTerminals.size(); ++i) {
        fout << nonTerminals[i] << (i + 1 == nonTerminals.size() ? "" : " ");
    }
    fout << "\n";

    for (size_t i = 0; i < terminals.size(); ++i) {
        fout << terminals[i] << (i + 1 == terminals.size() ? "" : " ");
    }
    fout << "\n";

    fout << finalProductions.size() << "\n";
    for (const auto& p : finalProductions) {
        fout << p.first << " " << p.second << "\n";
    }

    fout << startSymbol << "\n";
    fout << targetLength << "\n";

    return 0;
}
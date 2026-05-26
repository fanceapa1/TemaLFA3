#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

void generateCombinations(const string& rhs, const set<char>& nullables, size_t const index, const string& current, set<string>& results) {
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
    vector<char> originalNonTerminals = nonTerminals;

    vector<char> terminals;
    getline(fin, line);
    stringstream ss_t(line);
    char t;
    while (ss_t >> t) {
        terminals.push_back(t);
    }
    vector<char> originalTerminals = terminals;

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

    map<char, set<char>> reachableUnit;
    for (char n : nonTerminals) {
        reachableUnit[n].insert(n);
    }

    bool unit_changed = true;
    while (unit_changed) {
        unit_changed = false;
        for (char A : nonTerminals) {
            for (char B : reachableUnit[A]) {
                for (const auto& p : newProductions) {
                    if (p.first == B && p.second.length() == 1 &&
                        find(nonTerminals.begin(), nonTerminals.end(), p.second[0]) != nonTerminals.end()) {

                        if (reachableUnit[A].insert(p.second[0]).second) {
                            unit_changed = true;
                        }
                    }
                }
            }
        }
    }

    set<pair<char, string>> finalProductions;
    for (char A : nonTerminals) {
        for (char B : reachableUnit[A]) {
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

    set<char> terminating;
    for (char term : terminals) {
        terminating.insert(term);
    }

    bool term_changed = true;
    while (term_changed) {
        term_changed = false;
        for (const auto& p : finalProductions) {
            if (terminating.find(p.first) == terminating.end()) {
                bool all_terminating = true;
                for (char c : p.second) {
                    if (terminating.find(c) == terminating.end()) {
                        all_terminating = false;
                        break;
                    }
                }
                if (all_terminating) {
                    terminating.insert(p.first);
                    term_changed = true;
                }
            }
        }
    }

    set<pair<char, string>> termFilteredProductions;
    for (const auto& p : finalProductions) {
        if (terminating.find(p.first) != terminating.end()) {
            bool keep = true;
            for (char c : p.second) {
                if (terminating.find(c) == terminating.end()) {
                    keep = false;
                    break;
                }
            }
            if (keep) {
                termFilteredProductions.insert(p);
            }
        }
    }
    finalProductions = termFilteredProductions;

    set<char> reachable;
    reachable.insert(startSymbol);

    bool reach_changed = true;
    while (reach_changed) {
        reach_changed = false;
        for (const auto& p : finalProductions) {
            if (reachable.find(p.first) != reachable.end()) {
                for (char c : p.second) {
                    if (reachable.find(c) == reachable.end()) {
                        reachable.insert(c);
                        reach_changed = true;
                    }
                }
            }
        }
    }

    set<pair<char, string>> completelyFinalProductions;
    for (const auto& p : finalProductions) {
        if (reachable.find(p.first) != reachable.end()) {
            completelyFinalProductions.insert(p);
        }
    }
    finalProductions = completelyFinalProductions;

    vector<char> finalNonTerminals;
    for (char nonTerm : nonTerminals) {
        if (terminating.find(nonTerm) != terminating.end() && reachable.find(nonTerm) != reachable.end()) {
            finalNonTerminals.push_back(nonTerm);
        }
    }
    nonTerminals = finalNonTerminals;

    if (find(nonTerminals.begin(), nonTerminals.end(), startSymbol) == nonTerminals.end()) {
        nonTerminals.push_back(startSymbol);
    }

    vector<char> finalTerminals;
    for (char term : terminals) {
        if (reachable.find(term) != reachable.end()) {
            finalTerminals.push_back(term);
        }
    }
    terminals = finalTerminals;

    set<char> usedNT(originalNonTerminals.begin(), originalNonTerminals.end());
    char next_available = 'A';
    auto get_new_nt = [&]() -> char {
        while (usedNT.find(next_available) != usedNT.end()) {
            next_available++;
        }
        usedNT.insert(next_available);
        return next_available;
    };

    set<pair<char, string>> step3Productions;
    map<char, char> termToNT;

    for (const auto& p : finalProductions) {
        if (p.second.length() >= 2) {
            string new_rhs;
            for (char c : p.second) {
                if (find(originalTerminals.begin(), originalTerminals.end(), c) != originalTerminals.end()) {
                    if (termToNT.find(c) == termToNT.end()) {
                        char new_nt = get_new_nt();
                        termToNT[c] = new_nt;
                        nonTerminals.push_back(new_nt);
                        step3Productions.insert({new_nt, string(1, c)});
                    }
                    new_rhs += termToNT[c];
                } else {
                    new_rhs += c;
                }
            }
            step3Productions.insert({p.first, new_rhs});
        } else {
            step3Productions.insert(p);
        }
    }

    set<pair<char, string>> cnfProductions;
    map<string, char> pairToNT;

    for (const auto& p : step3Productions) {
        string currentRHS = p.second;

        while (currentRHS.length() > 2) {
            string pairStr = currentRHS.substr(0, 2);
            char new_nt;

            if (pairToNT.find(pairStr) == pairToNT.end()) {
                new_nt = get_new_nt();
                pairToNT[pairStr] = new_nt;
                nonTerminals.push_back(new_nt);
                cnfProductions.insert({new_nt, pairStr});
            } else {
                new_nt = pairToNT[pairStr];
            }

            currentRHS = string(1, new_nt) + currentRHS.substr(2);
        }
        cnfProductions.insert({p.first, currentRHS});
    }

    finalProductions = cnfProductions;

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
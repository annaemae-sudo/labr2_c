#include "genome.h"


AlienGenome::AlienGenome() {}

AlienGenome::~AlienGenome() {}

char AlienGenome::getType() const { return 'G'; } 


string AlienGenome::solve(const string& g1, const string& g2) {
    if (g1.length() < 2) return "0"; // Нет пар
    if (g2.length() < 2) return "0"; // Во втором геноме нет пар

    Set pairs;

    for (size_t i = 0; i < g2.length() - 1; ++i) {
        string pair = g2.substr(i, 2);
        pairs.add(pair);
    }

    int count = 0;
    for (size_t i = 0; i < g1.length() - 1; ++i) {
        string pair = g1.substr(i, 2);
        if (pairs.contains(pair)) {
            count++;
        }
    }

    return to_string(count);
}


void AlienGenome::execute(const string& cmd, const vector<string>& tokens) {
    if (cmd == "GENOME") {
        if (tokens.size() < 4) { 
            cout << "GENOME: missing arguments (need 2 strings)" << endl; 
            return; 
        }
        cout << solve(tokens[2], tokens[3]) << endl;
    }
}


void AlienGenome::print() {
    cout << "AlienGenome (variant 5) ready" << endl;
}


void AlienGenome::save(ostream& out) const {
    out << 0;
}


void AlienGenome::load(istream& in) {
    (void)in;
}
#ifndef GENOME_H
#define GENOME_H

#include "istructure.h"
#include "set.h"
#include <string>
#include <vector>
using namespace std;

class AlienGenome : public IStructure {
private:
    string solve(const string& g1, const string& g2);

public:
    AlienGenome();
    ~AlienGenome();

    void print() override;
    void execute(const string& cmd, const vector<string>& tokens) override;
    void save(ostream& out) const override;
    void load(istream& in) override;
    char getType() const override;
};

#endif
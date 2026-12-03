#ifndef STRESS_H
#define STRESS_H

#include "istructure.h"
#include "set.h"
#include <string>
#include <vector>
#include <cctype>
using namespace std;

class StressTest : public IStructure {
private:
    Set exact;
    Set lower;

    string toLower(const string& s);
    int countUppercase(const string& s);
    bool isIncorrect(const string& word);

public:
    StressTest();
    ~StressTest();

    void print() override;
    void execute(const string& cmd, const vector<string>& tokens) override;
    void save(ostream& out) const override;
    void load(istream& in) override;
    char getType() const override;
};

#endif
#ifndef BASEBALL_H
#define BASEBALL_H

#include "istructure.h"
#include "stack.h"
#include <string>
#include <sstream>
#include <cctype>
#include <vector>
using namespace std;

class Baseball : public IStructure {
private:
    Stack* st;

    static bool isNumber(const string& s);
    bool popInt(long long& out);

    string solve(const string& opsLine);

public:
    Baseball();
    ~Baseball();

    void print() override;
    void execute(const string& cmd, const vector<string>& tokens) override;
    void save(ostream& out) const override;
    void load(istream& in) override;
    char getType() const override;
};

#endif
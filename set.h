#ifndef SET_H
#define SET_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "istructure.h" 
#include "hash_table.h"

using namespace std;

class Set : public IStructure { 
private:
    HashMapChaining table;
    int count;

public:
    Set();
    ~Set();
    bool add(const string& value);
    bool remove(const string& value);
    bool contains(const string& value) const;
    int size() const { return count; }
    vector<string> getAll() const;
    void clear();

    // Методы, которые требует IStructure
    void print() override;
    void execute(const string& cmd, const vector<string>& tokens) override;
    void save(ostream& out) const override;
    void load(istream& in) override;
    char getType() const override;
};

#endif
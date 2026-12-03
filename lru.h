#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "istructure.h"
#include "hash_table.h"
#include "dlist.h"
#include <string>
#include <vector>
using namespace std;

class LRUCache : public IStructure {
private:
    int capacity;
    HashMapChaining map;
    DList list;

public:
    LRUCache();
    ~LRUCache();

    void print() override;
    void execute(const string& cmd, const vector<string>& tokens) override;
    void save(ostream& out) const override;
    void load(istream& in) override;
    char getType() const override;
};

#endif
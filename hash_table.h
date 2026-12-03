#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <sstream>
#include <string>
#include <functional>
#include <vector>
#include "slist.h"

using namespace std;

struct HashMapChaining {
	int capacity;
	int size;
	SList* buckets; // Заменили ForwardList на SList
	int hashFunc(const string& key) const;

	HashMapChaining(int cap = 1000);
	~HashMapChaining();
	void put(const string& key, const string& value);
	bool get(const string& key, string& value) const;
	bool remove(const string& key);
	bool contains(const string& key) const;
	int getSize() const { return size; }
	void clear();
	void save(ostream& out) const;
	void load(istream& in);
	
	// Возвращает вектор всех ключей
	vector<string> getAllKeys() const; 
};

struct HashMapCuckoo {
	struct Entry {
		string key;
		string value;
		bool used;
	};
	int capacity;
	int size;
	Entry* table1;
	Entry* table2;
	int hash1(const string& key) const;
	int hash2(const string& key) const;

	HashMapCuckoo(int cap = 1000);
	~HashMapCuckoo();
	void put(const string& key, const string& value);
	bool get(const string& key, string& value) const;
	bool remove(const string& key);
	bool contains(const string& key) const;
	int getSize() const { return size; }
	void clear();
	void save(ostream& out) const;
	void load(istream& in);
};

bool handleHashCommand(const string& cmd, istringstream& iss);
void saveHashState(ostream& out);
void loadHashState(istream& in);

extern HashMapChaining h1;
extern HashMapCuckoo h2;

#endif
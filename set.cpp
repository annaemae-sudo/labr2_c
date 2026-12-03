#include "set.h"

Set::Set() : count(0) {}

Set::~Set() {}

bool Set::add(const string& value) {
	if (table.contains(value)) return false;
	table.put(value, "");
	++count;
	return true;
}

bool Set::remove(const string& value) {
	if (!table.remove(value)) return false;
	--count;
	return true;
}

bool Set::contains(const string& value) const {
	return table.contains(value);
}

vector<string> Set::getAll() const {
	return table.getAllKeys();
}

void Set::clear() {
	table.clear();
	count = 0;
}

char Set::getType() const { return 'H'; } // H = Hash/Set

void Set::print() {
	cout << "Set: { ";
	vector<string> elems = getAll();
	for (const string& val : elems) {
		cout << val << " ";
	}
	cout << "}" << endl;
}

void Set::execute(const string& cmd, const vector<string>& tokens) {
	if (cmd == "SETADD") {
		if (tokens.size() < 3) return;
		cout << (add(tokens[2]) ? "TRUE" : "FALSE") << endl;
	} 
	else if (cmd == "SETDEL") {
		if (tokens.size() < 3) return;
		cout << (remove(tokens[2]) ? "TRUE" : "FALSE") << endl;
	} 
	else if (cmd == "SET_AT") {
		if (tokens.size() < 3) return;
		cout << (contains(tokens[2]) ? "TRUE" : "FALSE") << endl;
	}
}

void Set::save(ostream& out) const {
	table.save(out);
}

void Set::load(istream& in) {
	table.load(in);
	count = table.getSize(); // Синхронизируем счетчик после загрузки
}
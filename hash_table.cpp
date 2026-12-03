#include "hash_table.h"
#include <chrono>
#include <cstdlib>
#include <vector>

HashMapChaining::HashMapChaining(int cap) : capacity(cap), size(0) {
	buckets = new SList[capacity]; 
}

HashMapChaining::~HashMapChaining() {
	delete[] buckets;
}

int HashMapChaining::hashFunc(const string& key) const {
	return hash<string>{}(key) % capacity;
}

void HashMapChaining::put(const string& key, const string& value) {
	int idx = hashFunc(key);
	vector<string> items = buckets[idx].getAllKeys();
	
	for (const string& item : items) {
		size_t pos = item.find(':');
		string k = item.substr(0, pos);
		if (k == key) {
			buckets[idx].remove(item); 
			buckets[idx].insertTail(key + ":" + value); 
			return;
		}
	}
	buckets[idx].insertTail(key + ":" + value);
	++size;
}

bool HashMapChaining::get(const string& key, string& value) const {
	int idx = hashFunc(key);
	vector<string> items = buckets[idx].getAllKeys();
	
	for (const string& item : items) {
		size_t pos = item.find(':');
		string k = item.substr(0, pos);
		if (k == key) {
			value = item.substr(pos + 1);
			return true;
		}
	}
	return false;
}

bool HashMapChaining::remove(const string& key) {
	int idx = hashFunc(key);
	vector<string> items = buckets[idx].getAllKeys();
	
	for (const string& item : items) {
		size_t pos = item.find(':');
		string k = item.substr(0, pos);
		if (k == key) {
			buckets[idx].remove(item); 
			--size;
			return true;
		}
	}
	return false;
}

bool HashMapChaining::contains(const string& key) const {
	string dummy;
	return get(key, dummy);
}

void HashMapChaining::clear() {
	delete[] buckets;
	buckets = new SList[capacity];
	size = 0;
}

void HashMapChaining::save(ostream& out) const {
	out << size;
	for (int i = 0; i < capacity; ++i) {
		vector<string> items = buckets[i].getAllKeys();
		for (const string& item : items) {
			out << " " << item; 
		}
	}
}

void HashMapChaining::load(istream& in) {
	clear();
	int n;
	if (!(in >> n)) return;
	for (int i = 0; i < n; ++i) {
		string kv;
		if (in >> kv) {
			size_t pos = kv.find(':');
			string k = kv.substr(0, pos);
			string v = kv.substr(pos + 1);
			put(k, v);
		}
	}
}

vector<string> HashMapChaining::getAllKeys() const {
	vector<string> keys;
	for (int i = 0; i < capacity; ++i) {
		vector<string> items = buckets[i].getAllKeys();
		for (const string& item : items) {
			size_t pos = item.find(':');
			keys.push_back(item.substr(0, pos));
		}
	}
	return keys;
}


// ==========================================
// КОД ДЛЯ HashMapCuckoo (Кукушка)
// ==========================================

HashMapCuckoo::HashMapCuckoo(int cap) : capacity(cap), size(0) {
	table1 = new Entry[capacity];
	table2 = new Entry[capacity];
	for (int i = 0; i < capacity; ++i) {
		table1[i].used = false;
		table2[i].used = false;
	}
}

HashMapCuckoo::~HashMapCuckoo() {
	delete[] table1;
	delete[] table2;
}

int HashMapCuckoo::hash1(const string& key) const {
	return hash<string>{}(key) % capacity;
}

int HashMapCuckoo::hash2(const string& key) const {
	return (hash<string>{}(key) / capacity + 1) % capacity;
}

void HashMapCuckoo::put(const string& key, const string& value) {
	string dummy;
	if (get(key, dummy)) {
		int idx = hash1(key);
		if (table1[idx].used && table1[idx].key == key) {
			table1[idx].value = value;
			return;
		}
		idx = hash2(key);
		if (table2[idx].used && table2[idx].key == key) {
			table2[idx].value = value;
			return;
		}
	}
	string curKey = key;
	string curVal = value;
	for (int loop = 0; loop < 500; ++loop) {
		int idx1 = hash1(curKey);
		if (!table1[idx1].used) {
			table1[idx1].key = curKey;
			table1[idx1].value = curVal;
			table1[idx1].used = true;
			++size;
			return;
		}
		swap(curKey, table1[idx1].key);
		swap(curVal, table1[idx1].value);
		int idx2 = hash2(curKey);
		if (!table2[idx2].used) {
			table2[idx2].key = curKey;
			table2[idx2].value = curVal;
			table2[idx2].used = true;
			++size;
			return;
		}
		swap(curKey, table2[idx2].key);
		swap(curVal, table2[idx2].value);
	}
	clear();
	put(key, value);
}

bool HashMapCuckoo::get(const string& key, string& value) const {
	int i1 = hash1(key);
	if (table1[i1].used && table1[i1].key == key) {
		value = table1[i1].value;
		return true;
	}
	int i2 = hash2(key);
	if (table2[i2].used && table2[i2].key == key) {
		value = table2[i2].value;
		return true;
	}
	return false;
}

bool HashMapCuckoo::remove(const string& key) {
	int i1 = hash1(key);
	if (table1[i1].used && table1[i1].key == key) {
		table1[i1].used = false;
		--size;
		return true;
	}
	int i2 = hash2(key);
	if (table2[i2].used && table2[i2].key == key) {
		table2[i2].used = false;
		--size;
		return true;
	}
	return false;
}

bool HashMapCuckoo::contains(const string& key) const {
	string dummy;
	return get(key, dummy);
}

void HashMapCuckoo::clear() {
	for (int i = 0; i < capacity; ++i) {
		table1[i].used = false;
		table2[i].used = false;
	}
	size = 0;
}

void HashMapCuckoo::save(ostream& out) const {
	out << size;
	for (int i = 0; i < capacity; ++i) {
		if (table1[i].used) out << " " << table1[i].key << ":" << table1[i].value;
	}
	for (int i = 0; i < capacity; ++i) {
		if (table2[i].used) out << " " << table2[i].key << ":" << table2[i].value;
	}
}	

void HashMapCuckoo::load(istream& in) {
	clear();
	int n;
	if (!(in >> n)) return;
	for (int i = 0; i < n; ++i) {
		string kv;
		if (in >> kv) {
			size_t pos = kv.find(':');
			string k = kv.substr(0, pos);
			string v = kv.substr(pos + 1);
			put(k, v);
		}
	}
}

// ==========================================
// ОБРАБОТКА КОМАНД
// ==========================================

HashMapChaining h1;
HashMapCuckoo h2;

bool handleHashCommand(const string& cmd, istringstream& iss) {
	string k, v;
	if (cmd == "H1_SET") { iss >> k >> v; h1.put(k, v); return true; }
	if (cmd == "H1_GET") {
		iss >> k;
		if (h1.get(k, v)) cout << v << "\n";
		else cout << "NOT_FOUND\n";
		return true;
	}
	if (cmd == "H1_DEL") {
		iss >> k;
		cout << (h1.remove(k) ? "TRUE" : "FALSE") << "\n";
		return true;
	}
	if (cmd == "H1_CLEAR") { h1.clear(); return true; }
	if (cmd == "H2_SET") { iss >> k >> v; h2.put(k, v); return true; }
	if (cmd == "H2_GET") {
		iss >> k;
		if (h2.get(k, v)) cout << v << "\n";
		else cout << "NOT_FOUND\n";
		return true;
	}
	if (cmd == "H2_DEL") {
		iss >> k;
		cout << (h2.remove(k) ? "TRUE" : "FALSE") << "\n";
		return true;
	}
	if (cmd == "H2_CLEAR") { h2.clear(); return true; }

	if (cmd == "HASH_ANALYZE") {
		int cap, n;
		if (!(iss >> cap >> n)) return true;
		if (n > cap * 2) n = cap * 2;

		string* keys = new string[n];
		size_t total_str_mem = 0;
		for (int i = 0; i < n; ++i) {
			string key = "";
			for (int j = 0; j < 8; ++j) key += (char)('a' + rand() % 26);
			keys[i] = key;
			total_str_mem += key.length() + 1 + 3 + 1;
		}

		HashMapChaining chain(cap);
		int chain_collisions = 0;
		for (int i = 0; i < n; ++i) {
			int idx = chain.hashFunc(keys[i]);
			if (!chain.buckets[idx].getAllKeys().empty()) {
				chain_collisions++;
			}
			chain.put(keys[i], "val");
		}

		int searches = 10000;
		auto start = chrono::high_resolution_clock::now();
		for (int i = 0; i < searches; ++i) {
			string dummy;
			chain.get(keys[rand() % n], dummy);
		}
		auto end = chrono::high_resolution_clock::now();
		double chain_time = chrono::duration<double, nano>(end - start).count() / searches;

		size_t chain_mem = cap * sizeof(SList) + n * sizeof(Node) + total_str_mem;

		HashMapCuckoo cuckoo(cap);
		int cuckoo_collisions = 0;
		for (int i = 0; i < n; ++i) {
			int idx1 = cuckoo.hash1(keys[i]);
			int idx2 = cuckoo.hash2(keys[i]);
			if ((cuckoo.table1[idx1].used && cuckoo.table1[idx1].key != keys[i]) || 
				(cuckoo.table2[idx2].used && cuckoo.table2[idx2].key != keys[i])) {
				cuckoo_collisions++;
			}
			cuckoo.put(keys[i], "val");
		}

		start = chrono::high_resolution_clock::now();
		for (int i = 0; i < searches; ++i) {
			string dummy;
			cuckoo.get(keys[rand() % n], dummy);
		}
		end = chrono::high_resolution_clock::now();
		double cuckoo_time = chrono::duration<double, nano>(end - start).count() / searches;

		size_t cuckoo_mem = 2 * cap * sizeof(HashMapCuckoo::Entry) + total_str_mem;

		cout << "Анализ хэширования:\n";
		cout << "Размер таблицы: " << cap << ", элементов: " << n << "\n";
		cout << "Метод цепочек:\n";
		cout << "  Коллизий: " << chain_collisions << "\n";
		cout << "  Среднее время поиска: " << chain_time << " нс\n";
		cout << "  Расход памяти: " << chain_mem << " байт\n";
		cout << "Метод кукушки:\n";
		cout << "  Коллизий: " << cuckoo_collisions << "\n";
		cout << "  Среднее время поиска: " << cuckoo_time << " нс\n";
		cout << "  Расход памяти: " << cuckoo_mem << " байт\n";

		delete[] keys;
		return true;
	}

	return false;
}

void saveHashState(ostream& out) {
	out << "\nH1 ";
	h1.save(out);
	out << "\nH2 ";
	h2.save(out);
}

void loadHashState(istream& in) {
	string type;
	if (!(in >> type)) return;
	if (type == "H1") h1.load(in);
	if (!(in >> type)) return;
	if (type == "H2") h2.load(in);
}
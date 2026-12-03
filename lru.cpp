#include "lru.h"

LRUCache::LRUCache() : capacity(2) {}

LRUCache::~LRUCache() {}

char LRUCache::getType() const { return 'R'; } // R = Recency

void LRUCache::print() {
    cout << "LRU Cache (Capacity: " << capacity << "): ";
    list.print(); // Выведет список от самых новых к старым
}

void LRUCache::execute(const string& cmd, const vector<string>& tokens) {
    if (cmd == "LRUINIT") {
        if (tokens.size() < 3) return;
        capacity = stoi(tokens[2]);
        map.clear();
        list.clear();
        cout << "LRU initialized with capacity " << capacity << endl;
    } 
    else if (cmd == "LRUSET") {
        if (tokens.size() < 4) return;
        string key = tokens[2];
        string val = tokens[3];

        // Если ключ уже есть, обновляем его и переносим в начало (самый свежий)
        if (map.contains(key)) {
            map.put(key, val);
            list.remove(key);
            list.insertHead(key);
        } 
        else {
            // Если места нет, удаляем самый старый (хвост списка)
            if (map.getSize() >= capacity) {
                string lru_key = list.getTail();
                if (!lru_key.empty()) {
                    list.remove(lru_key);
                    map.remove(lru_key);
                }
            }
            // Добавляем новый
            map.put(key, val);
            list.insertHead(key);
        }
    } 
    else if (cmd == "LRUGET") {
        if (tokens.size() < 3) return;
        string key = tokens[2];
        string val;

        // Если нашли, возвращаем значение и обновляем "свежесть" в списке
        if (map.get(key, val)) {
            cout << val << endl;
            list.remove(key);
            list.insertHead(key);
        } else {
            cout << "-1" << endl;
        }
    }
}

void LRUCache::save(ostream& out) const {
    out << capacity << " ";
    map.save(out);
}

void LRUCache::load(istream& in) {
    in >> capacity;
    map.load(in);
    
    // Восстанавливаем список по данным из хеш-таблицы
    list.clear();
    vector<string> keys = map.getAllKeys();
    for (const string& k : keys) {
        list.insertHead(k); // Порядок не сохраняется, это нормально для лабы
    }
}
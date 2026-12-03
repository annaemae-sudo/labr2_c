#include "stress.h"


StressTest::StressTest() {}

StressTest::~StressTest() {}

char StressTest::getType() const { return 'A'; } // A = Accent


// перевод в нижний регистр
string StressTest::toLower(const string& s) {
    string res = s;
    for (char& c : res) {
        c = tolower(c);
    }
    return res;
}


// подсчет ударений (заглавных букв)
int StressTest::countUppercase(const string& s) {
    int count = 0;
    for (char c : s) {
        if (isupper(c)) count++;
    }
    return count;
}


// проверка одного слова на ошибку
bool StressTest::isIncorrect(const string& word) {
    string l_word = toLower(word);
    
    if (lower.contains(l_word)) {
        // Слово есть в словаре. Оно должно точно совпадать с одним из вариантов
        return !exact.contains(word);
    } else {
        // Слова нет в словаре. Ударение должно быть ровно одно (1 заглавная буква)
        return countUppercase(word) != 1;
    }
}


void StressTest::execute(const string& cmd, const vector<string>& tokens) {
    if (cmd == "STRESS") {
        if (tokens.size() < 5) { 
            cout << "STRESS: missing arguments" << endl; 
            return; 
        }

        int N = stoi(tokens[2]);
        if (tokens.size() < 3 + N + 1) {
            cout << "STRESS: not enough dictionary words or missing text" << endl;
            return;
        }

        // Очищаем словари перед новым тестом
        exact.clear();
        lower.clear();

        // 1. Загружаем словарь
        for (int i = 0; i < N; ++i) {
            string w = tokens[3 + i];
            exact.add(w);
            lower.add(toLower(w));
        }

        // 2. Проверяем текст
        int errors = 0;
        for (size_t i = 3 + N; i < tokens.size(); ++i) {
            if (isIncorrect(tokens[i])) {
                errors++;
            }
        }

        cout << errors << endl;
    }
}


void StressTest::print() {
    cout << "StressTest (variant 5) ready" << endl;
}


void StressTest::save(ostream& out) const {
    out << 0;
}


void StressTest::load(istream& in) {
    (void)in;
}
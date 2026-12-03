#include "baseball.h"


Baseball::Baseball() : st(new Stack()) {}

Baseball::~Baseball() {
    delete st;
}

char Baseball::getType() const { return 'B'; }


// проверка что число
bool Baseball::isNumber(const string& s) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+') {
        if (s.size() == 1) return false;
        i = 1;
    }
    for (; i < s.size(); ++i) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}


// снять верх и превратить в число
bool Baseball::popInt(long long& out) {
    string top = st->remove();
    if (top == "EMPTY" || !isNumber(top)) return false;
    out = stoll(top);
    return true;
}


// основной алгоритм
string Baseball::solve(const string& opsLine) {
    // чистим стек от прошлых прогонов
    while (st->remove() != "EMPTY") {}

    istringstream iss(opsLine);
    string op;

    while (iss >> op) {
        if (op == "C") {
            if (st->remove() == "EMPTY") return "ERROR";
        }
        else if (op == "D") {
            long long a;
            if (!popInt(a)) return "ERROR";
            st->insert(to_string(a));
            st->insert(to_string(a * 2));
        }
        else if (op == "+") {
            long long b, a;
            if (!popInt(b)) return "ERROR";
            if (!popInt(a)) {
                st->insert(to_string(b));
                return "ERROR";
            }
            st->insert(to_string(a));      // возвращаем первое число обратно
            st->insert(to_string(b));      // возвращаем второе число обратно
            st->insert(to_string(a + b));  // добавляем новое (их сумму)
        }
        else if (isNumber(op)) {
            st->insert(op);
        }
        else {
            return "ERROR";
        }
    }

    // сумма оставшихся
    long long sum = 0;
    long long v;
    while (popInt(v)) {
        sum += v;
    }
    return to_string(sum);
}


void Baseball::execute(const string& cmd, const vector<string>& tokens) {
    if (cmd == "BALL") {
        if (tokens.size() < 3) { cout << "EVAL: missing operations" << endl; return; }
        string opsLine;
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (i > 2) opsLine += ' ';
            opsLine += tokens[i];
        }
        cout << solve(opsLine) << endl;
    }
}


void Baseball::print() {
    cout << "Baseball (variant 9) ready" << endl;
}


void Baseball::save(ostream& out) const {
    out << 0;
}


void Baseball::load(istream& in) {
    (void)in;
}
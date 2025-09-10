#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

bool isRussian(const string& str) {
    string russian_chars = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    for (char c : str) {
        if (russian_chars.find(c) != string::npos) {
            return true;
        }
    }
    return false;
}

string toLower(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char c) { return tolower(c); });
    return result;
}

string removeDigits(const string& str) {
    string result;
    copy_if(str.begin(), str.end(), back_inserter(result),
            [](char c) { return !isdigit(c); });
    return result;
}

string getStringForComparison(const string& str) {
    return toLower(removeDigits(str));
}

int main() {
    ifstream file("library.txt");
    vector<string> references;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            references.push_back(line);
        }
    }
    file.close();
    vector<string> russian_refs;
    vector<string> english_refs;
    for (const auto& ref : references) {
        if (isRussian(ref)) {
            russian_refs.push_back(ref);
        } else {
            english_refs.push_back(ref);
        }
    }
    auto compare = [](const string& a, const string& b) {
        return getStringForComparison(a) < getStringForComparison(b);
    };
    sort(russian_refs.begin(), russian_refs.end(), compare);
    sort(english_refs.begin(), english_refs.end(), compare);
    cout << "Список литературы с цифрами:" << endl;
    for (const auto& ref : russian_refs) {
        cout << ref << endl;
    }
    for (const auto& ref : english_refs) {
        cout << ref << endl;
    }
    cout << "Список литературы без цифр:" << endl;
    for (const auto& ref : russian_refs) {
        cout << removeDigits(ref) << endl;
    }
    for (const auto& ref : english_refs) {
        cout << removeDigits(ref) << endl;
    }

    return 0;
}
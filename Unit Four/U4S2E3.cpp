#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

vector<char> readFile() {
    vector<char> charList;
    int numFromFile;
    ifstream fileReader("secretLetter.txt");

    while (fileReader >> numFromFile) {
        charList.push_back(static_cast<char>(numFromFile));
    }

    return charList;
}

char findMaxChar(const vector<char>& list) {
    char maxChar = list[0];

    for (size_t i = 1; i < list.size(); ++i) {
        if (list[i] > maxChar) {
            maxChar = list[i];
        }
    }

    return maxChar;
}

int main() {
    vector<char> charList = readFile();

    if (charList.empty()) {
        cout << "No characters were read from secretLetter.txt." << endl;
    }

    char maxChar = findMaxChar(charList);
    cout << "The maximum character is: " << maxChar << " or " << static_cast<int>(maxChar) << endl;
}
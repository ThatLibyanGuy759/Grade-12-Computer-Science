#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

void createFile(string fileName){
    int numOne;
    int numTwo;
    int numThree;
    int numFour;
    int numFive;

    ofstream fileWriter(fileName);

    cout << "Please enter your first number" << endl;
    cin >> numOne;

    cout << "Please enter your second num" << endl;
    cin >> numTwo;

    cout << "Please enter your third num" << endl;
    cin >> numThree;

    cout << "Please enter your fourth num" << endl;
    cin >> numFour;

    cout << "Please enter your fith num" << endl;

    cin >> numFive;

    fileWriter << numOne << endl << numTwo << endl << numThree << endl  << numFour << endl  << numFive;
    fileWriter.close();


}

int main(){
    string fileName;

    cout << "Please enter the name of the file you would like to create" << endl;
    getline(cin, fileName);

    createFile(fileName);
}
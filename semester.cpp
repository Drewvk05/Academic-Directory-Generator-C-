#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <limits>

using namespace std;
namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./semester <base_path>\n";
        return 1;
    }

    fs::path basePath = argv[1];

    if (!fs::exists(basePath)) {
        cout << "Error: Path does not exist.\n";
        return 1;
    }

    cout << "Base path: " << basePath << "\n";

    string semName;
    int weekCount;
    int classCount;

    struct Info {
        string name;
        int count;
    };

    struct Class {
        string name;
        int lecCount;
        vector<Info> AsgTypes;
        vector<Info> TestTypes;
    };

    vector<Class> classes;

    cout << "Enter Semester Name:\n";
    getline(cin, semName);

    cout << "Enter the Semester Length in Weeks:\n";
    while (!(cin >> weekCount)) {
        cout << "Invalid input. Enter a number:\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Number of Classes for Semester:\n";
    while (!(cin >> classCount)) {
        cout << "Invalid input. Enter a number:\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < classCount; i++) {
        Class c;

        cout << "Enter Name of Class " << (i + 1) << ":\n";
        getline(cin, c.name);

        cout << "Enter Number of Lectures Per Week for Class " << (i + 1) << ":\n";
        while (!(cin >> c.lecCount)) {
            cout << "Invalid input. Enter a number:\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        c.lecCount *= weekCount;

        while (true) {
            string input;
            cout << "Enter the Name of Your Next Assignment Type (Assignment, Lab, Presentation, etc.) or enter x to continue:\n";
            getline(cin, input);

            if (input.empty()) {
                cout << "Input cannot be empty.\n";
                continue;
            }

            if (input == "x" || input == "X") {
                break;
            }

            int number;
            cout << "Enter the Number of " << input << "'s:\n";
            while (!(cin >> number)) {
                cout << "Invalid input. Enter a number:\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Info info;
            info.name = input;
            info.count = number;
            c.AsgTypes.push_back(info);
        }

        while (true) {
            string input;
            cout << "Enter the Name of Your Next Test Type (Test, Quiz, Midterm, Final, etc.) or enter x to continue:\n";
            getline(cin, input);

            if (input.empty()) {
                cout << "Input cannot be empty.\n";
                continue;
            }

            if (input == "x" || input == "X") {
                break;
            }

            int number;
            cout << "Enter the Number of " << input << "'s:\n";
            while (!(cin >> number)) {
                cout << "Invalid input. Enter a number:\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Info info;
            info.name = input;
            info.count = number;
            c.TestTypes.push_back(info);
        }

        classes.push_back(c);
    }

    fs::path semP = basePath / semName;
    fs::create_directories(semP);

    for (size_t i = 0; i < classes.size(); i++) {
        Class& c = classes[i];

        fs::path classP = semP / c.name;
        fs::path notesP = classP / "Notes";
        fs::path asgTP = classP / "Assignment Types";
        fs::path testTP = classP / "Test Types";

        fs::create_directories(classP);
        fs::create_directories(notesP);
        fs::create_directories(asgTP);
        fs::create_directories(testTP);

        for (int lec = 1; lec <= c.lecCount; lec++) {
            fs::path filePath = notesP / ("Lecture" + to_string(lec) + ".txt");

            ofstream file(filePath);
            file << "Course: " << c.name << "\n";
            file << "Lecture: " << lec << "\n\n";
            file << "Notes:\n";
        }

        for (size_t a = 0; a < c.AsgTypes.size(); a++) {
            fs::path asgP = asgTP / c.AsgTypes[a].name;
            fs::create_directories(asgP);

            for (int j = 1; j <= c.AsgTypes[a].count; j++) {
                string name = c.AsgTypes[a].name + " " + to_string(j);
                fs::path asgTNP = asgP / name;
                fs::create_directories(asgTNP);
            }
        }

        for (size_t t = 0; t < c.TestTypes.size(); t++) {
            fs::path testP = testTP / c.TestTypes[t].name;
            fs::create_directories(testP);

            for (int j = 1; j <= c.TestTypes[t].count; j++) {
                string name = c.TestTypes[t].name + " " + to_string(j);
                fs::path testTNP = testP / name;
                fs::create_directories(testTNP);
            }
        }
    }

    cout << "Semester folder structure created successfully.\n";
    return 0;
}
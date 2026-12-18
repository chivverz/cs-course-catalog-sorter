#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left;
    Node* right;

    explicit Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string toUpper(const string& str) {
    string result = str;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

class CourseBST {
private:
    Node* root;

    void insertNode(Node*& current, const Course& course) {
        if (current == nullptr) {
            current = new Node(course);
            return;
        }
        if (course.courseNumber < current->course.courseNumber) {
            insertNode(current->left, course);
        } else if (course.courseNumber > current->course.courseNumber) {
            insertNode(current->right, course);
        } else {
            current->course = course;
        }
    }

    const Course* searchNode(Node* current, const string& courseNumber) const {
        if (current == nullptr) {
            return nullptr;
        }
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }
        if (courseNumber < current->course.courseNumber) {
            return searchNode(current->left, courseNumber);
        }
        return searchNode(current->right, courseNumber);
    }

    void inOrderPrint(Node* current) const {
        if (current == nullptr) {
            return;
        }
        inOrderPrint(current->left);
        cout << current->course.courseNumber << ", " << current->course.courseName << endl;
        inOrderPrint(current->right);
    }

    void destroyTree(Node* current) {
        if (current == nullptr) {
            return;
        }
        destroyTree(current->left);
        destroyTree(current->right);
        delete current;
    }

public:
    CourseBST() : root(nullptr) {}

    ~CourseBST() {
        destroyTree(root);
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    void insert(const Course& course) {
        insertNode(root, course);
    }

    const Course* search(const string& courseNumber) const {
        return searchNode(root, toUpper(trim(courseNumber)));
    }

    void printAllInOrder() const {
        inOrderPrint(root);
    }
};

void printCourseDetails(const CourseBST& tree, const string& rawCourseId) {
    string targetId = toUpper(trim(rawCourseId));
    const Course* found = tree.search(targetId);

    if (found == nullptr) {
        cout << "Course " << targetId << " was not found.\n" << endl;
        return;
    }

    cout << found->courseNumber << ", " << found->courseName << endl;
    cout << "Prerequisites: ";
    if (found->prerequisites.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < found->prerequisites.size(); ++i) {
            if (i > 0) {
                cout << ", ";
            }
            const Course* prereqCourse = tree.search(found->prerequisites[i]);
            if (prereqCourse != nullptr) {
                cout << prereqCourse->courseNumber << " (" << prereqCourse->courseName << ")";
            } else {
                cout << found->prerequisites[i];
            }
        }
    }
    cout << "\n" << endl;
}

bool loadCoursesFromFile(const string& fileName, CourseBST& tree) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << fileName << "\"." << endl;
        return false;
    }

    CourseBST tempTree;
    string line;
    int lineNumber = 0;
    int loadedCount = 0;

    while (getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, ',')) {
            fields.push_back(trim(token));
        }

        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Warning: Skipping malformed record on line " << lineNumber << "." << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.courseName = fields[1];

        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(toUpper(fields[i]));
            }
        }

        tempTree.insert(course);
        ++loadedCount;
    }

    file.close();

    if (loadedCount == 0) {
        cout << "Error: No valid course records found in \"" << fileName << "\"." << endl;
        return false;
    }

    tree.clear();
    // Reload cleanly into tree from parsed file lines
    ifstream reload(fileName);
    while (getline(reload, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, ',')) {
            fields.push_back(trim(token));
        }
        if (fields.size() >= 2 && !fields[0].empty() && !fields[1].empty()) {
            Course course;
            course.courseNumber = toUpper(fields[0]);
            course.courseName = fields[1];
            for (size_t i = 2; i < fields.size(); ++i) {
                if (!fields[i].empty()) {
                    course.prerequisites.push_back(toUpper(fields[i]));
                }
            }
            tree.insert(course);
        }
    }
    reload.close();

    return true;
}

void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "\nWhat would you like to do? ";
}

int main() {
    CourseBST courseTree;
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner.\n" << endl;

    while (choice != 9) {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "\nInvalid input. Please enter 1, 2, 3, or 9.\n" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << endl;

        switch (choice) {
        case 1: {
            const string defaultFileName = "CS 300 ABCU_Advising_Program_Input.csv";
            string fileName;
            cout << "Enter the course data file name [" << defaultFileName << "]: ";
            getline(cin, fileName);
            fileName = trim(fileName);

            if (fileName.empty()) {
                fileName = defaultFileName;
            }

            dataLoaded = loadCoursesFromFile(fileName, courseTree);
            if (dataLoaded) {
                cout << "Courses loaded successfully.\n" << endl;
            } else {
                cout << "Course loading failed. Please try again.\n" << endl;
            }
            break;
        }
        case 2: {
            if (!dataLoaded || courseTree.isEmpty()) {
                cout << "Please load course data first using Option 1.\n" << endl;
            } else {
                cout << "Here is a sample schedule:\n" << endl;
                courseTree.printAllInOrder();
                cout << endl;
            }
            break;
        }
        case 3: {
            if (!dataLoaded || courseTree.isEmpty()) {
                cout << "Please load course data first using Option 1.\n" << endl;
            } else {
                string courseId;
                cout << "What course do you want to know about? ";
                getline(cin, courseId);
                cout << endl;
                printCourseDetails(courseTree, courseId);
            }
            break;
        }
        case 9: {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }
        default: {
            cout << choice << " is not a valid option.\n" << endl;
            break;
        }
        }
    }

    return 0;
}

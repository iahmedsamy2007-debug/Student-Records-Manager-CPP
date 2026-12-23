#include <iostream>
#include <string>

using namespace std;

const int MAX = 100;

int readInt(string msg);
double readGrade(string msg);
bool checkId(int ids[], int count, int id);
char getLetter(double avg);
string makeLower(string s);

void addStudent(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int &count);
void showAll(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count);
void searchStudent(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count);
void showStats(string names[], double grades[][3], double avg[], bool pass[], int count);
void sortStudents(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count);

int main() {
    // Parallel arrays to store synchronized student records
    int ids[MAX];
    string names[MAX];
    double grades[MAX][3];
    double avg[MAX];
    char letter[MAX];
    bool pass[MAX];

    int count = 0;
    int choice;

    do {
        cout << "\n--- Student Records Manager ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Class Statistics\n";
        cout << "5. Sort Students by Average\n";
        cout << "0. Exit\n";

        choice = readInt("Enter choice: ");

        if (choice == 1) {
            addStudent(ids, names, grades, avg, letter, pass, count);
        } else if (choice == 2) {
            showAll(ids, names, grades, avg, letter, pass, count);
        } else if (choice == 3) {
            searchStudent(ids, names, grades, avg, letter, pass, count);
        } else if (choice == 4) {
            showStats(names, grades, avg, pass, count);
        } else if (choice == 5) {
            sortStudents(ids, names, grades, avg, letter, pass, count);
            showAll(ids, names, grades, avg, letter, pass, count);
        } else if (choice == 0) {
            cout << "Goodbye!\n";
        } else {
            cout << "Wrong choice, try again.\n";
        }
    } while (choice != 0);

    return 0;
}

// Validate integer input and clear buffer to prevent infinite loops
int readInt(string msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        } else {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input, enter a number.\n";
        }
    }
}

// Validate grade input within the range [0, 100]
double readGrade(string msg) {
    double g;
    while (true) {
        cout << msg;
        if (cin >> g) {
            cin.ignore(1000, '\n');
            if (g >= 0 && g <= 100) {
                return g;
            } else {
                cout << "Grade must be between 0 and 100.\n";
            }
        } else {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input, enter a number.\n";
        }
    }
}

bool checkId(int ids[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (ids[i] == id) {
            return true;
        }
    }
    return false;
}

char getLetter(double avg) {
    if (avg >= 85) return 'A';
    else if (avg >= 75) return 'B';
    else if (avg >= 65) return 'C';
    else if (avg >= 60) return 'D';
    else return 'F';
}

// Convert uppercase ASCII characters to lowercase for case-insensitive search
string makeLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

void addStudent(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int &count) {
    if (count >= MAX) {
        cout << "List is full!\n";
        return;
    }

    int id;
    while (true) {
        id = readInt("Enter Student ID: ");
        if (id <= 0) {
            cout << "ID must be positive.\n";
        } else if (checkId(ids, count, id)) {
            cout << "ID already exists!\n";
        } else {
            break;
        }
    }

    string name;
    while (true) {
        cout << "Enter Full Name: ";
        getline(cin, name);
        if (name == "") {
            cout << "Name cannot be empty.\n";
        } else {
            break;
        }
    }

    double sum = 0;
    for (int j = 0; j < 3; j++) {
        cout << "Subject " << j + 1 << " ";
        grades[count][j] = readGrade("grade: ");
        sum = sum + grades[count][j];
    }

    ids[count] = id;
    names[count] = name;
    avg[count] = sum / 3.0;
    letter[count] = getLetter(avg[count]);
    pass[count] = (avg[count] >= 60);

    count++;
    cout << "Student added!\n";
}

void showAll(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count) {
    if (count == 0) {
        cout << "No students found.\n";
        return;
    }

    cout << "\nID\tName\t\tSub1\tSub2\tSub3\tAvg\tGrade\tStatus\n";
    cout << "------------------------------------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        cout << ids[i] << "\t"
             << names[i] << "\t\t"
             << grades[i][0] << "\t"
             << grades[i][1] << "\t"
             << grades[i][2] << "\t"
             << avg[i] << "\t"
             << letter[i] << "\t";

        if (pass[i] == true) {
            cout << "Pass\n";
        } else {
            cout << "Fail\n";
        }
    }
}

// Search records by exact ID or case-insensitive partial name match
void searchStudent(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count) {
    if (count == 0) {
        cout << "No students found.\n";
        return;
    }

    cout << "1. Search by ID\n2. Search by Name\n";
    int type = readInt("Choose: ");
    bool found = false;

    if (type == 1) {
        int id = readInt("Enter ID: ");
        for (int i = 0; i < count; i++) {
            if (ids[i] == id) {
                cout << "ID: " << ids[i] << ", Name: " << names[i]
                     << ", Grades: " << grades[i][0] << " " << grades[i][1] << " " << grades[i][2]
                     << ", Avg: " << avg[i] << ", Grade: " << letter[i]
                     << ", Status: " << (pass[i] ? "Pass" : "Fail") << "\n";
                found = true;
                break;
            }
        }
    } else if (type == 2) {
        string text;
        cout << "Enter name: ";
        getline(cin, text);
        string smallText = makeLower(text);

        for (int i = 0; i < count; i++) {
            string smallName = makeLower(names[i]);
            if (smallName.find(smallText) != string::npos) {
                cout << "ID: " << ids[i] << ", Name: " << names[i]
                     << ", Grades: " << grades[i][0] << " " << grades[i][1] << " " << grades[i][2]
                     << ", Avg: " << avg[i] << ", Grade: " << letter[i]
                     << ", Status: " << (pass[i] ? "Pass" : "Fail") << "\n";
                found = true;
            }
        }
    } else {
        cout << "Wrong option.\n";
        return;
    }

    if (found == false) {
        cout << "Not Found\n";
    }
}

void showStats(string names[], double grades[][3], double avg[], bool pass[], int count) {
    if (count == 0) {
        cout << "No students found.\n";
        return;
    }

    int passCount = 0;
    int failCount = 0;
    int maxIdx = 0;
    int minIdx = 0;
    double s1 = 0, s2 = 0, s3 = 0;

    for (int i = 0; i < count; i++) {
        if (pass[i] == true) {
            passCount++;
        } else {
            failCount++;
        }

        if (avg[i] > avg[maxIdx]) {
            maxIdx = i;
        }
        if (avg[i] < avg[minIdx]) {
            minIdx = i;
        }

        s1 = s1 + grades[i][0];
        s2 = s2 + grades[i][1];
        s3 = s3 + grades[i][2];
    }

    double passPercent = (passCount * 100.0) / count;

    cout << "\n--- Class Statistics ---\n";
    cout << "Passed: " << passCount << " (" << passPercent << "%)\n";
    cout << "Failed: " << failCount << "\n";
    cout << "Highest Student: " << names[maxIdx] << " (" << avg[maxIdx] << ")\n";
    cout << "Lowest Student: " << names[minIdx] << " (" << avg[minIdx] << ")\n";
    cout << "Subject 1 Avg: " << s1 / count << "\n";
    cout << "Subject 2 Avg: " << s2 / count << "\n";
    cout << "Subject 3 Avg: " << s3 / count << "\n";
}

// Sort records descending by average using Bubble Sort across parallel arrays
void sortStudents(int ids[], string names[], double grades[][3], double avg[], char letter[], bool pass[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (avg[j] < avg[j + 1]) {
                double tAvg = avg[j];
                avg[j] = avg[j + 1];
                avg[j + 1] = tAvg;

                int tId = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = tId;

                string tName = names[j];
                names[j] = names[j + 1];
                names[j + 1] = tName;

                char tLetter = letter[j];
                letter[j] = letter[j + 1];
                letter[j + 1] = tLetter;

                bool tPass = pass[j];
                pass[j] = pass[j + 1];
                pass[j + 1] = tPass;

                for (int k = 0; k < 3; k++) {
                    double tGrade = grades[j][k];
                    grades[j][k] = grades[j + 1][k];
                    grades[j + 1][k] = tGrade;
                }
            }
        }
    }
    cout << "Sorted successfully!\n";
}
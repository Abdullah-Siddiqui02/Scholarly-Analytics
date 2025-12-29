/*
 * Project Name: Scholarly - Student Analytics Engine
 * Author: Abdullah Siddiqui
 * Description: A C++ system to manage student records with valid persistence and ASCII UI.
 */

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

// ==========================================
// 0. VISUAL HELPERS
// ==========================================

void printLine(int width) {
    cout << "   +" << string(width, '-') << "+" << endl;
}

void printHeader(string title) {
    cout << "\n";
    printLine(40);
    cout << "   | " << left << setw(38) << title << " |" << endl;
    printLine(40);
}

// ==========================================
// 1. ABSTRACT BASE CLASS & DERIVED CLASSES
// ==========================================

class Student {
protected:
    int id;
    string name;
    string type; 
    vector<int> marks;
    float gpa;

public:
    Student(int id, string name, string type) : id(id), name(name), type(type), gpa(0.0) {}
    virtual ~Student() {}

    virtual void calculateGPA() = 0;

    void setMarks(const vector<int>& m) {
        marks = m;
        calculateGPA();
    }

    int getId() const { return id; }
    string getName() const { return name; }
    float getGPA() const { return gpa; }
    string getType() const { return type; }

    virtual string serialize() const {
        stringstream ss;
        ss << id << "|" << name << "|" << type << "|" << gpa << "|";
        for (size_t i = 0; i < marks.size(); i++) {
            ss << marks[i] << (i == marks.size() - 1 ? "" : ",");
        }
        return ss.str();
    }

    virtual void display() const {
        cout << "   | " << left << setw(5) << id 
             << " | " << setw(15) << name 
             << " | " << setw(5) << type 
             << " | " << setw(5) << fixed << setprecision(2) << gpa 
             << " |" << endl;
    }
};

class EngineeringStudent : public Student {
public:
    EngineeringStudent(int id, string name) : Student(id, name, "ENG") {}
    void calculateGPA() override {
        if (marks.empty()) { gpa = 0; return; }
        int sum = 0;
        for (int m : marks) sum += m;
        gpa = (static_cast<float>(sum) / marks.size()) / 9.5; 
    }
};

class ArtsStudent : public Student {
public:
    ArtsStudent(int id, string name) : Student(id, name, "ART") {}
    void calculateGPA() override {
        if (marks.empty()) { gpa = 0; return; }
        int sum = 0;
        for (int m : marks) sum += m;
        gpa = (static_cast<float>(sum) / marks.size()) / 9.0;
    }
};

// ==========================================
// 2. ANALYTICS & DATABASE
// ==========================================

class Analytics {
public:
    static void showTopper(const vector<Student*>& students) {
        if (students.empty()) return;
        Student* top = students[0];
        for (auto* s : students) {
            if (s->getGPA() > top->getGPA()) top = s;
        }
        cout << "   | " << left << setw(20) << "Class Topper" << ": " << top->getName() << " (" << top->getGPA() << ")" << setw(5) << " |" << endl;
    }

    static void showAverage(const vector<Student*>& students) {
        if (students.empty()) return;
        float total = 0;
        for (auto* s : students) total += s->getGPA();
        cout << "   | " << left << setw(20) << "Class Average GPA" << ": " << fixed << setprecision(2) << (total / students.size()) << setw(14) << " |" << endl;
    }

    static void showDistribution(const vector<Student*>& students) {
        int eng = 0, art = 0;
        for(auto* s : students) {
            if(s->getType() == "ENG") eng++;
            else art++;
        }
        cout << "   | " << left << setw(20) << "Stream Count" << ": Eng (" << eng << "), Arts (" << art << ")" << setw(6) << " |" << endl;
    }
};

class Database {
private:
    string filename = "students_db.txt";
    vector<string> split(const string &s, char delimiter) {
        vector<string> tokens;
        string token;
        istringstream tokenStream(s);
        while (getline(tokenStream, token, delimiter)) tokens.push_back(token);
        return tokens;
    }

public:
    void save(const vector<Student*>& students) {
        ofstream file(filename);
        if (!file) return;
        for (auto* s : students) file << s->serialize() << endl;
        file.close();
        cout << "\n   [System] >> Data saved successfully to " << filename << endl;
    }

    void load(vector<Student*>& students) {
        ifstream file(filename);
        if (!file) {
            cout << "\n   [System] >> No previous data found. Starting fresh." << endl;
            return;
        }
        string line;
        int count = 0;
        while (getline(file, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, '|');
            if (parts.size() < 5) continue;
            int id = stoi(parts[0]);
            string name = parts[1];
            Student* s = (parts[2] == "ENG") ? (Student*)new EngineeringStudent(id, name) : (Student*)new ArtsStudent(id, name);
            if (s) {
                vector<string> strMarks = split(parts[4], ',');
                vector<int> marks;
                for (const string& m : strMarks) if(!m.empty()) marks.push_back(stoi(m));
                s->setMarks(marks);
                students.push_back(s);
                count++;
            }
        }
        file.close();
        if(count > 0) cout << "\n   [System] >> " << count << " records loaded successfully." << endl;
        else cout << "\n   [System] >> No previous data found. Starting fresh." << endl;
    }
};

// ==========================================
// 3. MAIN APPLICATION
// ==========================================

int main() {
    vector<Student*> students;
    Database db;
    
    db.load(students);

    while (true) {
        cout << "\n";
        printLine(40);
        cout << "   | " << left << setw(38) << "SCHOLARLY: MAIN MENU" << " |" << endl;
        printLine(40);
        cout << "   | 1. Add New Student                     |" << endl;
        cout << "   | 2. View All Records                    |" << endl;
        cout << "   | 3. View Analytics Report               |" << endl;
        cout << "   | 4. Save & Exit                         |" << endl;
        printLine(40);
        cout << "   Select Option: ";
        
        int choice;
        if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        if (choice == 1) {
            printHeader("ADD NEW STUDENT");
            int id, type, n;
            string name;
            cout << "   Enter ID   : "; cin >> id;
            cout << "   Enter Name : "; cin.ignore(); getline(cin, name);
            cout << "   Stream (1-Eng, 2-Arts): "; cin >> type;
            
            Student* s = (type == 1) ? (Student*)new EngineeringStudent(id, name) : (Student*)new ArtsStudent(id, name);

            cout << "   Num Subjects: "; cin >> n;
            vector<int> marks;
            cout << "   Enter " << n << " marks: ";
            for(int i=0; i<n; i++) { int m; cin >> m; marks.push_back(m); }
            s->setMarks(marks);
            students.push_back(s);
            cout << "   [Success] >> Student added successfully.\n";

        } else if (choice == 2) {
            printHeader("ALL STUDENT RECORDS");
            if (students.empty()) {
                cout << "   | No records found.                      |" << endl;
                printLine(40);
            } else {
                cout << "   | " << left << setw(5) << "ID" << " | " << setw(15) << "Name" << " | " << setw(5) << "Strm" << " | " << setw(5) << "GPA" << " |" << endl;
                printLine(40);
                for (auto* s : students) s->display();
                printLine(40);
            }

        } else if (choice == 3) {
            printHeader("ANALYTICS REPORT");
            if (students.empty()) {
                 cout << "   | No data for analysis.                  |" << endl;
            } else {
                Analytics::showDistribution(students);
                Analytics::showAverage(students);
                Analytics::showTopper(students);
            }
            printLine(40);

        } else if (choice == 4) {
            db.save(students);
            for (auto* s : students) delete s;
            cout << "   [System] >> Goodbye!\n\n";
            break;
        }
    }
    return 0;
}
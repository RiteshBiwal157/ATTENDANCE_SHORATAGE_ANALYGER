
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

struct AttendanceRecord {
    string subject;
    int classesHeld;
    int classesAttended;
};

class Student {
public:
    string rollNo, name;
    bool medicalCertificate, sportsRepresentation;
    AttendanceRecord records[20];
    int recordCount;

    Student() {
        recordCount = 0;
    }

    Student(string roll, string studentName, bool medical, bool sports) {
        rollNo = roll;
        name = studentName;
        medicalCertificate = medical;
        sportsRepresentation = sports;
        recordCount = 0;
    }

    void addRecord(AttendanceRecord record) {
        if (recordCount < 20) {
            records[recordCount] = record;
            recordCount++;
        }
    }

    double overallPercentage() {
        int held = 0, attended = 0;

        for (int i = 0; i < recordCount; i++) {
            held += records[i].classesHeld;
            attended += records[i].classesAttended;
        }

        if (held == 0)
            return 0;

        return (attended * 100.0) / held;
    }

    bool hasShortage() {
        if (overallPercentage() < 75)
            return true;

        for (int i = 0; i < recordCount; i++) {
            double p = (records[i].classesAttended * 100.0)
                       / records[i].classesHeld;

            if (p < 75)
                return true;
        }

        return false;
    }

    bool eligibleForCondonation() {
        return medicalCertificate || sportsRepresentation;
    }
};

class AttendanceAnalyzer {
private:
    Student students[100];
    int studentCount;

    string trim(string s) {
        int start = s.find_first_not_of(" \t\r\n");

        if (start == string::npos)
            return "";

        int end = s.find_last_not_of(" \t\r\n");

        return s.substr(start, end - start + 1);
    }

    bool readFlag(string s, bool &flag) {
        for (int i = 0; i < s.length(); i++) {
            if (s[i] >= 'a' && s[i] <= 'z')
                s[i] = s[i] - 32;
        }

        if (s == "Y" || s == "YES" || s == "1") {
            flag = true;
            return true;
        }

        if (s == "N" || s == "NO" || s == "0") {
            flag = false;
            return true;
        }

        return false;
    }

    Student* findStudent(string roll) {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].rollNo == roll)
                return &students[i];
        }

        return NULL;
    }

    bool processLine(string line) {
        stringstream ss(line);
        string fields[7], field;
        int count = 0;

        while (getline(ss, field, '|')) {
            if (count >= 7)
                return false;

            fields[count] = trim(field);
            count++;
        }

        if (count != 7)
            return false;

        string roll = fields[0];
        string name = fields[1];
        string subject = fields[2];

        if (roll == "" || name == "" || subject == "")
            return false;

        int held, attended;
        char extra;

        stringstream s1(fields[3]);
        stringstream s2(fields[4]);

        if (!(s1 >> held) || (s1 >> extra))
            return false;

        if (!(s2 >> attended) || (s2 >> extra))
            return false;

        if (held <= 0 || attended < 0 || attended > held)
            return false;

        bool medical, sports;

        if (!readFlag(fields[5], medical))
            return false;

        if (!readFlag(fields[6], sports))
            return false;

        Student *student = findStudent(roll);

        if (student == NULL) {
            if (studentCount >= 100)
                return false;

            students[studentCount] = Student(roll, name, medical, sports);
            student = &students[studentCount];
            studentCount++;
        }
        else {
            if (student->name != name ||
                student->medicalCertificate != medical ||
                student->sportsRepresentation != sports)
                return false;
        }

        if (student->recordCount >= 20)
            return false;

        AttendanceRecord record;
        record.subject = subject;
        record.classesHeld = held;
        record.classesAttended = attended;

        student->addRecord(record);

        return true;
    }

public:

    AttendanceAnalyzer() {
        studentCount = 0;
    }

    void loadFile(string fileName) {
        ifstream input(fileName);

        if (!input) {
            cout << "Cannot open input file!" << endl;
            return;
        }

        string line;
        int valid = 0, invalid = 0, lineNo = 0;

        while (getline(input, line)) {
            lineNo++;

            if (trim(line) == "")
                continue;

            if (processLine(line)) {
                valid++;
            }
            else {
                invalid++;
                cout << "Invalid line " << lineNo
                     << " skipped." << endl;
            }
        }

        input.close();

        cout << "\nValid lines: " << valid;
        cout << "\nInvalid lines: " << invalid << endl;
    }

    void displayReport() {
        cout << "\n===== ATTENDANCE REPORT =====\n";
        cout << fixed << setprecision(2);

        for (int i = 0; i < studentCount; i++) {
            Student &s = students[i];

            cout << "\nRoll No: " << s.rollNo;
            cout << "\nName: " << s.name << endl;

            for (int j = 0; j < s.recordCount; j++) {
                AttendanceRecord r = s.records[j];

                double p = (r.classesAttended * 100.0)
                           / r.classesHeld;

                cout << "\nSubject: " << r.subject;
                cout << "\nHeld: " << r.classesHeld;
                cout << "\nAttended: " << r.classesAttended;
                cout << "\nPercentage: " << p << "%";

                if (p < 75)
                    cout << " SHORTAGE";
                else
                    cout << " OK";

                cout << endl;
            }

            double overall = s.overallPercentage();

            cout << "Overall Attendance: " << overall << "%";

            if (s.hasShortage()) {
                cout << "\nCondonation: ";

                if (s.eligibleForCondonation())
                    cout << "ELIGIBLE";
                else
                    cout << "NOT ELIGIBLE";
            }
            else {
                cout << "\nCondonation: Not Required";
            }

            cout << "\n-----------------------------\n";
        }
    }

    void writeShortageFile(string fileName) {
        ofstream output(fileName);

        if (!output) {
            cout << "Cannot create output file!" << endl;
            return;
        }

        output << "ATTENDANCE SHORTAGE REPORT\n";
        output << "==========================\n";
        output << fixed << setprecision(2);

        bool found = false;

        for (int i = 0; i < studentCount; i++) {
            Student &s = students[i];

            if (!s.hasShortage())
                continue;

            found = true;

            output << "\nRoll No: " << s.rollNo;
            output << "\nName: " << s.name;

            for (int j = 0; j < s.recordCount; j++) {
                AttendanceRecord r = s.records[j];

                double p = (r.classesAttended * 100.0)
                           / r.classesHeld;

                if (p < 75) {
                    output << "\nSubject: " << r.subject;
                    output << "\nAttendance: " << p << "%";
                }
            }

            output << "\nOverall: " << s.overallPercentage() << "%";

            if (s.eligibleForCondonation())
                output << "\nCondonation: ELIGIBLE\n";
            else
                output << "\nCondonation: NOT ELIGIBLE\n";
        }

        if (!found)
            output << "\nNo attendance shortage found.";

        output.close();

        cout << "\nShortage report saved successfully!";
    }
};

int main() {
    AttendanceAnalyzer analyzer;

    string inputFile = "attendance.txt";
    string outputFile = "shortage_report.txt";

    cout << "===== ATTENDANCE SHORTAGE & ";
    cout << "CONDONATION ANALYZER =====\n";

    cout << "\nReading attendance file...\n";

    analyzer.loadFile(inputFile);
    analyzer.displayReport();
    analyzer.writeShortageFile(outputFile);

    cout << "\n\nProgram completed successfully!";

    return 0;
}

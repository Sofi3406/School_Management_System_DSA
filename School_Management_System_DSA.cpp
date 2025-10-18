#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;
void setConsoleColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

struct Course {
    string name;
    int creditHour;
    int totalMarks;
    string grade;
    float gradePoints;
    int semester; 
};

struct Student {
    int id;
    string name;
    string fatherName;
    string gender;
    string department;
    int currentYear;
    int currentSemester;
    vector<Course> courses;
    float GPA;
    float CGPA;
    int totalSemesters;
    float totalGradePoints;
    int totalCreditHours;
    Student* next;
};

struct Teacher {
    int id;
    string name;
    string subject;
    vector<string> coursesTaught;
};

Student* head = NULL;
vector<Teacher> teacherArray;

void readStudentsFromFile() {
    ifstream inFile("students.txt");
    if (inFile.is_open()) {
        while (true) {
            Student* newStudent = new Student;
            if (!(inFile >> newStudent->id)) break; 
            inFile.ignore();
            getline(inFile, newStudent->name);
            getline(inFile, newStudent->fatherName);
            getline(inFile, newStudent->gender);
            getline(inFile, newStudent->department);
            inFile >> newStudent->currentYear;
            inFile >> newStudent->currentSemester;
            inFile >> newStudent->totalSemesters;
            inFile >> newStudent->GPA;
            inFile >> newStudent->CGPA;
            inFile >> newStudent->totalGradePoints;
            inFile >> newStudent->totalCreditHours;
            inFile.ignore();

            for (int i = 0; i < newStudent->totalSemesters; i++) {
                int numCourses;
                inFile >> numCourses; 
                inFile.ignore();
                for (int j = 0; j < numCourses; j++) {
                    Course newCourse;
                    getline(inFile, newCourse.name);
                    inFile >> newCourse.totalMarks;
                    inFile.ignore();
                    getline(inFile, newCourse.grade);
                    newCourse.semester = i + 1; 
                    inFile >> newCourse.creditHour; 
                    newStudent->courses.push_back(newCourse);
                }
            }

            newStudent->next = head;
            head = newStudent;
        }
        inFile.close();
    } else {
        cout << "Unable to open file to read student data\n";
    }
}

bool isDuplicateStudentID(int id) {
    Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

bool isDuplicateTeacherID(int id) {
    for (const Teacher& teacher : teacherArray) {
        if (teacher.id == id) {
            return true;
        }
    }
    return false;
}

void writeStudentToFile(Student* student) {
    ofstream outFile("students.txt", ios::app);
    if (outFile.is_open()) {
        outFile << "Student ID: " << student->id << "\n";
        outFile << "Name: " << student->name << "\n";
        outFile << "Father's Name: " << student->fatherName << "\n";
        outFile << "Gender: " << student->gender << "\n";
        outFile << "Department: " << student->department << "\n";
        outFile << "Current Year: " << student->currentYear << "\n";
        outFile << "Current Semester: " << student->currentSemester << "\n";
        outFile << "Total Semesters: " << student->totalSemesters << "\n";
        outFile << "GPA: " << student->GPA << "\n";
        outFile << "CGPA: " << student->CGPA << "\n";
        outFile << "Total Grade Points: " << student->totalGradePoints << "\n";
        outFile << "Total Credit Hours: " << student->totalCreditHours << "\n";
        for (int semester = 1; semester <= student->totalSemesters; semester++) {
            int numCourses = 0;
            for (const Course& course : student->courses) {
                if (course.semester == semester) {
                    numCourses++;
                }
            }
            outFile << "Courses for Semester " << semester << ": " << numCourses << "\n"; 
            for (const Course& course : student->courses) {
                if (course.semester == semester) {
                    outFile << "  Course Name: " << course.name << "\n";
                    outFile << "  Total Marks: " << course.totalMarks << "\n";
                    outFile << "  Grade: " << course.grade << "\n";
                    outFile << "  Credit Hour: " << course.creditHour << "\n"; 
                }
            }
        }
        outFile << "\n"; 
        outFile.close();
    } else {
        cout << "Unable to open file to write student data\n";
    }
}

void writeTeacherToFile(const Teacher& teacher) {
    ofstream outFile("teachers.txt", ios::app);
    if (outFile.is_open()) {
        outFile << teacher.id << "\n";
        outFile << teacher.name << "\n";
        outFile << teacher.subject << "\n";
        outFile.close();
    } else {
        cout << "Unable to open file to write teacher data\n";
    }
}

void addStudent() {
	setConsoleColor(10);
    int id;
    string name, fatherName, gender;
    cout << "Enter Student ID: ";
    cin >> id;
    if (isDuplicateStudentID(id)) {
        cout << "Duplicated ID number is not allowed.\n";
        return;
    }

    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Father's Name: ";
    getline(cin, fatherName);
    cout << "Enter Gender: ";
    getline(cin, gender);

    Student* newStudent = new Student;
    newStudent->id = id;
    newStudent->name = name;
    newStudent->fatherName = fatherName;
    newStudent->gender = gender;

    cout << "Enter Department: ";
    getline(cin, newStudent->department);
    cout << "Enter Current Year: ";
    cin >> newStudent->currentYear;
    cout << "Enter Current Semester: ";
    cin >> newStudent->currentSemester;
    cout << "How many semesters have you completed? ";
    cin >> newStudent->totalSemesters;

    newStudent->GPA = 0.0;
    newStudent->CGPA = 0.0;
    newStudent->totalGradePoints = 0.0;
    newStudent->totalCreditHours = 0;
    newStudent->next = NULL;

    for (int semester = 1; semester <= newStudent->totalSemesters; semester++) {
        int numCourses;
        cout << "\nEnter the number of courses for semester " << semester << ": ";
        cin >> numCourses;

        for (int i = 0; i < numCourses; i++) {
            Course newCourse;
            cout << "Enter Course #" << i + 1 << " name: ";
            cin.ignore();
            getline(cin, newCourse.name);
            cout << "Enter Course #" << i + 1 << " total marks: ";
            cin >> newCourse.totalMarks;
            cout << "Enter Course #" << i + 1 << " credit hours: ";
            cin >> newCourse.creditHour; 
            if (newCourse.totalMarks >= 90) newCourse.grade = "A+";
            else if (newCourse.totalMarks >= 85) newCourse.grade = "A";
            else if (newCourse.totalMarks >= 80) newCourse.grade = "A-";
            else if (newCourse.totalMarks >= 75) newCourse.grade = "B+";
            else if (newCourse.totalMarks >= 70) newCourse.grade = "B";
            else if (newCourse.totalMarks >= 65) newCourse.grade = "B-";
            else if (newCourse.totalMarks >= 60) newCourse.grade = "C+";
            else if (newCourse.totalMarks >= 55) newCourse.grade = "C";
            else if (newCourse.totalMarks >= 44) newCourse.grade = "C-";
            else if (newCourse.totalMarks >= 40) newCourse.grade = "D";
            else newCourse.grade = "F";

            newCourse.semester = semester; 
            if (newCourse.grade == "A+") newCourse.gradePoints = 4.0;
            else if (newCourse.grade == "A") newCourse.gradePoints = 4.0;
            else if (newCourse.grade == "A-") newCourse.gradePoints = 3.75;
            else if (newCourse.grade == "B+") newCourse.gradePoints = 3.5;
            else if (newCourse.grade == "B") newCourse.gradePoints = 3.0;
            else if (newCourse.grade == "B-") newCourse.gradePoints = 2.75;
            else if (newCourse.grade == "C+") newCourse.gradePoints = 2.5;
            else if (newCourse.grade == "C") newCourse.gradePoints = 2.0;
            else if (newCourse.grade == "C-") newCourse.gradePoints = 1.75;
            else if (newCourse.grade == "D") newCourse.gradePoints = 1.0;
            else newCourse.gradePoints = 0.0;

            newStudent->courses.push_back(newCourse);
            newStudent->totalGradePoints += newCourse.gradePoints * newCourse.creditHour;
            newStudent->totalCreditHours += newCourse.creditHour;
        }
    }
    if (newStudent->totalCreditHours > 0) {
        newStudent->GPA = newStudent->totalGradePoints / newStudent->totalCreditHours;
        newStudent->CGPA = newStudent->totalGradePoints / newStudent->totalCreditHours; 
    }

    if (head == NULL) {
        head = newStudent;
    } else {
        Student* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newStudent;
    }

   
    writeStudentToFile(newStudent);

    cout << "Student added successfully!\n";
}

void addTeacher() {
	setConsoleColor(8);
    int id;
    string name, subject;
    cout << "Enter Teacher ID: ";
    cin >> id;
    if (isDuplicateTeacherID(id)) {
        cout << "Duplicated ID number is not allowed.\n";
        return;
    }

    cout << "Enter Teacher Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter course: ";
    getline(cin, subject);

    Teacher newTeacher;
    newTeacher.id = id;
    newTeacher.name = name;
    newTeacher.subject = subject;

    teacherArray.push_back(newTeacher);

    
    writeTeacherToFile(newTeacher);

    cout << "Teacher added successfully!\n";
}

void searchStudent() {
	setConsoleColor(5);
    int id;
    cout << "Enter Student ID to search: ";
    cin >> id;
    Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Student Found: \n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Father's Name: " << temp->fatherName << endl;
            cout << "Gender: " << temp->gender << endl;
            cout << "Department: " << temp->department << endl;
            cout << "Current Year: " << temp->currentYear << endl;
            cout << "Current Semester: " << temp->currentSemester << endl;
            cout << "Total Semesters: " << temp->totalSemesters << endl;
            cout << "GPA: " << temp->GPA << endl;
            cout << "CGPA: " << temp->CGPA << endl;
            cout << "Total Grade Points: " << temp->totalGradePoints << endl;
            cout << "Total Credit Hours: " << temp->totalCreditHours << endl;
            cout << "Courses: \n";

            for (const Course& course : temp->courses) {
                cout << "  Course Name: " << course.name << "\n";
                cout << "  Total Marks: " << course.totalMarks << "\n";
                cout << "  Grade: " << course.grade << "\n";
                cout << "  Credit Hour: " << course.creditHour << "\n";
            }
            return; 
        }
        temp = temp->next; 
    }

    cout << "Student not found in memory. Checking the file...\n";
    ifstream inFile("student_data.txt");
    if (inFile.is_open()) {
        string line;
        bool found = false;
        while (getline(inFile, line)) {
            if (line.find("StudentID: ") == 0) {
                string idStr = line.substr(12); 
                try {
                    int studentID = stoi(idStr); 
                    if (studentID == id) {
                        found = true; 
                        cout << "Student Found in file: \n";
                        cout << line << endl; 
                        getline(inFile, line); cout << line << endl;
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl;
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        getline(inFile, line); cout << line << endl; 
                        cout << "Courses: \n";
                        while (getline(inFile, line)) {
                            if (line.empty()) break; 
                            cout << line << endl; 
                        }
                        break; 
                    }
                } catch (const std::invalid_argument&) {
                    cout << "Invalid student ID format in file.\n";
                    continue;
                }
            }
        }
        if (!found) {
            cout << "Student not found in file!\n";
        }
        inFile.close();
    } else {
        cout << "Unable to open file to search student data\n";
    }
}

void searchTeacher() {
	setConsoleColor(1);
    int id;
    cout << "Enter Teacher ID to search: ";
    cin >> id;
    for (const Teacher& teacher : teacherArray) {
        if (teacher.id == id) {
            cout << "Teacher Found: \n";
            cout << "ID: " << teacher.id << ", Name: " << teacher.name << endl;
            cout << "Subject: " << teacher.subject << endl;
            return;
        }
    }
    cout << "Teacher not found.\n";
}

void displayAllStudents() {
    Student* temp = head;
    setConsoleColor(3);

    while (temp != NULL) {
        cout << "ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Father's Name: " << temp->fatherName << endl;
        cout << "Gender: " << temp->gender << endl;
        cout << "Department: " << temp->department << endl;
        cout << "CGPA: " << temp->CGPA << endl;
        cout << string(50, '-') << endl;
        for (int semester = 1; semester <= temp->totalSemesters; semester++) {
            cout << "Semester " << semester << ":\n";
            cout << left << setw(30) << "Course Name"
                 << setw(10) << "Grade"
                 << setw(10) << "Credit Hour" << endl;

            cout << string(60, '-') << endl;

            float semesterGPA = 0;
            int semesterCreditHours = 0;
            for (const Course& course : temp->courses) {
                if (course.semester == semester) {
                    cout << left << setw(30) << course.name
                         << setw(10) << course.grade
                         << setw(10) << course.creditHour << endl;
                    semesterGPA += course.gradePoints * course.creditHour;
                    semesterCreditHours += course.creditHour;
                }
            }
            if (semesterCreditHours > 0) {
                float GPA = semesterGPA / semesterCreditHours;
                cout << string(60, '-') << endl;
                cout << "GPA for Semester " << semester << ": " << GPA << endl;
            } else {
                cout << "No courses for this semester.\n";
            }

            cout << string(60, '-') << endl;
        }

        cout << string(100, '-') << endl; 
        temp = temp->next;
    }
}

void displayAllTeachers() {
	setConsoleColor(2);
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(20) << "Subject" << endl;

    cout << string(50, '-') << endl;

    for (const Teacher& teacher : teacherArray) {
        cout << left << setw(10) << teacher.id
             << setw(20) << teacher.name
             << setw(20) << teacher.subject << endl;
    }

    cout << string(50, '-') << endl;
}

void deleteStudent() {
	setConsoleColor(9);
    int id;
    cout << "Enter Student ID to delete: ";
    cin >> id;
    Student* temp = head;
    Student* prev = NULL;
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        cout << "Student not found.\n";
        return;
    }
    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }
    delete temp;
    cout << "Student deleted successfully!\n";
}

void deleteTeacher() {
	setConsoleColor(8);
    int id;
    cout << "Enter Teacher ID to delete: ";
    cin >> id;
    for (auto it = teacherArray.begin(); it != teacherArray.end(); ++it) {
        if (it->id == id) {
            teacherArray.erase(it);
            cout << "Teacher deleted successfully!\n";
            return;
        }
    }
    cout << "Teacher not found.\n";
}

void updateStudent() {
	setConsoleColor(7);
    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Updating details for Student ID: " << id << endl;
            cout << "Enter new name (leave blank for no change): ";
            cin.ignore();
            string newName;
            getline(cin, newName);
            if (!newName.empty()) temp->name = newName;

            cout << "Enter new father's name (leave blank for no change): ";
            string newFatherName;
            getline(cin, newFatherName);
            if (!newFatherName.empty()) temp->fatherName = newFatherName;

            cout << "Enter new gender (leave blank for no change): ";
            string newGender;
            getline(cin, newGender);
            if (!newGender.empty()) temp->gender = newGender;

            cout << "Enter new department (leave blank for no change): ";
            string newDepartment;
            getline(cin, newDepartment);
    if (!newDepartment.empty()) temp->department = newDepartment;

            cout << "Enter new current year (enter 0 for no change): ";
            int newYear;
            cin >> newYear;
            if (newYear != 0) temp->currentYear = newYear;

            cout << "Enter new current semester (enter 0 for no change): ";
            int newSemester;
            cin >> newSemester;
            if (newSemester != 0) temp->currentSemester = newSemester;

            cout << "Updating courses...\n";
            temp->courses.clear(); 
            cout << "How many semesters to enter? ";
            int numSemesters;
            cin >> numSemesters;

            for (int semester = 1; semester <= numSemesters; semester++) {
                cout << "How many courses for semester " << semester << "? ";
                int numCourses;
                cin >> numCourses;

                for (int i = 0; i < numCourses; i++) {
                    Course newCourse;
                    cout << "Enter Course #" << i + 1 << " name: ";
                    cin.ignore();
                    getline(cin, newCourse.name);
                    cout << "Enter Course #" << i + 1 << " total marks: ";
                    cin >> newCourse.totalMarks;
                    cout << "Enter Course #" << i + 1 << " credit hours: ";
                    cin >> newCourse.creditHour; 
                    if (newCourse.totalMarks >= 90) newCourse.grade = "A+";
                    else if (newCourse.totalMarks >= 85) newCourse.grade = "A";
                    else if (newCourse.totalMarks >= 80) newCourse.grade = "A-";
                    else if (newCourse.totalMarks >= 75) newCourse.grade = "B+";
                    else if (newCourse.totalMarks >= 70) newCourse.grade = "B";
                    else if (newCourse.totalMarks >= 65) newCourse.grade = "B-";
                    else if (newCourse.totalMarks >= 60) newCourse.grade = "C+";
                    else if (newCourse.totalMarks >= 55) newCourse.grade = "C";
                    else if (newCourse.totalMarks >= 44) newCourse.grade = "C-";
                    else if (newCourse.totalMarks >= 40) newCourse.grade = "D";
                    else newCourse.grade = "F";

                    newCourse.semester = semester; 
                    if (newCourse.grade == "A+") newCourse.gradePoints = 4.0;
                    else if (newCourse.grade == "A") newCourse.gradePoints = 4.0;
                    else if (newCourse.grade == "A-") newCourse.gradePoints = 3.75;
                    else if (newCourse.grade == "B+") newCourse.gradePoints = 3.5;
                    else if (newCourse.grade == "B") newCourse.gradePoints = 3.0;
                    else if (newCourse.grade == "B-") newCourse.gradePoints = 2.75;
                    else if (newCourse.grade == "C+") newCourse.gradePoints = 2.5;
                    else if (newCourse.grade == "C") newCourse.gradePoints = 2.0;
                    else if (newCourse.grade == "C-") newCourse.gradePoints = 1.75;
                    else if (newCourse.grade == "D") newCourse.gradePoints = 1.0;
                    else newCourse.gradePoints = 0.0;

                    temp->courses.push_back(newCourse);
                    temp->totalGradePoints += newCourse.gradePoints * newCourse.creditHour;
                    temp->totalCreditHours += newCourse.creditHour;
                }
            }
            if (temp->totalCreditHours > 0) {
                temp->GPA = temp->totalGradePoints / temp->totalCreditHours;
                temp->CGPA = temp->totalGradePoints / temp->totalCreditHours; 
            }
            ofstream outFile("students.txt", ios::trunc);
            if (outFile.is_open()) {
                Student* ptr = head;
                while (ptr != NULL) {
                    writeStudentToFile(ptr);
                    ptr = ptr->next;
                }
                outFile.close();
            }

            cout << "Student updated successfully!\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Student not found.\n";
}

void menu() {
	setConsoleColor(3);
    int choice;
    do {
        cout << "\nTHIS IS THE MENU:\n";
        cout << "1. Add Student\n";
        cout << "2. Add Teacher\n";
        cout << "3. Search Student\n";
        cout << "4. Search Teacher\n";
        cout << "5. Display All Students\n";
        cout << "6. Display All Teachers\n";
        cout << "7. Delete Student\n";
        cout << "8. Delete Teacher\n";
        cout << "9. Update Student\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: addTeacher(); break;
            case 3: searchStudent(); break;
            case 4: searchTeacher(); break;
            case 5: displayAllStudents(); break;
            case 6: displayAllTeachers(); break;
            case 7: deleteStudent(); break;
            case 8: deleteTeacher(); break;
            case 9: updateStudent(); break;
            case 10: break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 10);
}

int main() {
    readStudentsFromFile();
    menu();
    return 0;
}


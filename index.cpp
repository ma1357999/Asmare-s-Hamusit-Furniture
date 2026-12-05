#include <iostream>
#include <string>
using namespace std;

struct Date { int day, month, year; };
struct Student {
    int id;
    string name;
    Date dob;          // nested structure
    double gpa;
};

void display(const Student& s) {
    cout << s.id << " " << s.name << " born "
         << s.dob.day << "/" << s.dob.month << "/" << s.dob.year
         << " GPA=" << s.gpa << endl;
}
void changeByValue(Student s) { s.gpa = 4.0; }         // works on a copy
void changeByRef(Student& s, double g) { s.gpa = g; }  // works on original
Student createStudent(int id, string n, Date d, double g) {
    Student s = {id, n, d, g};
    return s;                                          // returned by value
}
Student better(const Student& a, const Student& b) {
    return (a.gpa >= b.gpa) ? a : b;
}

int main() {
    Date d = {12, 5, 2003};
    Student s1 = createStudent(101, "Abebe", d, 3.2);
    Student s2 = s1;                // member-wise copy
    s2.id = 102;
    s2.name = "Sara";
    s2.dob.year = 2004;
    s2.gpa = 3.6;

    cout << "--- Operations ---" << endl;
    display(s1);
    display(s2);

    cout << "--- Pass by value ---" << endl;
    changeByValue(s1);
    cout << "s1 GPA still " << s1.gpa << endl;

    cout << "--- Pass by reference ---" << endl;
    changeByRef(s1, 3.8);
    cout << "s1 GPA now " << s1.gpa << endl;

    cout << "--- Returning a structure ---" << endl;
    Student top = better(s1, s2);
    cout << "Top student: " << top.name << endl;

    Student cls[3] = {s1, s2, top};   // array
    double sum = 0;
    for (int i = 0; i < 3; i++) sum += cls[i].gpa;
    cout << "Average GPA: " << sum / 3 << endl;
    return 0;
}

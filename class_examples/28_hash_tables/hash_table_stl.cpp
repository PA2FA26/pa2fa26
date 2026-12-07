/*
 * Name        : hash_table_stl.cpp
 * Author      : Luke Sathrum
 * Description : Working with Hash Tables
 */
#include <unordered_map>
#include <iostream>
#include <string>
using std::cout;
using std::endl;
using std::string;
using std::size_t;
using std::unordered_map;
using std::ostream;

/*
  Student Record Class to define a simple Student Structure Object
*/
class StudentRecord {
 public:
  // Constructor, sets up id and name
  StudentRecord(size_t id = 0, string name = "noname")
      : id_(id),
        name_(name) {
  }
  // Accessor for Student ID
  size_t id() {
    return id_;
  }
  // Accessor for Name
  string name() {
    return name_;
  }
  // Overloaded << to output a student record
  friend ostream& operator<<(ostream& outs, const StudentRecord& sr) {
    outs << sr.id_ << ": " << sr.name_;
    return outs;
  }

 private:
  size_t id_;
  string name_;
};

int main() {
  // Create the Hash Table
  unordered_map<int, StudentRecord> students;
  // Add students to the Hash Table (including a collision)
  students[123] = StudentRecord(123, "Alice");
  students[456] = StudentRecord(456, "Bob");
  students[789] = StudentRecord(789, "Charlie");
  students[453] = StudentRecord(453, "David");
  // Output all students in the Hash Table
  for (auto it = students.begin(); it != students.end(); it++) {
    cout << it->second << endl;
  }
  // Find a Student
  cout << endl << students[789] << endl;
  cout << students[321] << endl;
  // Remove a key and associated value
  cout << endl << students[456] << endl;
  students.erase(456);
  cout << students[456] << endl;

  return 0;
}

/*
 * Name        : hash_table_deletion.cpp
 * Author      : Luke Sathrum
 * Description : Working with Hash Tables
 */
#include <vector>
#include <list>
#include <iostream>
#include <string>
using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::size_t;
using std::ostream;
using std::list;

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

/* 
  Class HashTable Implements a simple Hash Table using a Vector
  for the buckets and a Linked List to Handle Collisions
*/
class HashTable {
 public:
  // Constructor, resizes the vector to kSize
  HashTable();
  // Adds a Student Record to the Hash Table
  void Insert(int id, string name);
  // Outputs the Values in the Hash Table
  void Output();
  // Finds a student in the Hash Table by ID.
  // Returns "" if not found
  string FindStudent(int id);
  // Remove a Student from the Table
  bool RemoveStudent(int id);

 private:
  const int kSize = 10;
  vector<list<StudentRecord>> table;
  // Calculates the hash for the hash table
  // Again, not a good one but works
  int HashFunction(int key);
};

int main() {
  // Create the Hash Table
  HashTable students;
  // Add students to the Hash Table (including a collision)
  students.Insert(123, "Alice");
  students.Insert(456, "Bob");
  students.Insert(789, "Charlie");
  students.Insert(453, "David");
  // Output all students in the Hash Table
  students.Output();
  // Search/Find Students by ID
  cout << endl << "Student 453: " << students.FindStudent(453) << endl;
  cout << "Student 789: " << students.FindStudent(789) << endl;
  cout << "Student 876: " << students.FindStudent(876) << endl << endl;
  // Remove a student that exists
  students.RemoveStudent(453);
  cout << "Student 453: " << students.FindStudent(453) << endl;

  return 0;
}

HashTable::HashTable() {
  table.resize(kSize);
}

void HashTable::Insert(int id, string name) {
  int index = HashFunction(id);
  table[index].push_back(StudentRecord(id, name));
}

void HashTable::Output() {
  // Loop through the vector (buckets)
  for (int i = 0; i < kSize; i++) {
    cout << i << ": ";
    // If there are values, loop through the Linked List
    for (auto item : table[i]) {
      cout << "[" << item << "] ";
    }
    cout << endl;
  }
}

string HashTable::FindStudent(int id) {
  int index = HashFunction(id);
  // Loop through the List at the corresponding bucket
  for (auto item : table[index]) {
      if (item.id() == id) {
        return item.name();
      }
  }
  // Not Found
  return "";
}

bool HashTable::RemoveStudent(int id) {
  int index = HashFunction(id);
  // Loop through the List at the corresponding bucket
  for (auto it = table[index].begin(); it != table[index].end(); it++) {
      if (it->id() == id) {
        table[index].erase(it);
        return true;
      }
  }
  // Not Found
  return false;
}

int HashTable::HashFunction(int key) {
      return key % kSize;
}

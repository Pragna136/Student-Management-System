#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <limits>

class Student {
public:
    int id{};
    std::string name;
    int age{};

    Student(int i, const std::string &n, int a)
        : id(i), name(n), age(a) {}

    void display() const {
        std::cout << "ID: " << id
                  << " | Name: " << name
                  << " | Age: " << age << '\n';
    }
};

class StudentManager {
public:
    explicit StudentManager(const std::string &filePath)
        : filePath_(filePath) {
        loadFromFile();
    }

    void addStudent() {
        int id{}, age{};
        std::string name;

        std::cout << "Enter ID: ";
        if (!(std::cin >> id)) {
            handleInputError();
            return;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Enter Name: ";
        std::getline(std::cin, name);

        std::cout << "Enter Age: ";
        if (!(std::cin >> age)) {
            handleInputError();
            return;
        }

        students_.emplace_back(id, name, age);
        saveToFile();

        std::cout << "Student added successfully.\n";
    }

    void viewStudents() const {
        if (students_.empty()) {
            std::cout << "No students found.\n";
            return;
        }

        for (const auto &s : students_) {
            s.display();
        }
    }

    void searchStudent() const {
        int id{};
        std::cout << "Enter ID to search: ";
        if (!(std::cin >> id)) {
            handleInputError();
            return;
        }

        auto it = std::find_if(students_.begin(), students_.end(),
                               [id](const Student &s) { return s.id == id; });

        if (it != students_.end()) {
            it->display();
        } else {
            std::cout << "Student not found.\n";
        }
    }

    void deleteStudent() {
        int id{};
        std::cout << "Enter ID to delete: ";
        if (!(std::cin >> id)) {
            handleInputError();
            return;
        }

        auto it = std::remove_if(students_.begin(), students_.end(),
                                 [id](const Student &s) { return s.id == id; });

        if (it != students_.end()) {
            students_.erase(it, students_.end());
            saveToFile();
            std::cout << "Student deleted.\n";
        } else {
            std::cout << "Student not found.\n";
        }
    }

    static void handleInputError() {
        std::cout << "Invalid input.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

private:
    std::string filePath_;
    std::vector<Student> students_;

    void saveToFile() const {
        std::ofstream file(filePath_);
        if (!file) {
            std::cerr << "Error: Could not open file for writing.\n";
            return;
        }

        for (const auto &s : students_) {
            file << s.id << ',' << s.name << ',' << s.age << '\n';
        }
    }

    void loadFromFile() {
        std::ifstream file(filePath_);
        if (!file) {
            return;
        }

        students_.clear();

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;

            auto pos1 = line.find(',');
            auto pos2 = line.find(',', pos1 + 1);
            if (pos1 == std::string::npos || pos2 == std::string::npos) {
                continue;
            }

            try {
                int id = std::stoi(line.substr(0, pos1));
                std::string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int age = std::stoi(line.substr(pos2 + 1));
                students_.emplace_back(id, name, age);
            } catch (const std::exception &) {
                // skip malformed line
            }
        }
    }
};

int main() {
    StudentManager manager("students.txt");

    int choice = 0;
    do {
        std::cout << "\n===== Student Management System =====\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. View Students\n";
        std::cout << "3. Search Student\n";
        std::cout << "4. Delete Student\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            StudentManager::handleInputError();
            continue;
        }

        switch (choice) {
        case 1:
            manager.addStudent();
            break;
        case 2:
            manager.viewStudents();
            break;
        case 3:
            manager.searchStudent();
            break;
        case 4:
            manager.deleteStudent();
            break;
        case 5:
            std::cout << "Exiting...\n";
            break;
        default:
            std::cout << "Invalid choice.\n";
            break;
        }
    } while (choice != 5);

    return 0;
}
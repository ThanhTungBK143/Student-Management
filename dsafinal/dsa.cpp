#include <iostream> //Supports input/output of data via cin and cout.
#include <stack>//Stack data structure, helps store students.
#include <string>//Processes string data such as name, address.
#include <vector>// Stores temporary student list when sorting
#include <algorithm>//Provides algorithms such as std::sort and std::transform
#include <limits>//Handles data limits (e.g. when entering numbers).
#include <regex>//Validates data, such as formatting phone numbers.     
#include <fstream>//Reads/writes data from CSV file.  
#include <sstream>//Converts data from string to number type.   

// Function to convert a string to lowercase for case-insensitive comparison
std::string toLower(const std::string &str) {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lowerStr;
}

// Hàm loại bỏ dấu nháy kép ở đầu và cuối chuỗi
std::string trimQuotes(const std::string &str) {
    if (str.size() >= 2 && str.front() == '"' && str.back() == '"') {
        return str.substr(1, str.size() - 2);
    }
    return str;
}

// Structure to represent a student
struct Student {
    int id;
    std::string name;
    int age;
    std::string address;     
    std::string birthday;    
    std::string major;       
    std::string phoneNumber; 
    void display() const {
        std::cout << "ID: " << id 
                  << ", Name: " << name 
                  << ", Age: " << age 
                  << ", Address: " << address 
                  << ", Birthday: " << birthday 
                  << ", Major: " << major 
                  << ", Phone Number: " << phoneNumber 
                  << std::endl;
    }
};

class StudentStack {    
private:    
    std::stack<Student> studentStack;

public:
    // Add a new student to the stack
    void saveToCSV(const std::string &filename) {
        std::ofstream file(filename, std::ios::trunc);
        if (!file.is_open()) {
            std::cout << "Error: Could not open file " << filename << " for saving.\n";
            return;
        }

        file << "ID,Name,Age,Address,Birthday,Major,Phone Number\n";
        //Create a tempStack copy of the studentStack stack for processing without losing the original data.
        std::stack<Student> tempStack = studentStack;
        std::vector<Student> students; // Store students in a vector for easier processing

        while (!tempStack.empty()) { //tempStack.empty() checks if the stack tempStack is empty:
            students.push_back(tempStack.top());//Get the element at the top of tempStack (tempStack.top()) and add it to the end of the students vector using the push_back() method.
            tempStack.pop();//Remove the element at the top of tempStack after it has been used.
        }

        for (auto it = students.rbegin(); it != students.rend(); ++it) {
            file << it->id << ","
                 << "\"" << it->name << "\"" << ","
                 << it->age << ","
                 << "\"" << it->address << "\"" << ","
                 << it->birthday << ","
                 << "\"" << it->major << "\"" << ","
                 << it->phoneNumber << "\n";
        }

        file.close();
        std::cout << "Data saved successfully to " << filename << ".\n";
    }
    void addStudent(const Student& student) {
        studentStack.push(student);
        std::cout << "Student added successfully.\n";
        saveToCSV("data.csv");
    }
    // Delete a student by ID
    void deleteStudentByID(int id) {
    if (studentStack.empty()) {
        std::cout << "Stack is empty, no student to remove.\n";
        return;
    }

    std::stack<Student> tempStack;
    bool found = false;

    // Search for the student by ID
    while (!studentStack.empty()) {
        const Student &currentStudent = studentStack.top();
        if (!found && currentStudent.id == id) {
            std::cout << "Student \"" << currentStudent.name
                      << "\" with ID " << currentStudent.id << " removed successfully.\n";
            found = true; // Mark as found
        } else {
            tempStack.push(currentStudent);
        }
        studentStack.pop();
    }

    // Restore the remaining students back to the stack
    while (!tempStack.empty()) {
        studentStack.push(tempStack.top());
        tempStack.pop();
    }

    if (found) {
        saveToCSV("data.csv"); // Save changes to file
    } else {
        std::cout << "No student found with ID: " << id << ".\n";
    }
   }
    // Delete a student by Name
    void deleteStudentByName(const std::string &name) {
    if (studentStack.empty()) {
        std::cout << "Stack is empty, no student to remove.\n";
        return;
    }

    std::stack<Student> tempStack;
    bool found = false;

    // Search for the student by Name
    while (!studentStack.empty()) {
        const Student &currentStudent = studentStack.top();
        if (!found && toLower(currentStudent.name) == toLower(name)) {
            std::cout << "Student \"" << currentStudent.name
                      << "\" with ID " << currentStudent.id << " removed successfully.\n";
            found = true; // Mark as found
        } else {
            tempStack.push(currentStudent);
        }
        studentStack.pop();
    }

    // Restore the remaining students back to the stack
    while (!tempStack.empty()) {
        studentStack.push(tempStack.top());
        tempStack.pop();
    }

    if (found) {
        saveToCSV("data.csv"); // Save changes to file
    } else {
        std::cout << "No student found with Name: " << name << ".\n";
    }
  }
    // Display all students
    void displayStudents() const {
        if (studentStack.empty()) {
            std::cout << "No students in the stack.\n";
            return;
        }

        std::stack<Student> tempStack = studentStack;
        std::cout << "Students in the stack:\n";
        while (!tempStack.empty()) {
            tempStack.top().display();
            tempStack.pop();
        }
    }
    // Search for a student by ID
    void searchStudentByID(int id) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        while (!tempStack.empty()) {
            if (tempStack.top().id == id) {
                std::cout << "Student found:\n";
                tempStack.top().display();
                found = true;
                break;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "Student with ID " << id << " not found.\n";
        }
    }
    // Search for students by Age
    void searchStudentsByAge(int age) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        std::cout << "Searching for students with Age: " << age << "\n";
        while (!tempStack.empty()) {
            if (tempStack.top().age == age) { // Corrected comparison
                tempStack.top().display();
                found = true;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "No students found with Age: " << age << ".\n";
        }
    }
    // Search for students by Address
    void searchStudentsByAddress(const std::string& address) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        std::cout << "Searching for students with Address: " << address << "\n";
        while (!tempStack.empty()) {
            if (toLower(tempStack.top().address) == toLower(address)) { // Case-insensitive exact match
                tempStack.top().display();
                found = true;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "No students found with Address: " << address << ".\n";
        }
    }
    // Search for students by Phone Number
    void searchStudentsByPhoneNumber(const std::string& phoneNumber) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        std::cout << "Searching for students with Phone Number: " << phoneNumber << "\n";
        while (!tempStack.empty()) {
            if (tempStack.top().phoneNumber == phoneNumber) { // Corrected comparison
                tempStack.top().display();
                found = true;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "No students found with Phone Number: " << phoneNumber << ".\n";
        }
    }
    // Search for students by Major
    void searchStudentsByMajor(const std::string& major) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        std::cout << "Searching for students with Major: " << major << "\n";
        while (!tempStack.empty()) {
            if (toLower(tempStack.top().major) == toLower(major)) { // Case-insensitive exact match
                tempStack.top().display();
                found = true;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "No students found with Major: " << major << ".\n";
        }
    }
    // Search for students by Name (supports partial and case-insensitive matches)
    void searchStudentsByName(const std::string& name) const {
        std::stack<Student> tempStack = studentStack;
        bool found = false;

        std::string searchName = toLower(name);
        std::cout << "Searching for students with Name containing: \"" << name << "\"\n";

        while (!tempStack.empty()) {
            std::string studentName = toLower(tempStack.top().name);
            if (studentName.find(searchName) != std::string::npos) { // Partial match
                tempStack.top().display();
                found = true;
            }
            tempStack.pop();
        }

        if (!found) {
            std::cout << "No students found with Name containing: \"" << name << "\".\n";
        }
    }
    // Sort students by Name using Bubble Sort
    void sortStudentsByNameasc() {
    if (studentStack.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }

    std::vector<Student> studentVector;

    // Step 1: Transfer all students from stack to vector
    while (!studentStack.empty()) {
        studentVector.push_back(studentStack.top());
        studentStack.pop();
    }

    // Step 2: Implementing Bubble Sort to sort names in ascending order
    size_t n = studentVector.size();
    for (size_t i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (toLower(studentVector[j].name) > toLower(studentVector[j + 1].name)) { // Ascending comparison
                std::swap(studentVector[j], studentVector[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) // If no swaps, array is already sorted
            break;
    }

    // Step 3: Push the sorted students back into the stack (ascending order)
    for (auto it = studentVector.rbegin(); it != studentVector.rend(); ++it) {
        studentStack.push(*it);
    }

    std::cout << "Students sorted by name successfully in ascending order.\n";
}
    void sortStudentsByNamedesc() {
    if (studentStack.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }

    std::vector<Student> studentVector;

    // Step 1: Transfer all students from stack to vector
    while (!studentStack.empty()) {
        studentVector.push_back(studentStack.top());
        studentStack.pop();
    }

    // Step 2: Implementing Bubble Sort to sort names in descending order
    size_t n = studentVector.size();
    for (size_t i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            // Change the comparison for descending order
            if (toLower(studentVector[j].name) < toLower(studentVector[j + 1].name)) {
                std::swap(studentVector[j], studentVector[j + 1]); // Swap elements
                swapped = true;
            }
        }
        if (!swapped) // If no swaps, array is already sorted
            break;
    }

    // Step 3: Push the sorted students back into the stack
    for (auto it = studentVector.rbegin(); it != studentVector.rend(); ++it) {
        studentStack.push(*it);
    }

    std::cout << "Students sorted by name successfully in descending order.\n";
}
    // Sort students by Age using Bubble Sort
    void sortStudentsByAgeasc() {
    if (studentStack.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }

    std::vector<Student> studentVector;

    // Step 1: Transfer all students from stack to vector
    while (!studentStack.empty()) {
        studentVector.push_back(studentStack.top());
        studentStack.pop();
    }

    // Step 2: Implementing Bubble Sort to sort by age in ascending order
    size_t n = studentVector.size();
    for (size_t i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (studentVector[j].age > studentVector[j + 1].age) {
                std::swap(studentVector[j], studentVector[j + 1]); // Swap elements
                swapped = true;
            }
        }
        if (!swapped) // If no swaps, array is already sorted
            break;
    }

    // Step 3: Push the sorted students back into the stack
    for (auto it = studentVector.rbegin(); it != studentVector.rend(); ++it) {
        studentStack.push(*it);
    }

    std::cout << "Students sorted by age successfully (ascending order).\n";
}
    void sortStudentsByAgedesc() {
        if (studentStack.empty()) {
            std::cout << "No students to sort.\n";
            return;
        }

        std::vector<Student> studentVector;

        // Transfer all students from stack to vector
        while (!studentStack.empty()) {
            studentVector.push_back(studentStack.top());
            studentStack.pop();
        }

        // Implementing Bubble Sort on the vector based on student age
        size_t n = studentVector.size();
        bool swapped;
        for (size_t i = 0; i < n - 1; ++i) {
            swapped = false;
            for (size_t j = 0; j < n - i - 1; ++j) {
                if (studentVector[j].age > studentVector[j + 1].age) {
                    std::swap(studentVector[j], studentVector[j + 1]);
                    swapped = true;
                }
            }
            // If no two elements were swapped in the inner loop, break
            if (!swapped)
                break;
        }

        // Push the sorted students back into the stack
        for (const auto& student : studentVector) {
            studentStack.push(student);
        }

        std::cout << "Students sorted by age successfully using Bubble Sort.\n";
    }
    // Function to sort students by ID
    void sortStudentsByIDasc() {
    if (studentStack.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }

    std::vector<Student> studentVector;

    // Transfer students from stack to vector
    while (!studentStack.empty()) {
        studentVector.push_back(studentStack.top());
        studentStack.pop();
    }

    // Sort the vector by student ID in ascending order
    std::sort(studentVector.begin(), studentVector.end(), [](const Student& a, const Student& b) {
        return a.id < b.id;
    });

    // Transfer students back to stack
    for (auto it = studentVector.rbegin(); it != studentVector.rend(); ++it) {
        studentStack.push(*it);
    }

    std::cout << "Students sorted by ID successfully.\n";
   }
    void sortStudentsByIDdesc() {
    if (studentStack.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }

    std::vector<Student> studentVector;

    // Step 1: Transfer students from stack to vector
    while (!studentStack.empty()) {
        studentVector.push_back(studentStack.top());
        studentStack.pop();
    }

    // Step 2: Sort the vector by student ID in descending order
    std::sort(studentVector.begin(), studentVector.end(), [](const Student &a, const Student &b) {
        return a.id > b.id; // Change the comparison for descending order
    });

    // Step 3: Transfer students back to stack
    for (auto it = studentVector.rbegin(); it != studentVector.rend(); ++it) {
        studentStack.push(*it);
    }

    std::cout << "Students sorted by ID successfully in descending order.\n";
}
    // Load students from a CSV file
    void loadFromCSV(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cout << "Error: Could not open file " << filename << "\n";
            return;
        }

        std::string line;
        // Read the header line
        if (!std::getline(file, line)) {
            std::cout << "Error: CSV file is empty.\n";
            file.close();
            return;
        }

        int loadedCount = 0;
        // Read each data line
        while (std::getline(file, line)) {
            if (line.empty()) continue; // Skip empty lines

            std::vector<std::string> fields;
            std::string field;
            std::stringstream ss(line);

            // Simple CSV parsing assuming no commas within fields
            while (std::getline(ss, field, ',')) {
                fields.push_back(trimQuotes(field)); // Loại bỏ dấu nháy kép
            }

            // Check if all fields are present
            if (fields.size() != 7) {
                std::cout << "Warning: Incorrect number of fields in line: " << line << "\n";
                continue;
            }

            // Create a Student object
            Student student;
            try {
                student.id = std::stoi(fields[0]);
                student.name = fields[1];
                student.age = std::stoi(fields[2]);
                student.address = fields[3];
                student.birthday = fields[4];
                student.major = fields[5];
                student.phoneNumber = fields[6];
            } catch (const std::exception& e) {
                std::cout << "Warning: Error parsing line: " << line << " (" << e.what() << ")\n";
                continue;
            }

            // Check for duplicate ID
            std::stack<Student> tempStack = getStack();
            bool duplicate = false;
            while (!tempStack.empty()) {
                if (tempStack.top().id == student.id) {
                    duplicate = true;
                    break;
                }
                tempStack.pop();
            }

            if (duplicate) {
                std::cout << "Warning: Duplicate ID " << student.id << " found. Skipping entry.\n";
                continue;
            }

            // Add the student to the stack
            addStudent(student);
            loadedCount++;
        }

        file.close();
        std::cout << "CSV file loaded successfully. " << loadedCount << " students added.\n";
    }
    // Check if the stack is empty
    bool isEmpty() const {
        return studentStack.empty();
    }
    // Get a copy of the stack (useful for other operations)
    std::stack<Student> getStack() const {
        return studentStack;
    }
};

// Function prototypes
void addStudentWithValidation(StudentStack &s);
void displayMenu();
void displaySearchMenu();
void displaySortMenu();
void displayDeleteMenu();

// Function to validate phone number format (e.g., only digits, length between 7-15)
bool isValidPhoneNumber(const std::string &phone) {
    std::regex pattern(R"(^\d{7,15}$)");
    return std::regex_match(phone, pattern);
}

// Function to add a student with input validation
void addStudentWithValidation(StudentStack &s) {
    Student student;
    bool duplicate;

    do {
        duplicate = false;
        std::cout << "Enter ID: ";
        while (!(std::cin >> student.id)) { // Input validation for ID
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a numeric ID: ";
        }

        std::cin.ignore(); // Clear newline character

        // Check for duplicate ID
        std::stack<Student> tempStack = s.getStack();
        while (!tempStack.empty()) {
            if (tempStack.top().id == student.id) {
                duplicate = true;
                break;
            }
            tempStack.pop();
        }

        if (duplicate) {
            std::cout << "A student with ID " << student.id << " already exists. Please enter a unique ID.\n";
        }
    } while (duplicate);

    std::cout << "Enter Name: ";
    std::getline(std::cin, student.name);

    std::cout << "Enter Age: ";
    while (!(std::cin >> student.age)) { // Input validation for Age
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a numeric age: ";
    }

    std::cin.ignore(); // Clear newline character
    std::cout << "Enter Address: ";
    std::getline(std::cin, student.address);

    std::cout << "Enter Birthday (e.g., DD/MM/YYYY): ";
    std::getline(std::cin, student.birthday);

    // Validate phone number
    while (true) {
        std::cout << "Enter Phone Number (7-15 digits): ";
        std::getline(std::cin, student.phoneNumber);
        if (isValidPhoneNumber(student.phoneNumber)) {
            break;
        } else {
            std::cout << "Invalid phone number format. Please enter only digits with length between 7 and 15.\n";
        }
    }

    std::cout << "Enter Major: ";
    std::getline(std::cin, student.major);

    s.addStudent(student); // Add and save the student
}

// Function to display the main menu
void displayMenu() {
    std::cout << "\n=== Student Management System ===\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. Delete Student\n";
    std::cout << "3. Display Students\n";
    std::cout << "4. Search Students\n";
    std::cout << "5. Sort Students\n";
    std::cout << "6. Exit\n";
    std::cout << "Enter your choice: ";
}

// Function to display the search submenu
void displaySearchMenu() {
    std::cout << "\n--- Search Students ---\n";
    std::cout << "1. Search by ID\n";
    std::cout << "2. Search by Name\n";
    std::cout << "3. Search by Age\n";
    std::cout << "4. Search by Address\n";
    std::cout << "5. Search by Phone Number\n";
    std::cout << "6. Search by Major\n";
    std::cout << "7. Return to Main Menu\n";
    std::cout << "Enter your choice: ";
}

// Function to display the sort submenu
void displaySortMenu() {
    std::cout << "\n--- Sort Students ---\n";
    std::cout << "1. Sort by Name\n";
    std::cout << "2. Sort by Age\n";
    std::cout << "3. Sort by ID\n";
    std::cout << "4. Return to Main Menu\n";
    std::cout << "Enter your choice: ";
}

// Function to display the delete submenu
void displayDeleteMenu() {
    std::cout << "\n--- Delete Student ---\n";
    std::cout << "1. Delete by ID\n";
    std::cout << "2. Delete by Name\n";
    std::cout << "3. Return to Main Menu\n";
    std::cout << "Enter your choice: ";
}

int main() {
    StudentStack stack;
    std::string defaultFilename = "data.csv";
    stack.loadFromCSV(defaultFilename);
    int choice;
    do {
        displayMenu(); // Hiển thị menu chính
        std::cin >> choice;

        // Clear input buffer to handle mixed input types
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addStudentWithValidation(stack);
                break;
            case 2: { // Delete Student
                int deleteChoice;
                do {
                    displayDeleteMenu();
                    std::cin >> deleteChoice;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

                    switch (deleteChoice) {
                        case 1: { // Delete by ID
                            int id;
                            std::cout << "Enter Student ID to delete: ";
                            while(!(std::cin >> id)) { // Input validation
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input. Please enter a numeric ID: ";
                            }
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline
                            stack.deleteStudentByID(id);
                            break;
                        }
                        case 2: { // Delete by Name
                            std::string name;
                            std::cout << "Enter Student Name to delete: ";
                            std::getline(std::cin, name);
                            stack.deleteStudentByName(name);
                            break;
                        }
                        case 3:
                            std::cout << "Returning to Main Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice, please try again.\n";
                    }
                } while (deleteChoice != 3);
                break;
            }
            case 3:
                stack.displayStudents();
                break;
            case 4: {
                int searchChoice;
                do {
                    displaySearchMenu();
                    std::cin >> searchChoice;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

                    switch (searchChoice) {
                        case 1: { // Search by ID
                            int id;
                            std::cout << "Enter Student ID to search: ";
                            while(!(std::cin >> id)) { // Input validation
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input. Please enter a numeric ID: ";
                            }
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline
                            stack.searchStudentByID(id);
                            break;
                        }
                        case 2: { // Search by Name
                            std::string name;
                            std::cout << "Enter Name or part of Name to search: ";
                            std::getline(std::cin, name);
                            stack.searchStudentsByName(name);
                            break;
                        }
                        case 3: { // Search by Age
                            int age;
                            std::cout << "Enter Age to search: ";
                            while(!(std::cin >> age)) { // Input validation
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid input. Please enter a numeric Age: ";
                            }
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline
                            stack.searchStudentsByAge(age);
                            break;
                        }
                        case 4: { // Search by Address
                            std::string address;
                            std::cout << "Enter Address to search: ";
                            std::getline(std::cin, address);
                            stack.searchStudentsByAddress(address);
                            break;
                        }
                        case 5: { // Search by Phone Number
                            std::string phoneNumber;
                            std::cout << "Enter Phone Number to search: ";
                            std::getline(std::cin, phoneNumber);
                            stack.searchStudentsByPhoneNumber(phoneNumber);
                            break;
                        }
                        case 6: { // Search by Major
                            std::string major;
                            std::cout << "Enter Major to search: ";
                            std::getline(std::cin, major);
                            stack.searchStudentsByMajor(major);
                            break;
                        }
                        case 7:
                            std::cout << "Returning to Main Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice, please try again.\n";
                    }
                } while (searchChoice != 7);
                break;
            }
            case 5: { // Sort Students
           int sortChoice;
           do {
           displaySortMenu();
           std::cin >> sortChoice;
           std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

            switch (sortChoice) {
            case 1: { // Sort by Name
                int choicename;
                do {
                    std::cout << "1. Desc (Z-A)\n";
                    std::cout << "2. Asc (A-Z)\n";
                    std::cout << "3. Exit\n";
                    std::cout << "Enter your choice: ";
                    std::cin >> choicename;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

                    switch (choicename) {
                        case 1:
                            stack.sortStudentsByNamedesc();
                            break;
                        case 2:
                            stack.sortStudentsByNameasc();
                            break;
                        case 3:
                            std::cout << "Exiting Name Sorting Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                            break;
                    }
                } while (choicename != 3);
                break;
            }
            case 2: { // Sort by Age
                int choiceage;
                do {
                    std::cout << "1. Desc (Oldest to Youngest)\n";
                    std::cout << "2. Asc (Youngest to Oldest)\n";
                    std::cout << "3. Exit\n";
                    std::cout << "Enter your choice: ";
                    std::cin >> choiceage;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

                    switch (choiceage) {
                        case 1:
                            stack.sortStudentsByAgedesc();
                            break;
                        case 2:
                            stack.sortStudentsByAgeasc();
                            break;
                        case 3:
                            std::cout << "Exiting Age Sorting Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                            break;
                    }
                } while (choiceage != 3);
                break;
            }
            case 3: { // Sort by ID
                int choiceid;
                do {
                    std::cout << "1. Desc (Largest to Smallest)\n";
                    std::cout << "2. Asc (Smallest to Largest)\n";
                    std::cout << "3. Exit\n";
                    std::cout << "Enter your choice: ";
                    std::cin >> choiceid;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear newline

                    switch (choiceid) {
                        case 1:
                            stack.sortStudentsByIDdesc();
                            break;
                        case 2:
                            stack.sortStudentsByIDasc();
                            break;
                        case 3:
                            std::cout << "Exiting ID Sorting Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                            break;
                    }
                } while (choiceid != 3);
                break;
            }
            case 4:
                std::cout << "Returning to Main Menu.\n";
                break;
            default:
                std::cout << "Invalid choice, please try again.\n";
            }
            } while (sortChoice != 4);
          break;
         }

            case 6:
                std::cout << "Exiting the program.\n";
                break;
            default:
                std::cout << "Invalid choice, please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

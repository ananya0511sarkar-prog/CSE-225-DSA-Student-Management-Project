#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <vector> // Necessary for std::vector at 56,57 no. lines

using namespace std;

// Structure to represent a student or teacher
struct Person {
    int id;
    string name;
    double cgpa;   // Only relevant for students
    double salary; // Only relevant for teachers

    // Overloaded comparison operator for sorting by ID
    bool operator<(const Person& other) const {
        return id < other.id;
    }
};

// Custom comparator for comparing CGPA
struct CompareCGPA {
    bool operator()(Person const& p1, Person const& p2) {
        return p1.cgpa > p2.cgpa; // Min-heap based on CGPA
    }
};

// Custom comparator for comparing salary
struct CompareSalary {
    bool operator()(Person const& p1, Person const& p2) {
        return p1.salary > p2.salary; // Min-heap based on salary
    }
};

// Node structure for the binary search tree
struct Node {
    Person data;
    Node* left;
    Node* right;
};

// Function prototypes
Node* newNode(int id, string name, double cgpa = 0.0, double salary = 0.0);
Node* insert(Node* node, Person person);
Node* search(Node* root, int id);
Node* minValueNode(Node* node);
Node* deleteNode(Node* root, int id);
void inorderTraversal(Node* root); // In-order traversal for sorted output
void levelOrderTraversal(Node* root); // Level-order traversal using queue
void searchWithPath(Node* root, int id); // Search and print path using stack
Person getHighestCGPA(Node* root);
Person getHighestSalary(Node* root);

// Priority queues for students and teachers
priority_queue<Person, vector<Person>, CompareCGPA> minCGPAHeap;
priority_queue<Person, vector<Person>, CompareSalary> minSalaryHeap;

int main() {
    Node* rootStudent = nullptr; // Root node for student BST
    Node* rootTeacher = nullptr; // Root node for teacher BST

    int choice, studentID, teacherID;
    string name;
    double cgpa, salary;

    do {
        cout << "\nStudent Management System" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Search Student" << endl;
        cout << "3. Delete Student" << endl;
        cout << "4. Sort Students (by their IDs)" << endl;
        cout << "5. Highest Student CGPA" << endl;
        cout <<"......................"<<endl;
        cout << "6. Add Teacher" << endl;
        cout << "7. Search Teacher" << endl;
        cout << "8. Delete Teacher" << endl;
        cout << "9. Sort Teachers (by their IDs)" << endl;
        cout << "10. Highest Teacher Salary" << endl;
        cout <<".........................."<<endl;
        cout << "11. Lowest Student CGPA" << endl; // New feature
        cout << "12. Lowest Teacher Salary" << endl; // New feature
        cout<<"........................"<<endl;
        cout << "13. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "Enter student ID: ";
                cin >> studentID;
                cout << "Enter student name: ";
                cin.ignore(); // Consume newline from previous input
                getline(cin, name);
                cout << "Enter student CGPA: ";
                cin >> cgpa;
                rootStudent = insert(rootStudent, {studentID, name, cgpa});
                minCGPAHeap.push({studentID, name, cgpa});
                break;
            }
            case 2: {
                cout << "Enter student ID to search: ";
                cin >> studentID;
                searchWithPath(rootStudent, studentID);
                break;
            }
            case 3: {
                cout << "Enter student ID to delete: ";
                cin >> studentID;
                rootStudent = deleteNode(rootStudent, studentID);
                break;
            }
            case 4: {
                cout << "\nStudents (sorted by ID):" << endl;
                inorderTraversal(rootStudent);
                break;
            }
            case 5: {
                if (rootStudent != nullptr) {
                    Person topStudent = getHighestCGPA(rootStudent);
                    cout << "Highest Student CGPA: " << topStudent.cgpa << endl;
                    cout << "ID: " << topStudent.id << ", Name: " << topStudent.name << endl;
                } else {
                    cout << "No students available!" << endl;
                }
                break;
            }
            case 6: {
                cout << "Enter teacher ID: ";
                cin >> teacherID;
                cout << "Enter teacher name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter teacher salary: ";
                cin >> salary;
                rootTeacher = insert(rootTeacher, {teacherID, name, 0.0, salary});
                minSalaryHeap.push({teacherID, name, 0.0, salary});
                break;
            }
            case 7: {
                cout << "Enter teacher ID to search: ";
                cin >> teacherID;
                searchWithPath(rootTeacher, teacherID);
                break;
            }
            case 8: {
                cout << "Enter teacher ID to delete: ";
                cin >> teacherID;
                rootTeacher = deleteNode(rootTeacher, teacherID);
                break;
            }
            case 9: {
                cout << "\nTeachers (sorted by ID):" << endl;
                inorderTraversal(rootTeacher);
                break;
            }
            case 10: {
                if (rootTeacher != nullptr) {
                    Person topTeacher = getHighestSalary(rootTeacher);
                    cout << "Highest Teacher Salary: " << topTeacher.salary << endl;
                    cout << "ID: " << topTeacher.id << ", Name: " << topTeacher.name << endl;
                } else {
                    cout << "No teachers available!" << endl;
                }
                break;
            }
            case 11: {
                if (!minCGPAHeap.empty()) {
                    Person lowestCGPAStudent = minCGPAHeap.top();
                    cout << "Lowest Student CGPA: " << lowestCGPAStudent.cgpa << endl;
                    cout << "ID: " << lowestCGPAStudent.id << ", Name: " << lowestCGPAStudent.name << endl;
                } else {
                    cout << "No students available!" << endl;
                }
                break;
            }
            case 12: {
                if (!minSalaryHeap.empty()) {
                    Person lowestSalaryTeacher = minSalaryHeap.top();
                    cout << "Lowest Teacher Salary: " << lowestSalaryTeacher.salary << endl;
                    cout << "ID: " << lowestSalaryTeacher.id << ", Name: " << lowestSalaryTeacher.name << endl;
                } else {
                    cout << "No teachers available!" << endl;
                }
                break;
            }
            case 13: {
                cout << "Exiting..." << endl;
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 13);

    return 0;
}

// Function to create a new node
Node* newNode(int id, string name, double cgpa, double salary) {
    Node* temp = new Node;
    temp->data.id = id;
    temp->data.name = name;
    temp->data.cgpa = cgpa;
    temp->data.salary = salary;
    temp->left = nullptr;
    temp->right = nullptr;
    return temp;
}

// Function to insert a new node in the binary search tree
Node* insert(Node* node, Person person) {
    // Base case: If the tree is empty, return a new node
    if (node == nullptr) {
        return newNode(person.id, person.name, person.cgpa, person.salary);
    }

    // Otherwise, recur down the tree
    if (person.id < node->data.id) {
        node->left = insert(node->left, person);
    } else if (person.id > node->data.id) {
        node->right = insert(node->right, person);
    }

    // Return the (unchanged) node pointer
    return node;
}

// Function to search a given ID in the BST and return the node
Node* search(Node* root, int id) {
    // Base case: root is null or ID is present at root
    if (root == nullptr || root->data.id == id) {
        return root;
    }

    // ID is greater than root's ID
    if (root->data.id < id) {
        return search(root->right, id);
    }

    // ID is smaller than root's ID
    return search(root->left, id);
}

// Function to find the minimum value in a given tree
Node* minValueNode(Node* node) {
    Node* current = node;

    // Loop down to find the leftmost leaf
    while (current && current->left != nullptr) {
        current = current->left;
    }

    return current;
}

// Function to delete a node with a given ID from the binary search tree
Node* deleteNode(Node* root, int id) {
    // Base case: the tree is empty
    if (root == nullptr) {
        return root;
    }

    // If the ID to be deleted is smaller than the root's ID, then it lies in the left subtree
    if (id < root->data.id) {
        root->left = deleteNode(root->left, id);
    }
    // If the ID to be deleted is greater than the root's ID, then it lies in the right subtree
    else if (id > root->data.id) {
        root->right = deleteNode(root->right, id);
    }
    // If the ID is the same as the root's ID, then this is the node to be deleted
    else {
        // Node with only one child or no child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children: Get the inorder successor (smallest in the right subtree)
        Node* temp = minValueNode(root->right);

        // Copy the inorder successor's content to this node
        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data.id);
    }
    return root;
}

// Function to perform in-order traversal of the binary search tree
void inorderTraversal(Node* root) {
    if (root != nullptr) {
        inorderTraversal(root->left);
        cout << "ID: " << root->data.id << ", Name: " << root->data.name;
        if (root->data.cgpa > 0.0) {
            cout << ", CGPA: " << root->data.cgpa << endl;
        } else {
            cout << ", Salary: " << root->data.salary << endl;
        }
        inorderTraversal(root->right);
    }
}

// Function to perform level-order traversal using a queue
void levelOrderTraversal(Node* root) {
    if (root == nullptr) {
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* node = q.front();
        cout << "ID: " << node->data.id << ", Name: " << node->data.name;
        if (node->data.cgpa > 0.0) {
            cout << ", CGPA: " << node->data.cgpa << endl;
        } else {
            cout << ", Salary: " << node->data.salary << endl;
        }
        q.pop();

        if (node->left != nullptr) {
            q.push(node->left);
        }
        if (node->right != nullptr) {
            q.push(node->right);
        }
    }
}

// Function to search and print the path using a stack
void searchWithPath(Node* root, int id) {
    if (root == nullptr) {
        cout << "Node with ID " << id << " not found!" << endl;
        return;
    }

    stack<Node*> s;
    Node* current = root;

    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            if (current->data.id == id) {
                cout << "Node with ID " << id << " found: " << current->data.name << endl;
                return;
            }
            current = (id < current->data.id) ? current->left : current->right;
        }

        if (!s.empty()) {
            current = s.top();
            s.pop();
            current = current->right; // Move to the right subtree
        }
    }

    cout << "Node with ID " << id << " not found!" << endl;
}


// Function to get the student with the highest CGPA
Person getHighestCGPA(Node* root) {
    // Base case: the tree is empty
    if (root == nullptr) {
        return {0, "", 0.0, 0.0};
    }

    // Recursively find the node with the highest CGPA
    Person highest = root->data;
    if (root->left != nullptr) {
        Person leftHighest = getHighestCGPA(root->left);
        if (leftHighest.cgpa > highest.cgpa) {
            highest = leftHighest;
        }
    }
    if (root->right != nullptr) {
        Person rightHighest = getHighestCGPA(root->right);
        if (rightHighest.cgpa > highest.cgpa) {
            highest = rightHighest;
        }
    }
    return highest;
}

// Function to get the teacher with the highest salary
Person getHighestSalary(Node* root) {
    // Base case: the tree is empty
    if (root == nullptr) {
        return {0, "", 0.0, 0.0};
    }

    // Recursively find the node with the highest salary
    Person highest = root->data;
    if (root->left != nullptr) {
        Person leftHighest = getHighestSalary(root->left);
        if (leftHighest.salary > highest.salary) {
            highest = leftHighest;
        }
    }
    if (root->right != nullptr) {
        Person rightHighest = getHighestSalary(root->right);
        if (rightHighest.salary > highest.salary) {
            highest = rightHighest;
        }
    }
    return highest;
}

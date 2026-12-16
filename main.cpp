#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 1. Singly Linked List (Student Schedules)
struct ListNode {
    string data;
    ListNode* next;
    ListNode(string val) : data(val), next(nullptr) {}
};

class LinkedList {
public:
    ListNode* head;
    LinkedList() : head(nullptr) {}

    void add(string val) {
        if (contains(val)) return;
        ListNode* newNode = new ListNode(val);
        newNode->next = head;
        head = newNode;
    }

    bool remove(string val) {
        ListNode* current = head;
        ListNode* prev = nullptr;
        while (current != nullptr) {
            if (current->data == val) {
                if (prev != nullptr) prev->next = current->next;
                else head = current->next;
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    bool contains(string val) {
        ListNode* current = head;
        while (current != nullptr) {
            if (current->data == val) return true;
            current = current->next;
        }
        return false;
    }

    void print() {
        if (head == nullptr) {
            cout << "None";
            return;
        }
        ListNode* current = head;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) cout << " -> ";
            current = current->next;
        }
    }
};

// Queue (FIFO Course Waitlist)
class WaitlistQueue {
public:
    ListNode* front;
    ListNode* rear;
    int size;

    WaitlistQueue() : front(nullptr), rear(nullptr), size(0) {}

    bool isEmpty() { return front == nullptr; }

    void enqueue(string stuId) {
        ListNode* newNode = new ListNode(stuId);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    string dequeue() {
        if (isEmpty()) return "";
        ListNode* temp = front;
        string id = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        size--;
        return id;
    }

    void print() {
        if (isEmpty()) {
            cout << "Empty";
            return;
        }
        ListNode* current = front;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) cout << ", ";
            current = current->next;
        }
    }
};

// Course & Student Modules
struct Course {
    string id;
    string title;
    int credits;
    int cap;
    int enrolledCount;
    WaitlistQueue waitlist;

    Course(string i = "", string t = "", int cr = 3, int cp = 2)
        : id(i), title(t), credits(cr), cap(cp), enrolledCount(0) {}
};

struct Student {
    string id;
    string name;
    LinkedList enrolled;
    LinkedList completed;

    Student(string i = "", string n = "") : id(i), name(n) {}
};

// 3. Binary Search Tree (Course Lookup)
struct BSTNode {
    Course data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(Course c) : data(c), left(nullptr), right(nullptr) {}
};

class CourseBST {
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, Course c) {
        if (node == nullptr) return new BSTNode(c);
        if (c.id < node->data.id)
            node->left = insertRec(node->left, c);
        else if (c.id > node->data.id)
            node->right = insertRec(node->right, c);
        return node;
    }

    Course* searchRec(BSTNode* node, string id) {
        if (node == nullptr) return nullptr;
        if (id == node->data.id) return &(node->data);
        if (id < node->data.id) return searchRec(node->left, id);
        return searchRec(node->right, id);
    }

    void collectRec(BSTNode* node, vector<Course*>& list) {
        if (node == nullptr) return;
        collectRec(node->left, list);
        list.push_back(&(node->data));
        collectRec(node->right, list);
    }

public:
    CourseBST() : root(nullptr) {}
    void insert(Course c) { root = insertRec(root, c); }
    Course* search(string id) { return searchRec(root, id); }
    void toVector(vector<Course*>& list) { collectRec(root, list); }
};

// 4. Directed Graph & DFS (Prerequisites)
struct GraphNode {
    string courseId;
    vector<string> prereqs;
};

class PrereqGraph {
public:
    vector<GraphNode> nodes;

    int findIndex(string id) {
        for (int i = 0; i < (int)nodes.size(); i++) {
            if (nodes[i].courseId == id) return i;
        }
        return -1;
    }

    bool inList(vector<string>& list, string id) {
        for (int i = 0; i < (int)list.size(); i++) {
            if (list[i] == id) return true;
        }
        return false;
    }

    void addCourse(string id) {
        if (findIndex(id) == -1) {
            GraphNode g;
            g.courseId = id;
            nodes.push_back(g);
        }
    }

    void addPrereq(string courseId, string prereqId) {
        int idx = findIndex(courseId);
        if (idx != -1) {
            nodes[idx].prereqs.push_back(prereqId);
        }
    }

    vector<string> getDirectPrereqs(string courseId) {
        int idx = findIndex(courseId);
        if (idx != -1) return nodes[idx].prereqs;
        return {};
    }

    // Recursive DFS to print full prerequisite chain
    void printChainDFS(string id, vector<string>& visited, int depth = 0) {
        for (int i = 0; i < depth; i++) cout << "  ";
        cout << "- " << id << "\n";
        visited.push_back(id);

        int idx = findIndex(id);
        if (idx == -1) return;

        for (int i = 0; i < (int)nodes[idx].prereqs.size(); i++) {
            string pre = nodes[idx].prereqs[i];
            if (!inList(visited, pre)) {
                printChainDFS(pre, visited, depth + 1);
            } else {
                for (int j = 0; j <= depth; j++) cout << "  ";
                cout << "- " << pre << " (CYCLE DETECTED!)\n";
            }
        }
    }

    // Recursive DFS cycle detection (0 = unvisited, 1 = visiting, 2 = visited)
    bool cycleDFS(int idx, vector<int>& state) {
        state[idx] = 1; // currently in recursion stack
        for (int i = 0; i < (int)nodes[idx].prereqs.size(); i++) {
            string pre = nodes[idx].prereqs[i];
            int preIdx = findIndex(pre);
            if (preIdx == -1) continue;
            if (state[preIdx] == 1) return true; // back-edge found = cycle
            if (state[preIdx] == 0 && cycleDFS(preIdx, state)) return true;
        }
        state[idx] = 2;
        return false;
    }

    bool hasCycle() {
        vector<int> state(nodes.size(), 0);
        for (int i = 0; i < (int)nodes.size(); i++) {
            if (state[i] == 0) {
                if (cycleDFS(i, state)) return true;
            }
        }
        return false;
    }
};

// 5. Merge Sort (Catalog Sorting)
void merge(vector<Course*>& arr, int left, int mid, int right, bool sortByTitle) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Course*> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        bool takeLeft = sortByTitle ? (L[i]->title <= R[j]->title)
                                    : (L[i]->id <= R[j]->id);
        if (takeLeft) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<Course*>& arr, int left, int right, bool sortByTitle) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, sortByTitle);
    mergeSort(arr, mid + 1, right, sortByTitle);
    merge(arr, left, mid, right, sortByTitle);
}

// Registration System Controller
class RegistrationSystem {
public:
    CourseBST catalog;
    PrereqGraph graph;
    vector<Student> students;

    Student* findStudent(string stuId) {
        for (int i = 0; i < (int)students.size(); i++) {
            if (students[i].id == stuId) return &students[i];
        }
        return nullptr;
    }

    void addCourse(string id, string title, int credits, int cap) {
        catalog.insert(Course(id, title, credits, cap));
        graph.addCourse(id);
    }

    void addPrereq(string courseId, string prereqId) {
        graph.addPrereq(courseId, prereqId);
    }

    void addStudent(string id, string name, vector<string> completedList) {
        Student s(id, name);
        for (int i = 0; i < (int)completedList.size(); i++) {
            s.completed.add(completedList[i]);
        }
        students.push_back(s);
    }

    void searchCourse(string id) {
        Course* c = catalog.search(id);
        if (c == nullptr) {
            cout << "Course " << id << " not found.\n";
            return;
        }
        cout << "\n[" << c->id << "] " << c->title
             << " | Credits: " << c->credits
             << " | Seats: " << c->enrolledCount << "/" << c->cap
             << " | Waitlist: ";
        c->waitlist.print();
        cout << "\n";
    }

    void enrollStudent(string stuId, string crsId) {
        Student* s = findStudent(stuId);
        if (s == nullptr) {
            cout << "Student not found.\n";
            return;
        }
        Course* c = catalog.search(crsId);
        if (c == nullptr) {
            cout << "Course not found.\n";
            return;
        }

        if (s->enrolled.contains(crsId) || s->completed.contains(crsId)) {
            cout << s->name << " is already enrolled in or has completed " << crsId << ".\n";
            return;
        }

        // Check direct prerequisites using the Graph
        vector<string> prereqs = graph.getDirectPrereqs(crsId);
        for (int i = 0; i < (int)prereqs.size(); i++) {
            if (!s->completed.contains(prereqs[i])) {
                cout << "Cannot enroll: Missing prerequisite " << prereqs[i] << " for " << crsId << ".\n";
                return;
            }
        }

        // Check seat capacity -> Use Queue if full
        if (c->enrolledCount < c->cap) {
            s->enrolled.add(crsId);
            c->enrolledCount++;
            cout << "SUCCESS: " << s->name << " enrolled in " << crsId << ".\n";
        } else {
            c->waitlist.enqueue(stuId);
            cout << "COURSE FULL: " << s->name << " added to waitlist for " << crsId
                 << " (Position #" << c->waitlist.size << ").\n";
        }
    }

    void dropCourse(string stuId, string crsId) {
        Student* s = findStudent(stuId);
        if (s == nullptr) {
            cout << "Student not found.\n";
            return;
        }
        Course* c = catalog.search(crsId);
        if (c == nullptr) {
            cout << "Course not found.\n";
            return;
        }

        if (!s->enrolled.remove(crsId)) {
            cout << s->name << " is not enrolled in " << crsId << ".\n";
            return;
        }

        c->enrolledCount--;
        cout << s->name << " dropped " << crsId << ".\n";

        // Automatically dequeue next student from waitlist
        if (!c->waitlist.isEmpty()) {
            string nextStuId = c->waitlist.dequeue();
            Student* nextStu = findStudent(nextStuId);
            if (nextStu != nullptr) {
                nextStu->enrolled.add(crsId);
                c->enrolledCount++;
                cout << "WAITLIST AUTO-ENROLL: " << nextStu->name
                     << " (" << nextStuId << ") moved from waitlist into " << crsId << "!\n";
            }
        }
    }

    void displayCatalog(bool sortByTitle) {
        vector<Course*> list;
        catalog.toVector(list);
        if (!list.empty()) {
            mergeSort(list, 0, (int)list.size() - 1, sortByTitle);
        }
        cout << "\n--- Course Catalog (" << (sortByTitle ? "Sorted by Title" : "Sorted by ID") << ") ---\n";
        for (int i = 0; i < (int)list.size(); i++) {
            cout << list[i]->id << " - " << list[i]->title
                 << " (" << list[i]->enrolledCount << "/" << list[i]->cap << " seats)\n";
        }
    }

    void displayStudent(string stuId) {
        Student* s = findStudent(stuId);
        if (s == nullptr) {
            cout << "Student not found.\n";
            return;
        }
        cout << "\nStudent: " << s->name << " (" << s->id << ")\n";
        cout << "  Completed: "; s->completed.print(); cout << "\n";
        cout << "  Enrolled:  "; s->enrolled.print(); cout << "\n";
    }
};

// Sample Data & Main Console Menu
void loadSampleData(RegistrationSystem& sys) {
    // 15 Sample Courses (Using actual university CS catalog courses)
    sys.addCourse("CS1120", "Computer Science I", 4, 3);
    sys.addCourse("CS1121", "Computer Science II", 3, 2);
    sys.addCourse("CS1550", "Computer Organization and Architecture", 3, 2);
    sys.addCourse("CS2100", "Programming Languages", 3, 2);
    sys.addCourse("CS2230", "System Software", 3, 2);
    sys.addCourse("CS2240", "Computer Operating Systems", 3, 2);
    sys.addCourse("CS3195", "Analysis of Algorithms", 3, 2);
    sys.addCourse("CS3383", "Software Engineering", 4, 2);
    sys.addCourse("CS3600", "Database Systems", 4, 2);
    sys.addCourse("CS4145", "Compiler Design", 4, 2);
    sys.addCourse("MATH170", "Calculus I", 4, 3);
    sys.addCourse("MATH175", "Calculus II", 4, 3);
    sys.addCourse("MATH176", "Discrete Mathematics", 3, 3);
    sys.addCourse("ENGL101", "Writing and Rhetoric I", 3, 3);
    sys.addCourse("ENGL102", "Writing and Rhetoric II", 3, 3);

    // Prerequisite Graph Edges (From university catalog)
    sys.addPrereq("CS1121", "CS1120");
    sys.addPrereq("CS1550", "CS1120");
    sys.addPrereq("CS2100", "CS1121");
    sys.addPrereq("CS2230", "CS1121");
    sys.addPrereq("CS2240", "CS1121");
    sys.addPrereq("CS2240", "CS1550");
    sys.addPrereq("CS3195", "CS1121");
    sys.addPrereq("CS3195", "MATH175");
    sys.addPrereq("CS3383", "CS2240");
    sys.addPrereq("CS3383", "CS2230");
    sys.addPrereq("CS3383", "CS2100");
    sys.addPrereq("CS3600", "CS1121");
    sys.addPrereq("CS3600", "CS1550");
    sys.addPrereq("CS4145", "CS2100");
    sys.addPrereq("MATH175", "MATH170");
    sys.addPrereq("ENGL102", "ENGL101");

    // 3 Sample Students
    sys.addStudent("S1", "Dawson", {"CS1120", "CS1121", "CS1550", "MATH170", "MATH175"});
    sys.addStudent("S2", "Alex",   {"CS1120", "CS1121", "CS1550"});
    sys.addStudent("S3", "Jordan", {"CS1120", "CS1121", "CS1550"});
}

int main() {
    RegistrationSystem sys;
    loadSampleData(sys);

    int choice = 0;
    while (choice != 9) {
        cout << "\n========================================\n"
             << "       UNIVERSITY COURSE PLANNER\n"
             << "========================================\n"
             << "1. View Catalog (Sorted by Course ID)\n"
             << "2. View Catalog (Sorted by Course Title)\n"
             << "3. Search Course (BST Lookup)\n"
             << "4. View Student Schedule (Linked List)\n"
             << "5. Enroll Student in Course (Prereqs + Queue)\n"
             << "6. Drop Course (Triggers Waitlist Dequeue)\n"
             << "7. View Prerequisite Chain (Graph DFS)\n"
             << "8. Check Catalog for Prerequisite Cycles (DFS)\n"
             << "9. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            sys.displayCatalog(false);
        } else if (choice == 2) {
            sys.displayCatalog(true);
        } else if (choice == 3) {
            string id;
            cout << "Enter Course ID (e.g., CS2240): ";
            cin >> id;
            sys.searchCourse(id);
        } else if (choice == 4) {
            string sid;
            cout << "Enter Student ID (S1, S2, or S3): ";
            cin >> sid;
            sys.displayStudent(sid);
        } else if (choice == 5) {
            string sid, cid;
            cout << "Enter Student ID (S1, S2, S3): "; cin >> sid;
            cout << "Enter Course ID (e.g., CS2240): "; cin >> cid;
            sys.enrollStudent(sid, cid);
        } else if (choice == 6) {
            string sid, cid;
            cout << "Enter Student ID (S1, S2, S3): "; cin >> sid;
            cout << "Enter Course ID to drop: "; cin >> cid;
            sys.dropCourse(sid, cid);
        } else if (choice == 7) {
            string cid;
            cout << "Enter Course ID (e.g., CS3383): "; cin >> cid;
            cout << "Prerequisite chain for " << cid << ":\n";
            vector<string> visited;
            sys.graph.printChainDFS(cid, visited);
        } else if (choice == 8) {
            cout << "Checking catalog for circular prerequisites...\n";
            if (sys.graph.hasCycle()) {
                cout << "WARNING: Circular prerequisite loop detected!\n";
            } else {
                cout << "OK: No circular prerequisites in catalog.\n";
            }
            char test;
            cout << "Simulate a circular error (CS1120 -> CS3383) to test? (y/n): ";
            cin >> test;
            if (test == 'y' || test == 'Y') {
                sys.addPrereq("CS1120", "CS3383");
                cout << "Added bad prerequisite. Re-checking: "
                     << (sys.graph.hasCycle() ? "CYCLE DETECTED!" : "No cycle.") << "\n";
            }
        }
    }
    return 0;
}

/*
 * ============================================================================
 *  Student Record Management System using a Binary Search Tree (BST)
 *  1BAI303 - Data Structures and Applications | Capstone AAT
 * ============================================================================
 *  Core idea:
 *    - Every BST node holds ONE student record.
 *    - The USN (University Seat Number) is the KEY.
 *        USN smaller than node's USN  -> go LEFT
 *        USN larger  than node's USN  -> go RIGHT
 *        USN equal                    -> duplicate / found
 *    - The BST is written from scratch with pointers (no map/set/vector/list).
 *    - The CSV file is ONLY storage. All real work happens in the tree.
 *
 *  Compile :  g++ -std=c++11 -Wall -Wextra -o student_bst main.cpp
 *  Run     :  ./student_bst
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

// ----------------------------------------------------------------------------
//  Constants
// ----------------------------------------------------------------------------
const char* DATA_FILE = "students.csv";  // persistent storage file
const int NAME_MAX  = 23;                // max lengths keep the table aligned
const int DEPT_MAX  = 15;
const int EMAIL_MAX = 29;

// Thrown when the input stream ends (Ctrl+D / Ctrl+Z or piped input finishes)
// so that main() can free the tree and exit cleanly instead of looping forever.
struct InputEnded {};

// ----------------------------------------------------------------------------
//  1. DATA LAYER: student record and BST node
// ----------------------------------------------------------------------------
struct Student {
    string usn;        // unique key, e.g. 1BI24CS001
    string name;
    int    age;
    char   gender;     // 'M', 'F' or 'O'
    string department; // stored in UPPERCASE, e.g. CSE
    int    semester;   // 1..8
    double cgpa;       // 0.0..10.0
    string email;
    string phone;      // 10 digits, kept as string so nothing is lost
};

struct Node {
    Student data;      // the record stored in this node
    Node*   left;      // subtree of SMALLER USNs
    Node*   right;     // subtree of LARGER USNs

    Node(const Student& s) : data(s), left(nullptr), right(nullptr) {}
};

// ----------------------------------------------------------------------------
//  2. SMALL STRING UTILITIES
// ----------------------------------------------------------------------------
string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

string trim(const string& s) {
    size_t start = 0, end = s.size();
    while (start < end && isspace((unsigned char)s[start])) start++;
    while (end > start && isspace((unsigned char)s[end - 1])) end--;
    return s.substr(start, end - start);
}

// Strict number parsing: the WHOLE string must be a number ("12abc" is rejected)
bool parseInt(const string& s, int& out) {
    if (s.empty()) return false;
    char* endPtr;
    long v = strtol(s.c_str(), &endPtr, 10);
    if (*endPtr != '\0' || v < -1000000 || v > 1000000) return false;
    out = (int)v;
    return true;
}

bool parseDouble(const string& s, double& out) {
    if (s.empty()) return false;
    char* endPtr;
    double v = strtod(s.c_str(), &endPtr);
    if (*endPtr != '\0') return false;
    out = v;
    return true;
}

// ----------------------------------------------------------------------------
//  3. VALIDATION (each returns true when the value is acceptable)
// ----------------------------------------------------------------------------

// USN format: 1 digit, 2 letters, 2 digits, 2 letters, 3 digits (e.g. 1BI24CS001)
bool isValidUSN(const string& u) {
    if (u.size() != 10) return false;
    for (int i = 0; i < 10; i++) {
        unsigned char c = (unsigned char)u[i];
        bool wantDigit = (i == 0 || i == 3 || i == 4 || i >= 7);
        if (wantDigit ? !isdigit(c) : !isupper(c)) return false;
    }
    return true;
}

bool isValidName(const string& n) {
    if (n.size() < 2 || n.size() > (size_t)NAME_MAX) return false;
    for (size_t i = 0; i < n.size(); i++) {
        unsigned char c = (unsigned char)n[i];
        if (!isalpha(c) && c != ' ' && c != '.') return false;
    }
    return true;
}

bool isValidAge(int a)      { return a >= 16 && a <= 60; }
bool isValidGender(char g)  { return g == 'M' || g == 'F' || g == 'O'; }
bool isValidSemester(int s) { return s >= 1 && s <= 8; }
bool isValidCGPA(double c)  { return c >= 0.0 && c <= 10.0; }

bool isValidDepartment(const string& d) {
    if (d.size() < 2 || d.size() > (size_t)DEPT_MAX) return false;
    for (size_t i = 0; i < d.size(); i++) {
        unsigned char c = (unsigned char)d[i];
        if (!isalpha(c) && c != ' ') return false;
    }
    return true;
}

bool isValidEmail(const string& e) {
    if (e.size() < 5 || e.size() > (size_t)EMAIL_MAX) return false;
    size_t at = e.find('@');
    if (at == string::npos || at == 0 || e.find('@', at + 1) != string::npos) return false;
    size_t dot = e.find('.', at);
    if (dot == string::npos || dot == at + 1 || dot == e.size() - 1) return false;
    for (size_t i = 0; i < e.size(); i++)
        if (isspace((unsigned char)e[i]) || e[i] == ',') return false;
    return true;
}

// Indian mobile number: exactly 10 digits, first digit 6-9
bool isValidPhone(const string& p) {
    if (p.size() != 10 || p[0] < '6' || p[0] > '9') return false;
    for (size_t i = 0; i < p.size(); i++)
        if (!isdigit((unsigned char)p[i])) return false;
    return true;
}

// ----------------------------------------------------------------------------
//  4. INPUT HELPERS (loop until the user types something valid)
// ----------------------------------------------------------------------------
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw InputEnded();
    return trim(line);
}

int askInt(const string& prompt, int lo, int hi, const string& errMsg) {
    while (true) {
        int v;
        if (parseInt(readLine(prompt), v) && v >= lo && v <= hi) return v;
        cout << "  [ERROR] " << errMsg << "\n";
    }
}

// Returns "" if the user typed 0 (cancel)
string askUSN(const string& prompt) {
    while (true) {
        string u = toUpper(readLine(prompt));
        if (u == "0") return "";
        if (isValidUSN(u)) return u;
        cout << "  [ERROR] Invalid USN. Format: digit+2 letters+2 digits+2 letters+3 digits (e.g. 1BI24CS001).\n";
    }
}

string askName() {
    while (true) {
        string n = readLine("Name (letters/spaces/dots, 2-23 chars): ");
        if (isValidName(n)) return n;
        cout << "  [ERROR] Invalid name.\n";
    }
}

int askAge() {
    return askInt("Age (16-60): ", 16, 60, "Age must be a whole number between 16 and 60.");
}

char askGender() {
    while (true) {
        string g = toUpper(readLine("Gender (M/F/O): "));
        if (g.size() == 1 && isValidGender(g[0])) return g[0];
        cout << "  [ERROR] Enter M, F or O.\n";
    }
}

string askDepartment() {
    while (true) {
        string d = toUpper(readLine("Department (e.g. CSE, AIML, ECE): "));
        if (isValidDepartment(d)) return d;
        cout << "  [ERROR] Department must be 2-15 letters.\n";
    }
}

int askSemester() {
    return askInt("Semester (1-8): ", 1, 8, "Semester must be a whole number between 1 and 8.");
}

double askCGPA() {
    while (true) {
        double c;
        if (parseDouble(readLine("CGPA (0.0-10.0): "), c) && isValidCGPA(c)) return c;
        cout << "  [ERROR] CGPA must be a number between 0.0 and 10.0.\n";
    }
}

string askEmail() {
    while (true) {
        string e = readLine("Email: ");
        if (isValidEmail(e)) return e;
        cout << "  [ERROR] Invalid email (example: name@college.edu, max 29 chars).\n";
    }
}

string askPhone() {
    while (true) {
        string p = readLine("Phone (10 digits, starts with 6-9): ");
        if (isValidPhone(p)) return p;
        cout << "  [ERROR] Phone must be exactly 10 digits starting with 6, 7, 8 or 9.\n";
    }
}

// ----------------------------------------------------------------------------
//  5. DISPLAY HELPERS
// ----------------------------------------------------------------------------
void printTableHeader() {
    cout << left << setw(12) << "USN"   << setw(24) << "Name"  << setw(5) << "Age"
         << setw(4) << "Sex" << setw(16) << "Department" << setw(5) << "Sem"
         << setw(7) << "CGPA" << setw(30) << "Email" << "Phone" << "\n";
    cout << string(113, '-') << "\n";
}

void printStudentRow(const Student& s) {
    cout << left << setw(12) << s.usn   << setw(24) << s.name  << setw(5) << s.age
         << setw(4) << s.gender << setw(16) << s.department << setw(5) << s.semester
         << setw(7) << s.cgpa << setw(30) << s.email << s.phone << "\n";
}

void printStudentCard(const Student& s) {
    cout << "  USN        : " << s.usn        << "\n"
         << "  Name       : " << s.name       << "\n"
         << "  Age        : " << s.age        << "\n"
         << "  Gender     : " << s.gender     << "\n"
         << "  Department : " << s.department << "\n"
         << "  Semester   : " << s.semester   << "\n"
         << "  CGPA       : " << s.cgpa       << "\n"
         << "  Email      : " << s.email      << "\n"
         << "  Phone      : " << s.phone      << "\n";
}

// ----------------------------------------------------------------------------
//  6. BST CORE OPERATIONS (all written manually with pointers)
// ----------------------------------------------------------------------------

// ---- INSERT ----------------------------------------------------------------
// Walks down using the USN until it finds an empty (nullptr) spot, then makes a
// new node there. Returns the (possibly new) root of this subtree.
// 'inserted' becomes false if the USN already exists (duplicates rejected).
Node* insertStudent(Node* root, const Student& s, bool& inserted) {
    if (root == nullptr) {               // empty spot found -> create node
        inserted = true;
        return new Node(s);
    }
    int cmp = s.usn.compare(root->data.usn);
    if (cmp < 0)
        root->left = insertStudent(root->left, s, inserted);    // smaller -> left
    else if (cmp > 0)
        root->right = insertStudent(root->right, s, inserted);  // larger  -> right
    else
        inserted = false;                // equal -> duplicate, change nothing
    return root;
}

// ---- SEARCH ----------------------------------------------------------------
// Iterative search. At every node we discard one whole half of the tree.
// 'comparisons' counts nodes visited, which demonstrates the efficiency.
Node* searchStudent(Node* root, const string& usn, int& comparisons) {
    Node* cur = root;
    comparisons = 0;
    while (cur != nullptr) {
        comparisons++;
        int cmp = usn.compare(cur->data.usn);
        if (cmp == 0) return cur;                 // found
        cur = (cmp < 0) ? cur->left : cur->right; // go left or right
    }
    return nullptr;                               // reached nullptr -> not found
}

// ---- MIN / MAX -------------------------------------------------------------
// Smallest USN = keep going LEFT.  Largest USN = keep going RIGHT.
Node* findMinimum(Node* root) {
    if (root == nullptr) return nullptr;
    while (root->left != nullptr) root = root->left;
    return root;
}

Node* findMaximum(Node* root) {
    if (root == nullptr) return nullptr;
    while (root->right != nullptr) root = root->right;
    return root;
}

// ---- DELETE ----------------------------------------------------------------
// Three cases once the node is found:
//   1. Leaf (no children)   -> delete it, parent link becomes nullptr
//   2. One child            -> replace the node by its only child
//   3. Two children         -> copy the INORDER SUCCESSOR (smallest node in the
//                              right subtree) into this node, then delete the
//                              successor from the right subtree.
// Returns the new root of this subtree. 'deleted' tells the caller if it worked.
Node* deleteStudent(Node* root, const string& usn, bool& deleted) {
    if (root == nullptr) return nullptr;          // not found (deleted stays false)

    int cmp = usn.compare(root->data.usn);
    if (cmp < 0) {
        root->left = deleteStudent(root->left, usn, deleted);
    } else if (cmp > 0) {
        root->right = deleteStudent(root->right, usn, deleted);
    } else {
        deleted = true;                           // this is the node to remove

        if (root->left == nullptr && root->right == nullptr) {   // Case 1: leaf
            delete root;
            return nullptr;
        }
        if (root->left == nullptr) {                              // Case 2a: only right child
            Node* child = root->right;
            delete root;
            return child;
        }
        if (root->right == nullptr) {                             // Case 2b: only left child
            Node* child = root->left;
            delete root;
            return child;
        }
        // Case 3: two children
        Node* successor = findMinimum(root->right);
        string successorKey = successor->data.usn; // copy key BEFORE data is overwritten
        root->data = successor->data;              // successor's record moves up
        bool dummy = false;
        root->right = deleteStudent(root->right, successorKey, dummy); // remove old successor
    }
    return root;
}

// ---- TRAVERSALS (recursive) -------------------------------------------------
// Inorder   : Left, Node, Right  -> USNs in ASCENDING order
void inorderTraversal(Node* root) {
    if (root == nullptr) return;
    inorderTraversal(root->left);
    printStudentRow(root->data);
    inorderTraversal(root->right);
}

// Preorder  : Node, Left, Right  -> root first (used for saving the file)
void preorderTraversal(Node* root) {
    if (root == nullptr) return;
    printStudentRow(root->data);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

// Postorder : Left, Right, Node  -> children before parent (used by freeTree)
void postorderTraversal(Node* root) {
    if (root == nullptr) return;
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printStudentRow(root->data);
}

// ---- COUNTING / HEIGHT ------------------------------------------------------
// Number of nodes = 1 (this node) + nodes in left + nodes in right.
// One node = one student, so this is also the number of students.
int countStudents(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countStudents(root->left) + countStudents(root->right);
}

// Leaf = a node with no children
int countLeafNodes(Node* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return countLeafNodes(root->left) + countLeafNodes(root->right);
}

// Height counted in LEVELS: empty tree = 0, single node = 1.
int calculateHeight(Node* root) {
    if (root == nullptr) return 0;
    int lh = calculateHeight(root->left);
    int rh = calculateHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int countByDepartment(Node* root, const string& dept) {
    if (root == nullptr) return 0;
    int here = (root->data.department == dept) ? 1 : 0;
    return here + countByDepartment(root->left, dept) + countByDepartment(root->right, dept);
}

// Inorder walk that prints only the students of one department
void displayByDepartment(Node* root, const string& dept) {
    if (root == nullptr) return;
    displayByDepartment(root->left, dept);
    if (root->data.department == dept) printStudentRow(root->data);
    displayByDepartment(root->right, dept);
}

// ---- FREE MEMORY ------------------------------------------------------------
// Postorder: free both children first, THEN the node itself.
void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// ----------------------------------------------------------------------------
//  7. FILE HANDLING (CSV)  - storage only; the BST stays the main structure
// ----------------------------------------------------------------------------

// Writes nodes in PREORDER. Because the parent is written before its children,
// re-inserting the lines in file order rebuilds the SAME tree shape.
void writePreorder(ofstream& out, Node* root) {
    if (root == nullptr) return;
    const Student& s = root->data;
    out << s.usn << ',' << s.name << ',' << s.age << ',' << s.gender << ','
        << s.department << ',' << s.semester << ',' << s.cgpa << ','
        << s.email << ',' << s.phone << '\n';
    writePreorder(out, root->left);
    writePreorder(out, root->right);
}

bool saveToFile(Node* root) {
    ofstream out(DATA_FILE);
    if (!out.is_open()) return false;
    out << fixed << setprecision(2);
    out << "USN,Name,Age,Gender,Department,Semester,CGPA,Email,Phone\n";
    writePreorder(out, root);
    out.flush();
    return !out.fail();
}

// Splits a line on commas. Returns the number of fields found (max 'maxFields').
int splitCSV(const string& line, string fields[], int maxFields) {
    int count = 0;
    string current;
    for (size_t i = 0; i <= line.size(); i++) {
        if (i == line.size() || line[i] == ',') {
            if (count < maxFields) fields[count] = trim(current);
            count++;
            current.clear();
        } else {
            current += line[i];
        }
    }
    return count;
}

// Reads the file and inserts each valid record into the BST.
void loadFromFile(Node*& root) {
    ifstream in(DATA_FILE);
    if (!in.is_open()) {
        cout << "[INFO] No data file found. Starting with an empty database.\n";
        return;
    }

    string line;
    int loaded = 0, skippedBad = 0, skippedDup = 0, lineNo = 0;

    while (getline(in, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty()) continue;
        if (lineNo == 1 && line.compare(0, 4, "USN,") == 0) continue; // header

        string f[9];
        if (splitCSV(line, f, 9) != 9) { skippedBad++; continue; }

        Student s;
        int age, sem;
        double cgpa;
        s.usn = toUpper(f[0]);
        s.name = f[1];
        s.gender = f[3].size() == 1 ? (char)toupper((unsigned char)f[3][0]) : '?';
        s.department = toUpper(f[4]);
        s.email = f[7];
        s.phone = f[8];

        bool ok = parseInt(f[2], age) && parseInt(f[5], sem) && parseDouble(f[6], cgpa)
               && isValidUSN(s.usn) && isValidName(s.name) && isValidAge(age)
               && isValidGender(s.gender) && isValidDepartment(s.department)
               && isValidSemester(sem) && isValidCGPA(cgpa)
               && isValidEmail(s.email) && isValidPhone(s.phone);
        if (!ok) { skippedBad++; continue; }
        s.age = age; s.semester = sem; s.cgpa = cgpa;

        bool inserted = false;
        root = insertStudent(root, s, inserted);   // duplicates are rejected here
        if (inserted) loaded++; else skippedDup++;
    }

    if (loaded == 0 && skippedBad == 0 && skippedDup == 0)
        cout << "[INFO] Data file is empty. Starting with an empty database.\n";
    else
        cout << "[INFO] Loaded " << loaded << " record(s) from " << DATA_FILE
             << " (skipped: " << skippedBad << " invalid, " << skippedDup << " duplicate).\n";
}

// Saves and reports problems; called after every insert / update / delete
void autoSave(Node* root) {
    if (saveToFile(root)) cout << "  [SAVED] Changes written to " << DATA_FILE << ".\n";
    else cout << "  [WARNING] Could not write to " << DATA_FILE << "! Changes are NOT saved.\n";
}

// ----------------------------------------------------------------------------
//  8. MENU HANDLERS
// ----------------------------------------------------------------------------
void showMenu() {
    cout << "\n========== STUDENT RECORD MANAGEMENT SYSTEM ==========\n\n"
         << " 1. Insert Student Record\n"
         << " 2. Search Student by USN\n"
         << " 3. Update Student Record\n"
         << " 4. Delete Student Record\n"
         << " 5. Display All Students (Inorder)\n"
         << " 6. Display Preorder Traversal\n"
         << " 7. Display Postorder Traversal\n"
         << " 8. Find Minimum USN\n"
         << " 9. Find Maximum USN\n"
         << "10. Display Total Students\n"
         << "11. Display BST Height\n"
         << "12. Count Leaf Nodes\n"
         << "13. Search Students by Department\n"
         << "14. Save Records\n"
         << " 0. Exit\n\n"
         << "======================================================\n";
}

void handleInsert(Node*& root) {
    cout << "\n--- Insert Student ---\n";
    string usn = askUSN("USN (0 to cancel): ");
    if (usn.empty()) { cout << "  Cancelled.\n"; return; }

    int cmp;
    if (searchStudent(root, usn, cmp) != nullptr) {      // reject duplicates early
        cout << "  [ERROR] A student with USN " << usn << " already exists. Insert rejected.\n";
        return;
    }

    Student s;
    s.usn = usn;
    s.name = askName();
    s.age = askAge();
    s.gender = askGender();
    s.department = askDepartment();
    s.semester = askSemester();
    s.cgpa = askCGPA();
    s.email = askEmail();
    s.phone = askPhone();

    bool inserted = false;
    root = insertStudent(root, s, inserted);
    if (inserted) {
        cout << "  [SUCCESS] Student " << usn << " inserted into the BST.\n";
        autoSave(root);
    } else {
        cout << "  [ERROR] Duplicate USN. Insert rejected.\n";
    }
}

void handleSearch(Node* root) {
    cout << "\n--- Search Student ---\n";
    if (root == nullptr) { cout << "  The BST is empty.\n"; return; }
    string usn = askUSN("USN to search (0 to cancel): ");
    if (usn.empty()) { cout << "  Cancelled.\n"; return; }

    int comparisons;
    Node* found = searchStudent(root, usn, comparisons);
    int n = countStudents(root);
    if (found != nullptr) {
        cout << "  [FOUND]\n";
        printStudentCard(found->data);
    } else {
        cout << "  [NOT FOUND] No student with USN " << usn << ".\n";
    }
    cout << "  BST search used " << comparisons << " comparison(s); a linear search could need up to "
         << n << ". (Tree height = " << calculateHeight(root) << ")\n";
}

void handleUpdate(Node* root) {
    cout << "\n--- Update Student ---\n";
    if (root == nullptr) { cout << "  The BST is empty.\n"; return; }
    string usn = askUSN("USN to update (0 to cancel): ");
    if (usn.empty()) { cout << "  Cancelled.\n"; return; }

    int cmp;
    Node* node = searchStudent(root, usn, cmp);
    if (node == nullptr) { cout << "  [NOT FOUND] No student with USN " << usn << ".\n"; return; }

    cout << "  Current record:\n";
    printStudentCard(node->data);
    cout << "  (USN is the BST key and cannot be changed. To change it, delete and re-insert.)\n";

    bool changed = false;
    while (true) {
        cout << "\n  Which field to update?\n"
             << "   1. Name   2. Age   3. Gender   4. Department\n"
             << "   5. Semester   6. CGPA   7. Email   8. Phone   0. Done\n";
        int ch = askInt("  Choice: ", 0, 8, "Enter a number from 0 to 8.");
        if (ch == 0) break;
        switch (ch) {
            case 1: node->data.name       = askName();       break;
            case 2: node->data.age        = askAge();        break;
            case 3: node->data.gender     = askGender();     break;
            case 4: node->data.department = askDepartment(); break;
            case 5: node->data.semester   = askSemester();   break;
            case 6: node->data.cgpa       = askCGPA();       break;
            case 7: node->data.email      = askEmail();      break;
            case 8: node->data.phone      = askPhone();      break;
        }
        changed = true;
        cout << "  [SUCCESS] Field updated.\n";
    }
    if (changed) {
        cout << "  Updated record:\n";
        printStudentCard(node->data);
        autoSave(root);
    } else {
        cout << "  No changes made.\n";
    }
}

void handleDelete(Node*& root) {
    cout << "\n--- Delete Student ---\n";
    if (root == nullptr) { cout << "  The BST is empty. Nothing to delete.\n"; return; }
    string usn = askUSN("USN to delete (0 to cancel): ");
    if (usn.empty()) { cout << "  Cancelled.\n"; return; }

    int cmp;
    Node* node = searchStudent(root, usn, cmp);
    if (node == nullptr) { cout << "  [NOT FOUND] No student with USN " << usn << ". Nothing deleted.\n"; return; }

    // Tell the user which deletion case applies (helpful for demo / viva)
    const char* kind = (node->left && node->right) ? "two children (inorder successor used)"
                     : (node->left || node->right) ? "one child"
                     : "leaf node";
    cout << "  Record to delete (" << kind << "):\n";
    printStudentCard(node->data);

    string sure = toUpper(readLine("  Confirm delete? (Y/N): "));
    if (sure != "Y") { cout << "  Deletion cancelled.\n"; return; }

    bool deleted = false;
    root = deleteStudent(root, usn, deleted);
    if (deleted) {
        cout << "  [SUCCESS] Student " << usn << " deleted.\n";
        autoSave(root);
    }
}

void handleTraversal(Node* root, int type) {
    if (root == nullptr) { cout << "\n  The BST is empty.\n"; return; }
    if (type == 1) cout << "\n--- Inorder Traversal (Left, Node, Right) : ascending USN ---\n";
    if (type == 2) cout << "\n--- Preorder Traversal (Node, Left, Right) ---\n";
    if (type == 3) cout << "\n--- Postorder Traversal (Left, Right, Node) ---\n";
    printTableHeader();
    if (type == 1) inorderTraversal(root);
    if (type == 2) preorderTraversal(root);
    if (type == 3) postorderTraversal(root);
    cout << "Total: " << countStudents(root) << " student(s)\n";
}

void handleMinMax(Node* root, bool wantMin) {
    if (root == nullptr) { cout << "\n  The BST is empty.\n"; return; }
    Node* n = wantMin ? findMinimum(root) : findMaximum(root);
    cout << "\n--- " << (wantMin ? "Minimum" : "Maximum") << " USN ---\n";
    printStudentCard(n->data);
}

void handleTotals(Node* root) {
    int n = countStudents(root);
    cout << "\n--- Totals ---\n"
         << "  Total students : " << n << "\n"
         << "  Total BST nodes: " << n << "  (one node per student)\n";
}

void handleHeight(Node* root) {
    int n = countStudents(root);
    int h = calculateHeight(root);
    int best = 0;                                   // smallest possible height for n nodes
    while ((1L << best) - 1 < n) best++;
    cout << "\n--- BST Height ---\n"
         << "  Height (levels)           : " << h << "\n"
         << "  Best possible for " << n << " node(s): " << best << "\n";
    if (h > best + 2)
        cout << "  [NOTE] The tree is quite skewed, so operations are slower than O(log n).\n";
}

void handleDepartment(Node* root) {
    cout << "\n--- Search by Department ---\n";
    if (root == nullptr) { cout << "  The BST is empty.\n"; return; }
    string dept = askDepartment();
    int count = countByDepartment(root, dept);
    if (count == 0) {
        cout << "  No students found in department " << dept << ".\n";
        return;
    }
    printTableHeader();
    displayByDepartment(root, dept);
    cout << "Students in " << dept << ": " << count << "\n";
}

// ----------------------------------------------------------------------------
//  9. MAIN
// ----------------------------------------------------------------------------
int main() {
    cout << fixed << setprecision(2);
    Node* root = nullptr;           // empty tree: root points to nothing

    loadFromFile(root);             // rebuild BST from saved records

    try {
        bool running = true;
        while (running) {
            showMenu();
            int choice = askInt("Enter your choice (0-14): ", 0, 14,
                                "Invalid choice. Please enter a number from 0 to 14.");
            switch (choice) {
                case 1:  handleInsert(root);          break;
                case 2:  handleSearch(root);          break;
                case 3:  handleUpdate(root);          break;
                case 4:  handleDelete(root);          break;
                case 5:  handleTraversal(root, 1);    break;
                case 6:  handleTraversal(root, 2);    break;
                case 7:  handleTraversal(root, 3);    break;
                case 8:  handleMinMax(root, true);    break;
                case 9:  handleMinMax(root, false);   break;
                case 10: handleTotals(root);          break;
                case 11: handleHeight(root);          break;
                case 12: cout << "\n  Leaf nodes: " << countLeafNodes(root) << "\n"; break;
                case 13: handleDepartment(root);      break;
                case 14:
                    if (saveToFile(root)) cout << "\n  [SAVED] Records written to " << DATA_FILE << ".\n";
                    else cout << "\n  [ERROR] Could not write to " << DATA_FILE << ".\n";
                    break;
                case 0:  running = false;             break;
            }
        }
        cout << "\nGoodbye! All changes were saved automatically.\n";
    } catch (const InputEnded&) {
        cout << "\n[INFO] Input closed. Exiting safely.\n";
    }

    freeTree(root);                 // release every node (no memory leaks)
    root = nullptr;
    return 0;
}

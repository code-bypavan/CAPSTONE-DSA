# Student Record Management System using a Binary Search Tree (BST)

**Course:** 1BAI303 – Data Structures and Applications | **Capstone AAT** | III Semester, 2026–27
**Language:** C++ (C++11) | **Core data structure:** Binary Search Tree, written from scratch with pointers

---

## 1. Problem Statement
A college keeps thousands of student records. The office must quickly **add**, **find**, **update** and **remove** a student by USN, and must also be able to print all students **in sorted USN order**. A plain array or linked list makes search slow (O(n)) or keeps data unsorted. We need a structure that keeps records ordered *and* searches fast.

## 2. Objectives
- Implement a BST manually (node struct + pointers) with insert, search, update, delete (all 3 cases) and traversals.
- Use the **USN as the unique key** that decides each record's position in the tree.
- Persist records in a CSV file and rebuild the BST on start-up.
- Handle all edge cases: empty tree, duplicates, not found, invalid input, missing/empty/corrupt file.

## 3. Real-World Application
Student information systems, library membership databases and exam-seat lookups all need *fast lookup by a unique ID plus ordered listing*. This mini-project models that on a small scale.

## 4. Why BST? Why not other structures?
| Structure | Search by USN | Sorted listing | Why it was **not** chosen as the core |
|---|---|---|---|
| Unsorted array / linked list | O(n) | needs separate sort, O(n log n) | Slow search; no built-in ordering |
| Sorted array | O(log n) (binary search) | O(n) | Insert/delete need O(n) shifting |
| Hash table | O(1) average | **not ordered** | Cannot print in USN order, no min/max/range without extra work |
| **BST** | **O(log n) average** | **O(n) via inorder** | Fast search **and** free sorted order; insert/delete only change pointers |

The BST gives search, insert, delete *and* ordered output from one structure. Its weakness (skewing) is discussed in §8 and listed as a future enhancement (AVL tree).

## 5. Features
Insert, search (shows number of comparisons), update (USN locked), delete (leaf / one child / two children), inorder / preorder / postorder tables, minimum & maximum USN, total students & nodes, BST height, leaf count, department search, CSV auto-save after every change, input validation, graceful handling of bad files.

## 6. Technologies
C++11, `<iostream>`, `<fstream>`, `<iomanip>`, `<string>`. **No STL containers** (no vector/map/set/list) – `std::string` is used only for text fields. Tested with `g++` on Linux.

## 7. BST Structure
```cpp
struct Student { string usn, name; int age; char gender;
                 string department; int semester; double cgpa;
                 string email, phone; };

struct Node {
    Student data;   // one student record
    Node*   left;   // USNs smaller than this node
    Node*   right;  // USNs larger than this node
};
```
**How the USN decides the position** (`string::compare` on the USN):
- new USN < node's USN → go **left**
- new USN > node's USN → go **right**
- equal → duplicate, rejected

Example after inserting 050, 030, 070, 020, 040, 060, 080, 035 (prefix `1BI24CS`):
```
                 050
               /     \
            030       070
           /   \     /   \
        020    040  060  080
               /
            035
```
Inorder gives 020, 030, 035, 040, 050, 060, 070, 080 (sorted).

**Deletion cases:** (1) leaf → remove; (2) one child → child takes its place; (3) two children → copy the **inorder successor** (smallest node of right subtree) into the node, then delete the successor.

**File design:** records are saved in **preorder**, so reading the file top to bottom and inserting each line rebuilds exactly the same tree shape.

## 8. Operations and Time Complexity
n = number of nodes, h = height. Balanced tree: h ≈ log₂ n. Skewed tree: h = n.

| Operation | Average (balanced) | Worst (skewed) | Space (extra) |
|---|---|---|---|
| Insert | O(log n) | O(n) | O(h) recursion |
| Search | O(log n) | O(n) | O(1) iterative |
| Update (search + edit) | O(log n) | O(n) | O(1) |
| Delete | O(log n) | O(n) | O(h) recursion |
| Inorder / Preorder / Postorder | O(n) | O(n) | O(h) recursion |
| Find minimum / maximum | O(log n) | O(n) | O(1) |
| Calculate height | O(n) | O(n) | O(h) |
| Count nodes / leaf nodes | O(n) | O(n) | O(h) |
| Count by department | O(n) | O(n) | O(h) |
| Save / Load file | O(n) / O(n·h) | O(n) / O(n²) | O(h) |
| Free tree | O(n) | O(n) | O(h) |

**Average vs worst case:** if records arrive in random order the tree stays reasonably balanced and each step discards about half the remaining nodes → O(log n). If USNs are inserted already sorted (1BI24CS001, 002, 003 …) every node has only a right child, the tree becomes a linked list (**skewed**) and search/insert/delete become O(n). Menu option 11 shows the height next to the best possible height so this is visible in the demo. Self-balancing trees (AVL / Red-Black) fix this but are outside this project's scope.

**Space:** the tree uses O(n) memory (one node per student).

## 9. Compile and Run
```bash
g++ -std=c++11 -Wall -Wextra -o student_bst main.cpp
./student_bst            # Windows: student_bst.exe
```
Records are stored in `students.csv` in the folder you run the program from. Delete the file to start fresh.

## 10. Sample Run (real output from our test run)
```
USN         Name                    Age  Sex Department      Sem  CGPA   Email                         Phone
-----------------------------------------------------------------------------------------------------------------
1BI24CS020  Divya Nair              20   F   ECE             3    8.00   divya@college.edu             7012345678
1BI24CS030  Anita Sharma            20   F   AIML            3    9.10   anita@college.edu             9123456780
1BI24CS035  Pooja Gowda             19   F   CSE             3    8.80   pooja@college.edu             9444412345
1BI24CS040  Suresh B                21   M   CSE             3    9.00   suresh@college.edu            8899001122
1BI24CS050  Rahul Rao               19   M   CSE             3    8.50   rahul@college.edu             9876543210
Total: ...

  [NOT FOUND] No student with USN 1BI24CS099.
  BST search used 4 comparison(s); a linear search could need up to 9. (Tree height = 4)
```

## 11. Screenshots
> Replace these placeholders with your own screenshots before submission.
- `screenshots/01_menu.png` – main menu
- `screenshots/02_insert.png` – insertion and duplicate rejection
- `screenshots/03_search.png` – found / not found with comparison count
- `screenshots/04_traversals.png` – inorder, preorder, postorder
- `screenshots/05_delete.png` – the three deletion cases
- `screenshots/06_persistence.png` – records reloaded after restart

## 12. Team
| Name | USN | Role / Contribution |
|---|---|---|
| _(fill in)_ | _(fill in)_ | _(e.g. BST insert/search/traversals)_ |
| _(fill in)_ | _(fill in)_ | _(e.g. delete, update, validation)_ |
| _(fill in)_ | _(fill in)_ | _(e.g. file handling, README, testing)_ |

## 13. Limitations and Future Work
Plain BST can skew → AVL tree; recursion depth grows with height; CSV does not support commas inside fields (validation rejects them); single-user console app. Future: AVL balancing, range queries by USN, sort by CGPA via a second tree, GUI.

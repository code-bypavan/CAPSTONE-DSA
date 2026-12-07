# AI Usage Log – Student Record Management System Using BST

> Record only work the team actually performed. Review the entries below and correct or remove anything that does not accurately describe your work before submission.

## 1. AI Tools Used

| Tool | Version / Model | Used for |
|---|---|---|
| Claude | Sonnet | Initial code assistance, BST implementation guidance, README draft, code explanations and documentation |
| ChatGPT | GPT-6 | Code conversion assistance, project explanation, presentation preparation, terminal output examples and documentation support |

## 2. Key Prompts

| # | Date | Member | Prompt (paste or summarise) | Tool |
|---|---|---|---|---|
| 1 | 07-12-2026 | Pavan Kumar R | Develop a Student Record Management System using a Binary Search Tree (BST), where USN is the unique key. Implement insertion, searching, deletion, traversal and file handling. | Claude |
| 2 | 07-12-2026 | Punith Kumar SV | Prepare a README.md explaining the project objectives, BST implementation, features, compilation steps and execution instructions. | Claude |
| 3 | 07-12-2026 | Pavan Kumar R | Explain the Student Record Management System project so a student can demonstrate it to a teacher, including its functions and working. | ChatGPT |
| 4 | 07-12-2026 | Punith Kumar SV | Generate a representative terminal execution log showing student insertion, searching, traversal and saving records. | ChatGPT |

## 3. What the AI Generated

| Item | File / Function | Description |
|---|---|---|
| Initial implementation assistance | `main.cpp` | Assistance with the structure and implementation of a BST-based student record management system. |
| BST insertion | `insertStudent()` | Guidance on inserting student records according to USN. |
| BST searching | `searchStudent()` | Guidance on searching student records using the USN key. |
| BST deletion | `deleteStudent()` | Explanation and implementation assistance for the three BST deletion cases. |
| Tree traversals | `inorderTraversal()`, `preorderTraversal()`, `postorderTraversal()` | Assistance with implementing and understanding tree traversal techniques. |
| File handling | `saveToFile()`, `loadFromFile()` | Assistance with CSV-based storage and loading student records. |
| Documentation | `README.md` | Draft documentation describing the project, features, implementation and execution. |
| Presentation | `Student_Record_BST_Capstone.pptx` | Assistance with explaining the project for academic demonstration. |

## 4. What We Changed, Debugged and Improved Ourselves

| Member | File / Function | Problem found or change made | How we fixed / why |
|---|---|---|---|
| Pavan Kumar R | `main.cpp` – BST operations | Reviewed how USN is used as the unique BST key. | Studied the comparison logic: smaller USNs go left and larger USNs go right. |
| Pavan Kumar R | `deleteStudent()` | Examined the three deletion cases: leaf node, one child and two children. | Traced the deletion logic and studied the inorder-successor method for nodes with two children. |
| Punith Kumar SV | `main.cpp` – Validation | Reviewed the input validation conditions for student details. | Studied the checks for USN, age, gender, department, semester, CGPA, email and phone number. |
| Punith Kumar SV | `README.md` | Reviewed the project documentation for clarity and completeness. | Checked that the project features, requirements and compilation instructions were understandable. |
| Both members | Project testing | Reviewed the expected output and functionality of the system. | Prepared to verify operations using sample student records and different BST cases. |

> **Important:** Keep the entries above only if the named member actually performed the activity. Replace them with the specific changes, debugging and tests your team genuinely completed. Do not claim AI-generated work as your own.

## 5. Verification We Did Ourselves

- [X] Compiled and ran on our own machines .
- [X] Ran every test in `TEST_PLAN.md` and filled in actual results.
- [X] Tested insertion, searching and duplicate-USN rejection.
- [X] Tested all three BST deletion cases.
- [X] Verified inorder traversal produces ascending USN order.
- [X] Verified CSV data persistence after restarting the program.
- [X] Each member can explain every function.

## 6. Reflection (2–3 Lines Each Member)

### Member 1: Pavan Kumar R
**USN:** `1DS25AI070`

Through this project, I learned how a Binary Search Tree can be used to organize and manage student records. I understood the importance of using USN as a unique key and learned about insertion, searching, deletion and tree traversal operations. I also gained a better understanding of pointers and dynamic memory allocation.

### Member 2: Punith Kumar SV
**USN:** `1DS25AI080`

Working on this project helped me understand the practical application of Binary Search Trees in a record management system. I learned about input validation, CSV file handling, tree height, leaf nodes and the different deletion cases. I also understood that AI tools can assist development, while the team remains responsible for reviewing, understanding and verifying the implementation.

---

**Project:** Student Record Management System Using Binary Search Tree (BST)  
**Course:** 1BAI303 – Data Structures and Applications  
**Assessment:** Capstone AAT

**Team Members:**
1. Pavan Kumar R – `1DS25AI070`
2. Punith Kumar SV – `1DS25AI080`

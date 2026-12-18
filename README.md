# CS 300 Course Catalog Planner

C++ Binary Search Tree (BST) implementation (`Project2.cpp`) for loading academic advising course records from a CSV file, printing the catalog in ascending alphanumeric order, and looking up individual courses with their prerequisites.

## Artifact
- **[Course Catalog Planner (`Project2.cpp`)](Project2.cpp)** — Implements `CourseBST` (insert, search, in-order traversal, `clear`, and destructor cleanup), CSV parsing with `trim` and `toUpper`, prerequisite resolution, menu input validation, and `dataLoaded` guards.

## Reflection
What was the problem you were solving in the projects for this course?
The project focused on building an advising utility that reads course catalog records from a CSV file, tolerates basic formatting issues, displays all courses in ascending alphanumeric order, and lets advisors look up a specific course along with its prerequisite titles.

How did you approach the problem? Consider why data structures are important to understand.
I used a Binary Search Tree keyed by normalized course number for sorted in-order traversal and efficient logarithmic lookups. Data structures matter because they balance lookup speed, memory, and sorting.

How did you overcome any roadblocks you encountered while going through the activities or project?
The main roadblocks centered on messy CSV input, invalid menu entries, and uninitialized reads before data was loaded. I handled those with trim and toUpper normalization, warnings for malformed lines, cin recovery on non-numeric input, dataLoaded and isEmpty() guards on options 2 and 3, and explicit clear() / destructor cleanup in CourseBST.

How has your work on this project expanded your approach to designing software and developing programs?
It reinforced planning around data ownership, edge cases, and failure modes—such as missing files, empty catalogs, and invalid user input—before treating a feature as complete.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
Separating CourseBST operations, prerequisite display (printCourseDetails), file loading (loadCoursesFromFile), and menu handling keeps each responsibility isolated, making the code easier to read, debug, and extend.

---
*Developed as part of Computer Science coursework.*

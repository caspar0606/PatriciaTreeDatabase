# Dictionary Data Structures in C (Linked List & Patricia Tree)

This project explores two approaches to building a **dictionary (key–value store)** in C:  
- A **linked list** implementation, simple and straightforward.  
- A **Patricia tree** (compressed trie), more complex but highly efficient for string keys.  

Both implementations are used to store and search a large dataset of address records, and performance is compared through test datasets and complexity analysis.

---

## 📖 Overview

The program loads a dataset of addresses (35 fields per record), stores them in either a **linked list** or a **Patricia tree**, and supports searching based on query files.  

- **Linked List**: maintains the order of insertion; easy to implement, but linear-time searches.  
- **Patricia Tree**: a space-optimized prefix tree; provides much faster lookups for large datasets.  

This project includes a **complexity report** and **benchmark results** comparing the two approaches.

---

## ✨ Features
- Dictionary of address records stored as custom `struct` types.  
- Two interchangeable backends:
  - Linked List
  - Patricia Tree  
- Efficient string handling with dynamic allocation.  
- Input datasets read once, output preserved exactly.  
- Tested on small and large input datasets.  
- Complexity analysis of time and space performance.  

---

## 📂 Repository Structure
```text
.
├── src/
│   ├── dict1.c        # Linked list dictionary
│   ├── dict2.c        # Patricia tree dictionary
│   ├── dict.h         # Dictionary header
│   ├── main.c         # Main driver
│   └── ...
├── tests/
│   ├── dataset_small.in
│   ├── dataset_large.in
│   ├── queries.in
│   └── expected_outputs/
├── complexity_report.pdf
├── Makefile
└── README.md
```

## ⚙️ Building & Running

To build and run the project:

# Build the linked list version
```bash
make dict2
./dict1 1 dataset.csv output.txt
```

# Build the Patricia tree version
```bash
make dict2
./dict2 2 dataset.csv output.txt
```

## 🧪 Testing & Analysis

Includes input datasets and query files in tests/.

Produces deterministic outputs for validation.

Performance measurements and complexity discussion are provided in complexity_report.pdf.

## 📊 Why This Project?

This project is a hands-on exploration of data structure design trade-offs:

Linked list: easy to implement, but O(n) search.

Patricia tree: more complex, but enables efficient string-based dictionary lookups.

It’s a practical demonstration of how choosing the right data structure can dramatically affect program performance.

### Project Artifacts

#### CSV Parser (`CSVparser.hpp` and `CSVparser.cpp`)

Defines the `csv` namespace, `csv::Error` exception class, `csv::Row` record representation, and `csv::Parser` class to read file or string input, parse headers and quoted comma-separated fields, access rows/columns or typed values, modify/add/delete rows, and sync changes back to a file[cite: 1, 2, 5, 6].

#### Vector Sorting Application (`VectorSorting.cpp`)

Implements the `Bid` data model, `loadBids()` CSV loader and currency-stripping `strToDouble()` helper, `displayBid()` output formatter, interactive `getBid()` input helper, `selectionSort()`, `partition()` / `quickSort()`, and the menu-driven `main()` loop with `clock()` timing[cite: 3, 4].

### Skills Demonstrated

- C++ Programming & STL (`std::vector`, `std::string`, streams, templates)[cite: 1, 2, 3, 4, 5, 6]
- Sorting Algorithms (Selection Sort and Quick Sort)[cite: 3, 4]
- CSV File Parsing & Exception Handling[cite: 1, 2, 3, 4, 5, 6]
- Algorithm Performance Timing & Edge-Case Guarding[cite: 3, 4]
- Modular Code Organization (Header/Implementation Separation)[cite: 1, 2, 3, 4, 5, 6]

### Learning Outcomes

This project strengthened my understanding of:

- Working with `std::vector` collections and custom structs in C++[cite: 3, 4]
- Implementing and comparing Selection Sort and Quick Sort on real dataset records[cite: 3, 4]
- Parsing CSV data safely and handling malformed rows or missing files[cite: 1, 2, 3, 4, 5, 6]
- Measuring runtime performance using `clock()` ticks and seconds[cite: 3, 4]
- Preventing unsigned underflow and out-of-bounds sorting edge cases[cite: 3, 4]

## Author

Krystal Brown  
Computer Science Student  
Southern New Hampshire University

#include <iostream>
#include <string>
#include <cctype>
#include <memory>
#include <vector>
#include <algorithm>

#include "Book.h"
#include "HardcopyBook.h"
#include "EBook.h"

// ---------- Helpers ----------
static std::string normalize(const std::string& s) {
    std::string out; out.reserve(s.size());
    for (unsigned char c : s) if (std::isalnum(c)) out.push_back(static_cast<char>(std::toupper(c)));
    return out;
}

static std::string trim(const std::string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

static std::string toLower(std::string s) {
    for (auto& ch : s) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return s;
}

static void println(const std::string& s) {
    std::cout << s; std::cout << '\n';
}

// === Validation utilities ===
static bool isAllDigits(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) if (!std::isdigit(c)) return false;
    return true;
}

static std::string digitsOnly(const std::string& s) {
    std::string out; out.reserve(s.size());
    for (unsigned char c : s) if (std::isdigit(c)) out.push_back(static_cast<char>(c));
    return out;
}

static bool isValidIsbn(const std::string& s) {
    std::string d = digitsOnly(s);
    return d.size() == 10 || d.size() == 13; // format-only check (no checksum)
}

static bool parseYmd(const std::string& s, int& y, int& m, int& d) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    auto is4 = [](const std::string& t) { return t.size() == 4 && isAllDigits(t); };
    auto is2 = [](const std::string& t) { return t.size() == 2 && isAllDigits(t); };
    std::string ys = s.substr(0, 4), ms = s.substr(5, 2), ds = s.substr(8, 2);
    if (!is4(ys) || !is2(ms) || !is2(ds)) return false;
    try {
        y = std::stoi(ys); m = std::stoi(ms); d = std::stoi(ds);
    }
    catch (...) { return false; }
    if (m < 1 || m > 12) return false;
    auto isLeap = [](int Y) { return (Y % 4 == 0 && Y % 100 != 0) || (Y % 400 == 0); };
    int dim[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    int days = dim[m]; if (m == 2 && isLeap(y)) days = 29;
    if (d < 1 || d > days) return false;
    return true;
}

static bool dateLE(const std::string& a, const std::string& b) {
    // Compare two valid YYYY-MM-DD strings lexicographically
    return a <= b;
}

// === Prompt helpers ===
static bool askYesNo(const std::string& prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line; if (!std::getline(std::cin, line)) return false; // default false on EOF
        if (!line.empty()) {
            unsigned char ch = static_cast<unsigned char>(line[0]);
            ch = static_cast<unsigned char>(std::tolower(ch));
            if (ch == 'y') return true;
            if (ch == 'n') return false;
        }
        println("Please enter 'y' or 'n'.");
    }
}

static std::string askNonEmpty(const std::string& prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line; if (!std::getline(std::cin, line)) return std::string{};
        // trim simple whitespace at ends
        size_t first = line.find_first_not_of(" \t\r\n");
        size_t last = line.find_last_not_of(" \t\r\n");
        std::string out = (first == std::string::npos) ? std::string{} : line.substr(first, last - first + 1);
        if (!out.empty()) return out;
        println("This field cannot be empty. Please try again.");
    }
}

static std::string askIsbn() {
    for (;;) {
        std::string s = askNonEmpty("ISBN             : ");
        if (isValidIsbn(s)) return s;
        println("Invalid ISBN. Enter 10 or 13 digits (hyphens/spaces are OK).");
    }
}

static std::string askDate(const std::string& prompt) {
    for (;;) {
        std::string s = askNonEmpty(prompt);
        int y, m, d; if (parseYmd(s, y, m, d)) return s;
        println("Invalid date. Use YYYY-MM-DD and a real calendar date.");
    }
}

static std::string askNumber(const std::string& prompt) {
    for (;;) {
        std::string s = askNonEmpty(prompt);
        std::string t = trim(s);
        if (isAllDigits(t)) return t;
        println("Invalid number. Use digits only.");
    }
}

static char askTypeHE(const std::string& prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line; if (!std::getline(std::cin, line)) return 'H';
        if (!line.empty()) {
            unsigned char ch = static_cast<unsigned char>(std::toupper(static_cast<unsigned char>(line[0])));
            if (ch == 'H' || ch == 'E') return static_cast<char>(ch);
        }
        println("Please enter 'H' for Hardcopy or 'E' for E-Book.");
    }
}

static Book::Ptr createBookInteractive(int index) {
    std::cout << '\n';
    std::cout << "--- Enter details for Book #"; std::cout << index; std::cout << " ---"; std::cout << '\n';

    char type = askTypeHE("Type [H]ardcopy / [E]-book: ");
    std::string title = askNonEmpty("Title            : ");
    std::string author = askNonEmpty("Author           : ");
    std::string isbn = askIsbn();
    std::string dateAdd = askDate("Date Added (YYYY-MM-DD): ");
    bool available = askYesNo("Currently available? (y/n): ");

    if (type == 'H') {
        std::string shelf = askNumber("Shelf Number     : ");
        return Book::Ptr(new HardcopyBook(title, author, isbn, available, dateAdd, shelf));
    }
    else {
        std::string licenseEnd = askDate("License End Date (YYYY-MM-DD): ");
        if (!dateLE(dateAdd, licenseEnd)) {
            println("Error: License end date cannot be earlier than date added.");
            // re-prompt until valid order
            do { licenseEnd = askDate("License End Date (YYYY-MM-DD): "); } while (!dateLE(dateAdd, licenseEnd));
        }
        return Book::Ptr(new EBook(title, author, isbn, available, dateAdd, licenseEnd));
    }
}

// Find a book by ISBN in the collection; returns shared_ptr or nullptr
static Book::Ptr findByIsbn(const Book::Index& books, const std::string& query) {
    auto key = normalize(query);
    for (const auto& p : books) if (normalize(p->getISBN()) == key) return p;
    return nullptr;
}

static void showMenu() {
    std::cout << '\n';
    println("=== MENU ===");
    println("1) Add a new book");
    println("2) Search a book (by ISBN)");
    println("3) Sort books by ISBN");
    println("0) Exit");
}

static void testInnitWithCorrectInfo() {
    // Initialize correct books' info
    auto corret1 = Book::Ptr(new HardcopyBook("Book1", "author1", "1234567890", true, "2018-03-01", "1"));
    auto corret2 = Book::Ptr(new HardcopyBook("Book2", "author1", "3215649875", true, "2021-05-06", "2"));
    auto corret3 = Book::Ptr(new EBook("Book3", "author2", "2145693254", false, "2025-01-02","2025-01-01"));

    std::cout << "----- Correct books' info ---------: \n";
    corret1->displayBookDetails();
    std::cout << "------------------------------------ \n";
    corret2->displayBookDetails();
    std::cout << "------------------------------------ \n";
    corret3->displayBookDetails();
    std::cout << "------------------------------------ \n";
}

static void testInnitWithIncorrectInfo() {
    // Initialize incorrect books' info
    auto incorret1 = Book::Ptr(new HardcopyBook("Book4", "author3", "fsdfasd", false, "1-215-3254", "xx"));
    auto incorret2 = Book::Ptr(new HardcopyBook("Book5", "author3", "isbn", false, "25/25/2000", "xx"));
    auto incorret3 = Book::Ptr(new EBook("Book6", "author4", "55555", false, "", "1235-12-23"));

    std::cout << "----- Incorrect books' info ---------: \n";
    incorret1->displayBookDetails();
    std::cout << "------------------------------------ \n";
    incorret2->displayBookDetails();
    std::cout << "------------------------------------ \n";
    incorret3->displayBookDetails();
    std::cout << "------------------------------------ \n";
}

int main() {

    // Testings
    testInnitWithCorrectInfo();
    std::cout << "\n";
    testInnitWithIncorrectInfo();

    Book::Index library; // start empty; fill from user input

    // --- Initialize books from user input ---
    std::cout << "How many books to input? (default 5): ";
    std::string countLine; std::getline(std::cin, countLine);
    int count = 5;
    try { if (!countLine.empty()) count = std::max(1, std::stoi(countLine)); }
    catch (...) { /* keep default */ }

    for (int i = 1; i <= count; ++i) {
        auto b = createBookInteractive(i);
        if (b) library.push_back(std::move(b));
    }

    // Optional: keep the library sorted by ISBN for faster visual scanning
    //Book::sortBookData(library);

    // Show a summary of what we loaded
    std::cout << '\n';
    std::cout << "=== Loaded "; std::cout << library.size(); std::cout << " book(s) ==="; std::cout << '\n';
    for (const auto& p : library) { p->displayBookDetails(); std::cout << '\n'; }

    // --- Numbered options loop ---
    for (;;) {
        showMenu();
        std::cout << "> Enter choice: ";
        std::string choice; if (!std::getline(std::cin, choice)) break; // EOF
        choice = trim(choice);
        if (choice.empty()) continue;
        char ch = choice[0];

        if (ch == '0') break;

        switch (ch) {
        case '1': { // Add a new book
            auto b = createBookInteractive(static_cast<int>(library.size()) + 1);
            if (b) {
                library.push_back(std::move(b));
                println("New book added.");
            }
            break;
        }
        case '2': { // Search a book by ISBN
            std::string q = askNonEmpty("Enter ISBN to search: ");
            auto book = findByIsbn(library, q);
            if (!book) {
                println("Book not found.");
            }
            else {
                std::cout << '\n';
                println("-- Book found --");
                book->displayBookDetails();
            }
            break;
        }
        case '3': { // Sort books by ISBN
            Book::sortBookData(library);
            println("Books sorted by ISBN.");
            for (const auto& p : library) { p->displayBookDetails(); std::cout << '\n'; }
            break;
        }
        default:
            println("Unknown option. Please choose 1, 2, 3, or 0.");
        }
    }

    println("Goodbye.");
    return 0;
}

#include "Book.h"
#include <algorithm>
#include <cctype>

namespace {
    // file-local helper to normalize ISBN (remove non-alnum, uppercase)
    std::string normalizeIsbn(const std::string& s) {
        std::string out; out.reserve(s.size());
        for (unsigned char c : s) {
            if (std::isalnum(c)) out.push_back(static_cast<char>(std::toupper(c)));
        }
        return out;
    }
}

Book::Book(std::string title,
    std::string author,
    std::string isbn,
    bool available,
    std::string dateAdd)
    : title_(std::move(title)),
    author_(std::move(author)),
    isbn_(std::move(isbn)),
    available_(available),
    dateAdd_(std::move(dateAdd)) {
}

Book::~Book() = default;

void Book::setBookDetails(const std::string& title,
    const std::string& author,
    const std::string& isbn,
    bool available,
    const std::string& dateAdd) {
    title_ = title; author_ = author; isbn_ = isbn; available_ = available; dateAdd_ = dateAdd;
}

bool Book::borrowBook() {
    if (available_) { available_ = false; return true; }
    return false;
}

bool Book::returnBook() {
    if (!available_) { available_ = true; return true; }
    return false;
}

void Book::sortBookData(Index& books) {
    std::sort(books.begin(), books.end(), [](const Ptr& a, const Ptr& b) {
        return normalizeIsbn(a->getISBN()) < normalizeIsbn(b->getISBN());
        });
}
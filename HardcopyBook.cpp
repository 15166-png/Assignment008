#include "HardcopyBook.h"
#include <iostream>

HardcopyBook::HardcopyBook(std::string title,
    std::string author,
    std::string isbn,
    bool available,
    std::string dateAdd,
    std::string shelfNumber)
    : Book(std::move(title), std::move(author), std::move(isbn), available, std::move(dateAdd)),
    shelfNumber_(std::move(shelfNumber)) {
}

void HardcopyBook::setShelfNumber(std::string shelf) { shelfNumber_ = std::move(shelf); }
const std::string& HardcopyBook::getShelfNumber() const { return shelfNumber_; }

void HardcopyBook::displayBookDetails() const {
    std::cout << "Title       : " << (title_.empty() ? "-" : title_) << "\n"
        << "Author      : " << (author_.empty() ? "-" : author_) << "\n"
        << "ISBN        : " << (isbn_.empty() ? "-" : isbn_) << "\n"
        << "Availability: " << (available_ ? "Available" : "Borrowed") << "\n"
        << "Date Added  : " << (dateAdd_.empty() ? "-" : dateAdd_) << "\n"
        << "Shelf No.   : " << (shelfNumber_.empty() ? "-" : shelfNumber_) << "\n";
}
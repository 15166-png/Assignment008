#include "EBook.h"
#include <iostream>

EBook::EBook(std::string title,
    std::string author,
    std::string isbn,
    bool available,
    std::string dateAdd,
    std::string licenseEndDate)
    : Book(std::move(title), std::move(author), std::move(isbn), available, std::move(dateAdd)),
    licenseEndDate_(std::move(licenseEndDate)) {
}

void EBook::setLicenseEndDate(std::string d) { licenseEndDate_ = std::move(d); }
const std::string& EBook::getLicenseEndDate() const { return licenseEndDate_; }

void EBook::displayBookDetails() const {
    std::cout << "Title       : " << (title_.empty() ? "-" : title_) << "\n"
        << "Author      : " << (author_.empty() ? "-" : author_) << "\n"
        << "ISBN        : " << (isbn_.empty() ? "-" : isbn_) << "\n"
        << "Availability: " << (available_ ? "Available" : "Borrowed") << "\n"
        << "Date Added  : " << (dateAdd_.empty() ? "-" : dateAdd_) << "\n"
        << "License End : " << (licenseEndDate_.empty() ? "-" : licenseEndDate_) << "\n";
}
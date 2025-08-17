#pragma once
#include "Book.h"
#include <string>

class EBook : public Book {
public:
    using Book::Book; // inherit base constructors (optional convenience)

    EBook(std::string title,
        std::string author,
        std::string isbn,
        bool available,
        std::string dateAdd,
        std::string licenseEndDate);

    void setLicenseEndDate(std::string d);
    const std::string& getLicenseEndDate() const;

    void displayBookDetails() const override;

private:
    std::string licenseEndDate_;
};

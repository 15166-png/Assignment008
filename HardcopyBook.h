#pragma once
#include "Book.h"
#include <string>

class HardcopyBook : public Book {
public:
    using Book::Book; // inherit base constructors (optional convenience)

    HardcopyBook(std::string title,
        std::string author,
        std::string isbn,
        bool available,
        std::string dateAdd,
        std::string shelfNumber);

    void setShelfNumber(std::string shelf);
    const std::string& getShelfNumber() const;

    void displayBookDetails() const override;

private:
    std::string shelfNumber_;
};

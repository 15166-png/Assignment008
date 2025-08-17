#pragma once
#include <string>
#include <vector>
#include <memory>

class Book {
public:
    using Ptr = std::shared_ptr<Book>;
    using Index = std::vector<Ptr>; // collection of mixed books

    Book(std::string title,
        std::string author,
        std::string isbn,
        bool available = true,
        std::string dateAdd = {});
    virtual ~Book();

    void setBookDetails(const std::string& title,
        const std::string& author,
        const std::string& isbn,
        bool available,
        const std::string& dateAdd);

    virtual void displayBookDetails() const = 0; // subclass prints extras

    bool borrowBook();
    bool returnBook();

    // getters
    const std::string& getTitle()   const { return title_; }
    const std::string& getAuthor()  const { return author_; }
    const std::string& getISBN()    const { return isbn_; }
    bool               isAvailable()const { return available_; }
    const std::string& getDateAdd() const { return dateAdd_; }

    // sort a mixed collection by normalized ISBN
    static void sortBookData(Index& books);

protected:
    std::string title_;
    std::string author_;
    std::string isbn_;
    bool        available_ = true;
    std::string dateAdd_;
};

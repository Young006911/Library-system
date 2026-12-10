#pragma once
#include <string>
#include <vector>

#include "BookResource.h"

class Library {
public:
    explicit Library(const std::string& name);
    ~Library();

    bool add(BookResource* resource);
    BookResource* find(const std::string& isbn) const;
    bool remove(const std::string& isbn);

    void showAll() const;
    int getCount() const;
    double totalFine(int overdueDays) const;

    const std::vector<BookResource*>& getItems() const;
    void clear();

private:
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    std::string name_;
    std::vector<BookResource*> items_;
};

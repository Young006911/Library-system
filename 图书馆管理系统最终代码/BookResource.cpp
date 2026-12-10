#include "BookResource.h"

#include <cctype>
#include <iostream>

BookResource::BookResource()
    : isbn_("0000000000000"), title_("未命名资源"),
      publisher_("未知出版社"), available_(true) {}

BookResource::BookResource(const std::string& isbn, const std::string& title,
                           const std::string& publisher)
    : isbn_("0000000000000"), title_("未命名资源"),
      publisher_("未知出版社"), available_(true) {
    setIsbn(isbn);
    setTitle(title);
    setPublisher(publisher);
}

BookResource::~BookResource() {}

bool BookResource::setIsbn(const std::string& isbn) {
    if (!isValidIsbn(isbn)) return false;
    isbn_ = isbn;
    return true;
}

bool BookResource::setTitle(const std::string& title) {
    if (title.empty()) return false;
    title_ = title;
    return true;
}

bool BookResource::setPublisher(const std::string& publisher) {
    if (publisher.empty()) return false;
    publisher_ = publisher;
    return true;
}

void BookResource::setAvailable(bool available) { available_ = available; }

std::string BookResource::getIsbn() const { return isbn_; }
std::string BookResource::getTitle() const { return title_; }
std::string BookResource::getPublisher() const { return publisher_; }
bool BookResource::isAvailable() const { return available_; }

bool BookResource::borrow() {
    if (!available_) return false;
    available_ = false;
    return true;
}

bool BookResource::giveBack() {
    if (available_) return false;
    available_ = true;
    return true;
}

void BookResource::showBase() const {
    std::cout << "  [" << typeName() << "] ISBN: " << isbn_//typeName() 是虚函数（虚函数调用）
              << " | 名称: " << title_
              << " | 出版社: " << publisher_
              << " | " << (available_ ? "在馆可借" : "已借出") << "\n";
}

bool BookResource::isValidIsbn(const std::string& isbn) {
    if (isbn.size() != 13) return false;
    int sum = 0;
    for (int i = 0; i < 13; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(isbn[i]))) return false;
        int digit = isbn[i] - '0';
        sum += (i % 2 == 0) ? digit : digit * 3;
    }
    return sum % 10 == 0;
}

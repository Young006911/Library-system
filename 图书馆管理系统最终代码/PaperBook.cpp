#include "PaperBook.h"

#include <iomanip>
#include <iostream>

int PaperBook::liveCount_ = 0;

PaperBook::PaperBook() : BookResource(), author_("佚名"), pages_(1), price_(0.0) {
    ++liveCount_;
}

PaperBook::PaperBook(const std::string& isbn, const std::string& title,
                     const std::string& publisher, const std::string& author,
                     int pages, double price)
    : BookResource(isbn, title, publisher), author_("佚名"), pages_(1), price_(0.0) {
    setAuthor(author);
    setPages(pages);
    setPrice(price);
    ++liveCount_;
}

PaperBook::~PaperBook() { --liveCount_; }

bool PaperBook::setAuthor(const std::string& author) {
    if (author.empty()) return false;
    author_ = author;
    return true;
}

bool PaperBook::setPages(int pages) {
    if (pages <= 0 || pages > 100000) return false;
    pages_ = pages;
    return true;
}

bool PaperBook::setPrice(double price) {
    if (price < 0.0 || price > 100000.0) return false;
    price_ = price;
    return true;
}

std::string PaperBook::getAuthor() const { return author_; }
int PaperBook::getPages() const { return pages_; }
double PaperBook::getPrice() const { return price_; }

std::string PaperBook::typeName() const { return "一般图书"; }

void PaperBook::show() const {
    showBase();
    std::cout << "         作者: " << author_ << " | 页数: " << pages_
              << " | 价格: " << std::fixed << std::setprecision(2) << price_
              << " 元 | 逾期罚款: " << finePerDay() << " 元/天\n";
}

double PaperBook::finePerDay() const { return 0.5; }

int PaperBook::getLiveCount() { return liveCount_; }

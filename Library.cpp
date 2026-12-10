#include "Library.h"

#include <iostream>

Library::Library(const std::string& name) : name_(name) {}

Library::~Library() { clear(); }

bool Library::add(BookResource* resource) {
    if (resource == nullptr) return false;
    if (find(resource->getIsbn()) != nullptr) return false;
    items_.push_back(resource);     
    return true;
}

BookResource* Library::find(const std::string& isbn) const {
    for (BookResource* p : items_)
        if (p->getIsbn() == isbn) return p;
    return nullptr;
}

bool Library::remove(const std::string& isbn) {
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if ((*it)->getIsbn() == isbn) {
            delete *it;             
            items_.erase(it);     
            return true;
        }
    }
    return false;
}

void Library::showAll() const {
    std::cout << "===== " << name_ << " 资源清单（共 " << items_.size()
              << " 项）=====\n";
	for (BookResource* p : items_) p->show();   //虚函数调用，动态绑定
}

int Library::getCount() const { return static_cast<int>(items_.size()); }

double Library::totalFine(int overdueDays) const {
    double sum = 0.0;
	for (BookResource* p : items_) sum += p->finePerDay() * overdueDays;  //虚函数调用，动态绑定
    return sum;
}

const std::vector<BookResource*>& Library::getItems() const { return items_; }

void Library::clear() {
    for (BookResource* p : items_) delete p;  
    items_.clear();                             
}

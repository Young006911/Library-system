#include "Student.h"

#include <iomanip>
#include <iostream>

namespace {
const int kLoanDays = 30;
}  

Student::Student()
    : id_("00000000"), name_("未命名"), dept_("未分配"), role_("学生"),
      password_("123456"), maxBooks_(5) {}

Student::Student(const std::string& id, const std::string& name,
                 const std::string& dept, const std::string& role,
                 int maxBooks, const std::string& password)
    : id_("00000000"), name_("未命名"), dept_("未分配"), role_("学生"),
      password_("123456"), maxBooks_(5) {
    if (id.size() == 8) id_ = id;
    if (!name.empty()) name_ = name;
    if (!dept.empty()) dept_ = dept;
    if (!role.empty()) role_ = role;
    if (maxBooks >= 1 && maxBooks <= 10) maxBooks_ = maxBooks;
    setPassword(password);
}

std::string Student::getId() const { return id_; }
std::string Student::getName() const { return name_; }
std::string Student::getDept() const { return dept_; }
std::string Student::getRole() const { return role_; }
std::string Student::getPassword() const { return password_; }
int Student::getMaxBooks() const { return maxBooks_; }
int Student::getRecordCount() const { return static_cast<int>(records_.size()); }
bool Student::isTeacher() const { return role_ == "教师"; }

bool Student::setName(const std::string& name) {
    if (name.empty()) return false;
    name_ = name;
    return true;
}

bool Student::setDept(const std::string& dept) {
    if (dept.empty()) return false;
    dept_ = dept;
    return true;
}

bool Student::setPassword(const std::string& password) {
    if (password.size() != 6) return false;
    for (std::size_t i = 0; i < password.size(); ++i)
        if (password[i] < '0' || password[i] > '9') return false;
    password_ = password;
    return true;
}

bool Student::checkPassword(const std::string& password) const {
    return password == password_;
}

int Student::getBorrowedCount() const {
    int count = 0;
    for (const BorrowRecord& rec : records_)
        if (!rec.returned) ++count;
    return count;
}

double Student::getTotalFine() const {
    double sum = 0.0;
    for (const BorrowRecord& rec : records_) sum += rec.fine;
    return sum;
}

BorrowRecord* Student::findRecord(const std::string& isbn) {
    for (BorrowRecord& rec : records_)
        if (!rec.returned && rec.isbn == isbn) return &rec;
    return nullptr;
}

bool Student::borrowBook(BookResource& resource, const Date& today) {
    if (getBorrowedCount() >= maxBooks_) {
        std::cout << "    借阅失败：已借满 " << maxBooks_ << " 本。\n";
        return false;
    }
    if (!resource.isAvailable()) {
        std::cout << "    借阅失败：《" << resource.getTitle() << "》已被借出。\n";
        return false;
    }
    if (!resource.borrow()) return false;

    BorrowRecord rec;
    rec.isbn = resource.getIsbn();
    rec.title = resource.getTitle();
    rec.borrowDate = today;
    rec.dueDate = today.addDays(kLoanDays);
    rec.returned = false;
    rec.fine = 0.0;
    records_.push_back(rec);

    std::cout << "    借阅成功：借了《" << rec.title << "》（"
              << resource.typeName() << "），借出日期 " << today.toString()//typeName() 是纯虚函数（虚函数调用）
              << "，应还日期 " << rec.dueDate.toString() << "。\n";
    return true;
}

bool Student::returnBook(BookResource& resource, const Date& today) {
    BorrowRecord* rec = findRecord(resource.getIsbn());
    if (rec == nullptr) {
        std::cout << "    归还失败：你没有借《" << resource.getTitle() << "》。\n";
        return false;
    }
    rec->returned = true;
    resource.giveBack();

    const int overdue = rec->dueDate.daysTo(today);
    rec->fine = overdue > 0 ? overdue * resource.finePerDay() : 0.0;//虚函数调用

    std::cout << "    归还成功：归还《" << rec->title << "》，归还日期 "
              << today.toString() << "。\n";
    if (overdue > 0)
        std::cout << "    逾期 " << overdue << " 天，罚款 "
                  << std::fixed << std::setprecision(2) << rec->fine << " 元。\n";
    else
        std::cout << "    未逾期，无需罚款。\n";
    return true;
}

void Student::show() const {
    std::cout << "学号: " << id_ << " | 姓名: " << name_ << " | 院系: " << dept_
              << " | 身份: " << role_ << " | 可借: " << maxBooks_
              << " 本 | 已借: " << getBorrowedCount()
              << " 本 | 累计罚款: " << std::fixed << std::setprecision(2)
              << getTotalFine() << " 元\n";
}

void Student::showRecords() const {
    std::cout << "---- " << name_ << " 的借阅记录（共 " << records_.size()
              << " 条）----\n";
    if (records_.empty()) {
        std::cout << "  （暂无记录）\n";
        return;
    }
    for (const BorrowRecord& rec : records_) {
        std::cout << "  《" << rec.title << "》 ISBN " << rec.isbn
                  << " 借出 " << rec.borrowDate.toString()
                  << " 应还 " << rec.dueDate.toString()
                  << " " << (rec.returned ? "已归还" : "未归还");
        if (rec.fine > 0.0)
            std::cout << " 罚款 " << std::fixed << std::setprecision(2) << rec.fine << " 元";
        std::cout << "\n";
    }
}

const std::vector<BorrowRecord>& Student::getRecords() const { return records_; }
void Student::addRecord(const BorrowRecord& record) { records_.push_back(record); }

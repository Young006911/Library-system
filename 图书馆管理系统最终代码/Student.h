#pragma once
#include <string>
#include <vector>

#include "BookResource.h"
#include "Date.h"

struct BorrowRecord {
    std::string isbn;
    std::string title;
    Date borrowDate;
    Date dueDate;
    bool returned;
    double fine;
};

class Student {
public:
    Student();
    Student(const std::string& id, const std::string& name,
            const std::string& dept, const std::string& role,
            int maxBooks, const std::string& password);

    std::string getId() const;
    std::string getName() const;
    std::string getDept() const;
    std::string getRole() const;
    std::string getPassword() const;
    int getMaxBooks() const;
    int getBorrowedCount() const;
    double getTotalFine() const;
    int getRecordCount() const;
    bool isTeacher() const;

    bool setName(const std::string& name);
    bool setDept(const std::string& dept);
    bool setPassword(const std::string& password);
    bool checkPassword(const std::string& password) const;

    bool borrowBook(BookResource& resource, const Date& today);
    bool returnBook(BookResource& resource, const Date& today);

    void show() const;
    void showRecords() const;

    const std::vector<BorrowRecord>& getRecords() const;
    void addRecord(const BorrowRecord& record);

private:
    BorrowRecord* findRecord(const std::string& isbn);

    std::string id_;
    std::string name_;
    std::string dept_;
    std::string role_;
    std::string password_;
    int maxBooks_;
    std::vector<BorrowRecord> records_;
};

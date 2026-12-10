#include "Magazine.h"

#include <iostream>

int Magazine::liveCount_ = 0;

Magazine::Magazine() : BookResource(), issue_(1), month_(1) { ++liveCount_; }

Magazine::Magazine(const std::string& isbn, const std::string& title,
                   const std::string& publisher, int issue, int month)
    : BookResource(isbn, title, publisher), issue_(1), month_(1) {
    setIssue(issue);
    setMonth(month);
    ++liveCount_;
}

Magazine::~Magazine() { --liveCount_; }

bool Magazine::setIssue(int issue) {
    if (issue <= 0 || issue > 1000) return false;
    issue_ = issue;
    return true;
}

bool Magazine::setMonth(int month) {
    if (month < 1 || month > 12) return false;
    month_ = month;
    return true;
}

int Magazine::getIssue() const { return issue_; }
int Magazine::getMonth() const { return month_; }

std::string Magazine::typeName() const { return "杂志"; }

void Magazine::show() const {
    showBase();
    std::cout << "         期号: " << issue_ << " | 月份: " << month_
              << " 月 | 逾期罚款: " << finePerDay() << " 元/天\n";
}

double Magazine::finePerDay() const { return 0.2; }

int Magazine::getLiveCount() { return liveCount_; }

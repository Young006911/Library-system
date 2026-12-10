#pragma once
#include <string>

#include "BookResource.h"

class Magazine : public BookResource {
public:
    Magazine();
    Magazine(const std::string& isbn, const std::string& title,
             const std::string& publisher, int issue, int month);
    ~Magazine() override;

    bool setIssue(int issue);
    bool setMonth(int month);

    int getIssue() const;
    int getMonth() const;

    std::string typeName() const override;
    void show() const override;
    double finePerDay() const override;

    static int getLiveCount();

private:
    static int liveCount_;
    int issue_;
    int month_;
};

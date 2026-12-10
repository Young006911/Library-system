#pragma once
#include <string>

class Date {
public:
    Date();
    Date(int year, int month, int day);

    bool setDate(int year, int month, int day);

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;

    Date addDays(int days) const;
    int daysTo(const Date& later) const;

    std::string toString() const;            

    static bool parse(const std::string& text, Date& out);  
    static Date today();                         

    static bool isLeapYear(int year);
    static int daysInMonth(int year, int month);

private:
    int serial() const;
    static Date fromSerial(int serial);

    int year_;
    int month_;
    int day_;
};

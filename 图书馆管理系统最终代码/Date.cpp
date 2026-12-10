#include "Date.h"

#include <ctime>
#include <iomanip>
#include <sstream>

namespace {
bool leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int monthDays(int year, int month) {
    static const int days[12] = {31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31};
    if (month == 2 && leap(year)) return 29;
    return days[month - 1];
}
}  

Date::Date() : year_(2000), month_(1), day_(1) {}

Date::Date(int year, int month, int day) : year_(2000), month_(1), day_(1) {
    setDate(year, month, day);
}

bool Date::setDate(int year, int month, int day) {
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || monthDays(year, month) < day) return false;
    year_ = year;
    month_ = month;
    day_ = day;
    return true;
}

int Date::getYear() const { return year_; }
int Date::getMonth() const { return month_; }
int Date::getDay() const { return day_; }

bool Date::isLeapYear(int year) { return leap(year); }
int Date::daysInMonth(int year, int month) { return monthDays(year, month); }

int Date::serial() const {
    int y = year_;
    int m = month_;
    y -= (m <= 2) ? 1 : 0;
    const int era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = static_cast<unsigned>(
        (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + day_ - 1);
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int>(doe) - 719468;
}

Date Date::fromSerial(int serial) {
    int z = serial + 719468;
    const int era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const int y = static_cast<int>(yoe) + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp + (mp < 10 ? 3 : -9);
    return Date(static_cast<int>(y) + (m <= 2 ? 1 : 0),
                static_cast<int>(m), static_cast<int>(d));
}

Date Date::addDays(int days) const { return fromSerial(serial() + days); }
int Date::daysTo(const Date& later) const { return later.serial() - serial(); }

bool Date::operator<(const Date& other) const { return serial() < other.serial(); }
bool Date::operator==(const Date& other) const { return serial() == other.serial(); }

std::string Date::toString() const {
    std::ostringstream oss;
    oss << year_ << '-' << std::setw(2) << std::setfill('0') << month_
        << '-' << std::setw(2) << std::setfill('0') << day_;
    return oss.str();
}

bool Date::parse(const std::string& text, Date& out) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') return false;
    const int y = std::atoi(text.substr(0, 4).c_str());
    const int m = std::atoi(text.substr(5, 2).c_str());
    const int d = std::atoi(text.substr(8, 2).c_str());
    return out.setDate(y, m, d);
}

Date Date::today() {
    std::time_t now = std::time(nullptr);
    std::tm local;
    localtime_s(&local, &now);   
    return Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

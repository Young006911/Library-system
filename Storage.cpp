#include "Storage.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "EResource.h"
#include "Magazine.h"
#include "PaperBook.h"

namespace storage {
const char* const kResourceFile = "resources.txt";
const char* const kUserFile = "users.txt";
const char* const kRecordFile = "records.txt";//文件写入

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::string item;
    std::istringstream iss(text);
    while (std::getline(iss, item, delimiter)) parts.push_back(item);
    return parts;
}

std::string trim(const std::string& text) {
    std::size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) return "";
    std::size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

namespace {
std::string serialize(const BookResource* res) {
    std::ostringstream oss;
    const int available = res->isAvailable() ? 1 : 0;
    if (const PaperBook* p = dynamic_cast<const PaperBook*>(res)) {
        oss << "P|" << p->getIsbn() << '|' << p->getTitle() << '|'
            << p->getPublisher() << '|' << available << '|' << p->getAuthor()
            << '|' << p->getPages() << '|' << std::fixed << std::setprecision(2)
            << p->getPrice();
    } else if (const Magazine* m = dynamic_cast<const Magazine*>(res)) {
        oss << "M|" << m->getIsbn() << '|' << m->getTitle() << '|'
            << m->getPublisher() << '|' << available << '|' << m->getIssue()
            << '|' << m->getMonth();
    } else if (const EResource* e = dynamic_cast<const EResource*>(res)) {
        oss << "E|" << e->getIsbn() << '|' << e->getTitle() << '|'
            << e->getPublisher() << '|' << available << '|' << e->getUrl()
            << '|' << std::fixed << std::setprecision(1) << e->getSizeMB();
    }
    return oss.str();
}
} 

bool saveResources(const std::vector<BookResource*>& items, const std::string& path) {
    std::ofstream out(path.c_str());     //以文本输出方式打开文件；文件不存在会创建，存在会清空   
    if (!out) {
        std::cout << "    无法写入文件 " << path << "\n";
        return false;
    }
    for (BookResource* p : items) out << serialize(p) << "\n";//把字符串写入文件
	out.close();      //关闭文件流，刷新缓冲区，保证数据真正写入磁盘                  
    return true;
}

bool loadResources(Library& library, const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) return false;

    std::string line;
    int loaded = 0;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        const std::vector<std::string> f = split(line, '|');
        if (f.size() < 5) continue;

        BookResource* res = nullptr;
        const bool available = f[4] == "1";
        if (f[0] == "P" && f.size() >= 7) {
            res = new PaperBook(f[1], f[2], f[3], f[5],
                                std::atoi(f[6].c_str()),
                                f.size() > 7 ? std::atof(f[7].c_str()) : 0.0);
        } else if (f[0] == "M" && f.size() >= 7) {
            res = new Magazine(f[1], f[2], f[3], std::atoi(f[5].c_str()),
                               std::atoi(f[6].c_str()));
        } else if (f[0] == "E" && f.size() >= 7) {
            res = new EResource(f[1], f[2], f[3], f[5], std::atof(f[6].c_str()));
        }
        if (res != nullptr) {
            res->setAvailable(available);
            if (library.add(res)) ++loaded;
            else delete res;               
        }
    }
    std::cout << "    已从 " << path << " 读取 " << loaded << " 项资源\n";
    return true;
}

bool saveUsers(const std::vector<Student>& users, const std::string& path) {
    std::ofstream out(path.c_str());
    if (!out) {
        std::cout << "    无法写入文件 " << path << "\n";
        return false;
    }
    for (const Student& u : users) {
        out << u.getId() << '|' << u.getName() << '|' << u.getDept() << '|'
            << u.getRole() << '|' << u.getMaxBooks() << '|' << u.getPassword()
            << "\n";
    }
    out.close();
    return true;
}                   //写用户信息

bool loadUsers(std::vector<Student>& users, const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) return false;

    users.clear();
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        const std::vector<std::string> f = split(line, '|');
        if (f.size() < 6) continue;
        users.push_back(Student(f[0], f[1], f[2], f[3],
                                std::atoi(f[4].c_str()), f[5]));
    }
    std::cout << "    已从 " << path << " 读取 " << users.size() << " 位借阅人\n";
    return true;
}//读用户

bool saveRecords(const std::vector<Student>& users, const std::string& path) {
    std::ofstream out(path.c_str());
    if (!out) {
        std::cout << "    无法写入文件 " << path << "\n";
        return false;
    }
    for (const Student& u : users) {
        for (const BorrowRecord& rec : u.getRecords()) {
            out << u.getId() << '|' << rec.isbn << '|' << rec.title << '|'
                << rec.borrowDate.toString() << '|' << rec.dueDate.toString()
                << '|' << (rec.returned ? 1 : 0) << '|'
                << std::fixed << std::setprecision(2) << rec.fine << "\n";
        }
    }
    out.close();
    return true;
}                    //写借阅记录

bool loadRecords(std::vector<Student>& users, const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) return false;

    std::string line;
    int loaded = 0;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        const std::vector<std::string> f = split(line, '|');
        if (f.size() < 7) continue;

        BorrowRecord rec;
        rec.isbn = f[1];
        rec.title = f[2];
        if (!Date::parse(f[3], rec.borrowDate)) continue;
        if (!Date::parse(f[4], rec.dueDate)) continue;
        rec.returned = f[5] == "1";
        rec.fine = std::atof(f[6].c_str());

        for (Student& u : users) {
            if (u.getId() == f[0]) {
                u.addRecord(rec);
                ++loaded;
                break;
            }
        }
    }
    std::cout << "    已从 " << path << " 读取 " << loaded << " 条借阅记录\n";
    return true;
}//读借阅记录
}  

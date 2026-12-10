
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "BookResource.h"
#include "Date.h"
#include "EResource.h"
#include "Library.h"
#include "Magazine.h"
#include "PaperBook.h"
#include "Storage.h"
#include "Student.h"

namespace {
void line() { std::cout << "--------------------------------------------------\n"; }

std::string ask(const std::string& tip) {
    std::cout << tip;
    std::string value;
    std::getline(std::cin, value);
    return storage::trim(value);
}

void seedIfMissing() {
    if (!std::ifstream(storage::kUserFile)) {
        std::ofstream out(storage::kUserFile);
        out << "20240101|张三|计算机学院|学生|3|123456\n";
        out << "20240102|李四|外国语学院|学生|5|123456\n";
        out << "T2024001|王老师|计算机学院|教师|10|888888\n";
        std::cout << "    首次运行：已生成 " << storage::kUserFile << "\n";
    }
    if (!std::ifstream(storage::kResourceFile)) {
        std::ofstream out(storage::kResourceFile);
        out << "P|9787111123453|C++ Primer（第5版）|电子工业出版社|1|Stanley B. Lippman|848|128.00\n";
        out << "P|9787302512349|数据结构（C++版）|清华大学出版社|1|王红梅|320|45.50\n";
        out << "M|9787121367892|程序员 2026年第3期|程序员杂志社|1|3|3\n";
        out << "E|9787500000006|C++ 标准库在线手册|https://zh.cppreference.com|1|https://zh.cppreference.com|12.5\n";
        std::cout << "    首次运行：已生成 " << storage::kResourceFile << "\n";
    }
}

Student* login(std::vector<Student>& users) {
    for (int attempt = 1; attempt <= 3; ++attempt) {
        std::cout << "\n请输入学号 / 工号：";
        std::string id;
        if (!std::getline(std::cin, id)) return nullptr;
        id = storage::trim(id);
        std::cout << "请输入密码：";
        std::string password;
        if (!std::getline(std::cin, password)) return nullptr;

        for (Student& u : users) {
            if (u.getId() == id && u.checkPassword(storage::trim(password)))
                return &u;
        }
        std::cout << "    账号或密码错误（第 " << attempt << " 次）\n";
    }
    return nullptr;
}

void showMine(const Student& me, const Date& today) {
    me.showRecords();
    std::cout << "  未归还图书的预计罚款：\n";
    bool any = false;
    for (const BorrowRecord& rec : me.getRecords()) {
        if (rec.returned) continue;
        const int overdue = rec.dueDate.daysTo(today);
        if (overdue > 0) {
            any = true;
            std::cout << "    《" << rec.title << "》已逾期 " << overdue << " 天\n";
        }
    }
    if (!any) std::cout << "    （没有逾期未还的书）\n";
}

void addResource(Library& lib) {
    std::cout << "  选择类型：1 一般图书  2 杂志  3 电子资源：";
    std::string type;
    if (!std::getline(std::cin, type)) return;
    type = storage::trim(type);
    const std::string isbn = ask("  ISBN（13 位）：");
    const std::string title = ask("  名称：");
    const std::string publisher = ask("  出版社：");

    BookResource* res = nullptr;
    if (type == "1") {
        const std::string author = ask("  作者：");
        const std::string pages = ask("  页数：");
        const std::string price = ask("  价格：");
        res = new PaperBook(isbn, title, publisher, author,
                            std::atoi(pages.c_str()), std::atof(price.c_str()));
    } else if (type == "2") {
        const std::string issue = ask("  期号：");
        const std::string month = ask("  月份(1-12)：");
        res = new Magazine(isbn, title, publisher, std::atoi(issue.c_str()),
                           std::atoi(month.c_str()));
    } else if (type == "3") {
        const std::string url = ask("  访问地址：");
        const std::string size = ask("  大小(MB)：");
        res = new EResource(isbn, title, publisher, url, std::atof(size.c_str()));
    } else {
        std::cout << "    类型不正确。\n";
        return;
    }

    if (lib.add(res)) std::cout << "    添加成功。\n";
    else {
        std::cout << "    添加失败（ISBN 重复或数据不合法），已释放对象。\n";
        delete res;
    }
}
}  // namespace

int main() {
    std::cout << "===== 实验六  输入、输出流：图书馆借阅管理系统 =====\n";
    seedIfMissing();

    Library lib("软件学院图书馆");
    std::vector<Student> users;

    std::cout << "\n[1] 从文件读取上次保存的数据\n";
    storage::loadResources(lib, storage::kResourceFile);
    storage::loadUsers(users, storage::kUserFile);
    storage::loadRecords(users, storage::kRecordFile);

    std::cout << "\n[2] 登录（初始账号：20240101/123456，T2024001/888888）\n";
    Student* me = login(users);
    if (me == nullptr) {
        std::cout << "\n登录失败，程序退出。\n";
        return 0;
    }
    std::cout << "\n登录成功！\n";
    me->show();

    const Date today = Date::today();
    bool running = true;
    while (running) {
        line();
        std::cout << "当前用户：" << me->getName() << "（" << me->getRole()
                  << "）  今天：" << today.toString() << "\n";
        std::cout << "  1 查看全部资源\n"
                  << "  2 按 ISBN 查询\n"
                  << "  3 借书\n"
                  << "  4 还书\n"
                  << "  5 我的借阅记录\n"
                  << "  6 修改我的姓名 / 院系\n";
        if (me->isTeacher()) {
            std::cout << "  7 添加资源（教师）\n"
                      << "  8 删除资源（教师）\n";
        }
        std::cout << "  9 保存并退出\n请选择：";

        std::string choice;
        if (!std::getline(std::cin, choice)) break;
        choice = storage::trim(choice);

        if (choice == "1") {
            lib.showAll();
        } else if (choice == "2") {
            const std::string isbn = ask("请输入 ISBN：");
            BookResource* res = lib.find(isbn);
            if (res == nullptr) std::cout << "  馆藏中没有这本书。\n";
            else res->show();
        } else if (choice == "3") {
            const std::string isbn = ask("请输入要借的 ISBN：");
            BookResource* res = lib.find(isbn);
            if (res == nullptr) std::cout << "  馆藏中没有这本书。\n";
            else me->borrowBook(*res, today);//虚函数调用，动态绑定
        } else if (choice == "4") {
            const std::string isbn = ask("请输入要还的 ISBN：");
            BookResource* res = lib.find(isbn);
            if (res == nullptr) std::cout << "  馆藏中没有这本书。\n";
            else me->returnBook(*res, today);
        } else if (choice == "5") {
            showMine(*me, today);
        } else if (choice == "6") {
            const std::string name = ask("新姓名（直接回车不改）：");
            const std::string dept = ask("新院系（直接回车不改）：");
            if (!name.empty()) me->setName(name);
            if (!dept.empty()) me->setDept(dept);
            std::cout << "  已更新：\n  ";
            me->show();
        } else if (choice == "7" && me->isTeacher()) {
            addResource(lib);
        } else if (choice == "8" && me->isTeacher()) {
            const std::string isbn = ask("请输入要删除的 ISBN：");
            if (lib.remove(isbn)) std::cout << "  已删除。\n";
            else std::cout << "  没有找到这本书。\n";
        } else if (choice == "9") {
            running = false;
        } else {
            std::cout << "  无效的选项。\n";
        }
    }

    std::cout << "\n[3] 退出前把数据写回文件\n";
    if (storage::saveResources(lib.getItems(), storage::kResourceFile))
        std::cout << "    资源已保存到 " << storage::kResourceFile << "\n";
    if (storage::saveUsers(users, storage::kUserFile))
        std::cout << "    借阅人已保存到 " << storage::kUserFile << "\n";
    if (storage::saveRecords(users, storage::kRecordFile))
        std::cout << "    借阅记录已保存到 " << storage::kRecordFile << "\n";

    std::cout << "\n程序结束。下次运行会自动读取这次保存的数据。\n";
    return 0;
}

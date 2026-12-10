#pragma once
#include <string>

class BookResource {
public:
    BookResource();
    BookResource(const std::string& isbn, const std::string& title,
                 const std::string& publisher);
    virtual ~BookResource(); //虚函数声明（虚构析）

    virtual std::string typeName() const = 0;     
    virtual void show() const = 0;               
    virtual double finePerDay() const = 0;    

    bool setIsbn(const std::string& isbn);
    bool setTitle(const std::string& title);
    bool setPublisher(const std::string& publisher);
    void setAvailable(bool available);

    std::string getIsbn() const;
    std::string getTitle() const;
    std::string getPublisher() const;
    bool isAvailable() const;

    bool borrow();
    bool giveBack();

    static bool isValidIsbn(const std::string& isbn);

protected:

    void showBase() const;

    std::string isbn_;
    std::string title_;
    std::string publisher_;
    bool available_;
};

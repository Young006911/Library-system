#pragma once
#include <string>

#include "BookResource.h"


class PaperBook : public BookResource {
public:
    PaperBook();
    PaperBook(const std::string& isbn, const std::string& title,
              const std::string& publisher, const std::string& author,
              int pages, double price);
    ~PaperBook() override;

    bool setAuthor(const std::string& author);
    bool setPages(int pages);
    bool setPrice(double price);

    std::string getAuthor() const;
    int getPages() const;
    double getPrice() const;

    std::string typeName() const override;
    void show() const override;
    double finePerDay() const override;

    static int getLiveCount();

private:
    static int liveCount_;
    std::string author_;
    int pages_;
    double price_;
};

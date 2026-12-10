#pragma once
#include <string>

#include "BookResource.h"

class EResource : public BookResource {
public:
    EResource();
    EResource(const std::string& isbn, const std::string& title,
              const std::string& publisher, const std::string& url,
              double sizeMB);
    ~EResource() override;

    bool setUrl(const std::string& url);
    bool setSizeMB(double sizeMB);

    std::string getUrl() const;
    double getSizeMB() const;

    std::string typeName() const override;
    void show() const override;
    double finePerDay() const override;

    static int getLiveCount();

private:
    static int liveCount_;
    std::string url_;
    double sizeMB_;
};

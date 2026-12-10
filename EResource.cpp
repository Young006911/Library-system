#include "EResource.h"

#include <iomanip>
#include <iostream>

int EResource::liveCount_ = 0;

EResource::EResource() : BookResource(), url_("about:blank"), sizeMB_(0.0) {
    ++liveCount_;
}

EResource::EResource(const std::string& isbn, const std::string& title,
                     const std::string& publisher, const std::string& url,
                     double sizeMB)
    : BookResource(isbn, title, publisher), url_("about:blank"), sizeMB_(0.0) {
    setUrl(url);
    setSizeMB(sizeMB);
    ++liveCount_;
}

EResource::~EResource() { --liveCount_; }

bool EResource::setUrl(const std::string& url) {
    if (url.empty()) return false;
    url_ = url;
    return true;
}

bool EResource::setSizeMB(double sizeMB) {
    if (sizeMB < 0.0 || sizeMB > 100000.0) return false;
    sizeMB_ = sizeMB;
    return true;
}

std::string EResource::getUrl() const { return url_; }
double EResource::getSizeMB() const { return sizeMB_; }

std::string EResource::typeName() const { return "电子资源"; }

void EResource::show() const {
    showBase();
    std::cout << "         地址: " << url_ << " | 大小: "
              << std::fixed << std::setprecision(1) << sizeMB_
              << " MB | 逾期罚款: " << finePerDay() << " 元/天\n";
}

double EResource::finePerDay() const { return 0.0; }

int EResource::getLiveCount() { return liveCount_; }

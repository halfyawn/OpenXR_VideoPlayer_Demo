// HttpRangeDataSource.h
#pragma once
#include "data_source.h"
#include <curl/curl.h>

class HttpRangeDataSource : public DataSource {
public:
    HttpRangeDataSource();
    ~HttpRangeDataSource() override;

    bool open(const std::string& uri,
              const std::map<std::string, std::string>& headers = {}) override;

    int64_t read(uint8_t* buffer, int64_t size) override;

    bool seek(int64_t position) override;

    int64_t length() const override;

    void close() override;

private:
    bool connect(int64_t startByte);

    static size_t writeCallback(void* ptr, size_t size, size_t nmemb, void* userdata);

private:
    CURL* curl_;
    std::string uri_;
    std::map<std::string, std::string> headers_;
    int64_t contentLength_;
    int64_t currentPos_;

    uint8_t* buffer_;
    int64_t bufferSize_;
    int64_t bytesRead_;
};

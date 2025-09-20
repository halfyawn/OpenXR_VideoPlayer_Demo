// HttpRangeDataSource.cpp
#include "http_range_data_source.h"
#include <cstring>

HttpRangeDataSource::HttpRangeDataSource()
    : curl_(nullptr), contentLength_(-1), currentPos_(0),
      buffer_(nullptr), bufferSize_(0), bytesRead_(0) {}

HttpRangeDataSource::~HttpRangeDataSource() {
    close();
}

bool HttpRangeDataSource::open(const std::string& uri,
                               const std::map<std::string, std::string>& headers) {
    uri_ = uri;
    headers_ = headers;
    return connect(0);
}

bool HttpRangeDataSource::connect(int64_t startByte) {
    close();
    curl_ = curl_easy_init();
    if (!curl_) return false;

    curl_easy_setopt(curl_, CURLOPT_URL, uri_.c_str());
    std::string rangeHeader = "Range: bytes=" + std::to_string(startByte) + "-";
    struct curl_slist* chunk = curl_slist_append(nullptr, rangeHeader.c_str());
    for (const auto& kv : headers_) {
        std::string h = kv.first + ": " + kv.second;
        chunk = curl_slist_append(chunk, h.c_str());
    }
    curl_easy_setopt(curl_, CURLOPT_HTTPHEADER, chunk);
    curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, &HttpRangeDataSource::writeCallback);
    curl_easy_setopt(curl_, CURLOPT_WRITEDATA, this);

    currentPos_ = startByte;
    return true;
}

int64_t HttpRangeDataSource::read(uint8_t* buffer, int64_t size) {
    if (!curl_) return -1;
    buffer_ = buffer;
    bufferSize_ = size;
    bytesRead_ = 0;

    CURLcode res = curl_easy_perform(curl_);
    return (res == CURLE_OK) ? bytesRead_ : -1;
}

bool HttpRangeDataSource::seek(int64_t position) {
    return connect(position);
}

int64_t HttpRangeDataSource::length() const {
    return contentLength_;
}

void HttpRangeDataSource::close() {
    if (curl_) {
        curl_easy_cleanup(curl_);
        curl_ = nullptr;
    }
}

size_t HttpRangeDataSource::writeCallback(void* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* self = static_cast<HttpRangeDataSource*>(userdata);
    size_t total = size * nmemb;
    if (self->bytesRead_ + total > self->bufferSize_) {
        total = self->bufferSize_ - self->bytesRead_;
    }
    std::memcpy(self->buffer_ + self->bytesRead_, ptr, total);
    self->bytesRead_ += total;
    self->currentPos_ += total;
    return total;
}

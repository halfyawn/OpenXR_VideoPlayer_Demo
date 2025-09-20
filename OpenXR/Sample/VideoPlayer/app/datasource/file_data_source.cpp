
// FileDataSource.cpp
#include "file_data_source.h"
#include <sys/stat.h>

FileDataSource::FileDataSource() : fileSize_(-1) {}

FileDataSource::~FileDataSource() {
    close();
}

bool FileDataSource::open(const std::string& uri,
                          const std::map<std::string, std::string>&) {
    struct stat statbuff;
    if (stat(uri.c_str(), &statbuff) < 0) return false;
    fileSize_ = statbuff.st_size;

    file_.open(uri, std::ios::binary);
    return file_.is_open();
}

int64_t FileDataSource::read(uint8_t* buffer, int64_t size) {
    if (!file_) return -1;
    file_.read(reinterpret_cast<char*>(buffer), size);
    return file_.gcount();
}

bool FileDataSource::seek(int64_t position) {
    if (!file_) return false;
    file_.seekg(position, std::ios::beg);
    return true;
}

int64_t FileDataSource::length() const {
    return fileSize_;
}

void FileDataSource::close() {
    if (file_.is_open()) file_.close();
}

// FileDataSource.h
#pragma once
#include "data_source.h"
#include <fstream>

class FileDataSource : public DataSource {
public:
    FileDataSource();
    ~FileDataSource() override;

    bool open(const std::string& uri,
              const std::map<std::string, std::string>& headers = {}) override;

    int64_t read(uint8_t* buffer, int64_t size) override;

    bool seek(int64_t position) override;

    int64_t length() const override;

    void close() override;

private:
    std::ifstream file_;
    int64_t fileSize_;
};


// IDataSource.h
#pragma once
#include <string>
#include <map>
#include <cstdint>

class DataSource {
public:
    virtual ~DataSource() = default;

    virtual bool open(const std::string& uri,
                      const std::map<std::string, std::string>& headers = {}) = 0;

    virtual int64_t read(uint8_t* buffer, int64_t size) = 0;

    virtual bool seek(int64_t position) = 0;

    virtual int64_t length() const = 0;

    virtual void close() = 0;
};

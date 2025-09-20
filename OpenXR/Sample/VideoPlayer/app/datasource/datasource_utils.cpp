#include "datasource_utils.h"
#include "file_data_source.h"
#include "http_range_data_source.h"

#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <memory>
#include <sys/stat.h>

bool is_http_url(const std::string& uri) {
    return uri.rfind("http://", 0) == 0 || uri.rfind("https://", 0) == 0;
}

int write_to_temp_file(DataSource* source, const std::string& tempPath) {
    FILE* fp = fopen(tempPath.c_str(), "wb");
    if (!fp) return -1;

    const int bufferSize = 4096;
    uint8_t buffer[bufferSize];
    int64_t total = 0;

    while (true) {
        int64_t readBytes = source->read(buffer, bufferSize);
        if (readBytes <= 0) break;
        fwrite(buffer, 1, readBytes, fp);
        total += readBytes;
    }

    fclose(fp);

    int fd = open(tempPath.c_str(), O_RDONLY);
    return fd;
}

int resolve_fd_from_uri(const std::string& uri, int64_t& fileLen) {
    std::unique_ptr<DataSource> source;

    if (is_http_url(uri)) {
        source = std::make_unique<HttpRangeDataSource>();
    } else {
        source = std::make_unique<FileDataSource>();
    }

    if (!source->open(uri)) return -1;

    if (!is_http_url(uri)) {
        // 本地文件直接 stat + open
        struct stat statbuff;
        if (stat(uri.c_str(), &statbuff) < 0) return -1;
        fileLen = statbuff.st_size;
        return open(uri.c_str(), O_RDONLY);
    }

    // HTTP Range：写入临时文件
    std::string tempPath = "/data/data/com.your.app/cache/temp.mp4";  // 替换为你的包名路径
    fileLen = source->length();
    return write_to_temp_file(source.get(), tempPath);
}

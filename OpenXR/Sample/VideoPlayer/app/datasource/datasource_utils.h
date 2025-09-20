#pragma once

#include <string>
#include <cstdint>

/**
 * 将 DataSource 内容写入临时文件，并返回文件描述符
 * @param source DataSource 实例指针
 * @param tempPath 临时文件路径
 * @return 有效 fd 或 -1 表示失败
 */
int write_to_temp_file(class DataSource* source, const std::string& tempPath);

/**
 * 根据 URI 类型（本地路径或 HTTP URL）自动选择 DataSource 并生成 fd
 * @param uri 输入路径或 URL
 * @param fileLen 返回文件长度（字节）
 * @return 有效 fd 或 -1 表示失败
 */
int resolve_fd_from_uri(const std::string& uri, int64_t& fileLen);

/**
 * 判断是否为 HTTP URL
 */
bool is_http_url(const std::string& uri);

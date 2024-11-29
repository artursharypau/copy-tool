#pragma once

#include <mutex>
#include <string>
#include <condition_variable>

class CopyService
{
public:
    CopyService();
    explicit CopyService(unsigned bf_size);
    CopyService(const CopyService&) = delete;
    CopyService(CopyService&&) = delete;

    CopyService& operator=(const CopyService&) = delete;
    CopyService& operator=(CopyService&&) = delete;

    void copy(const std::string& source, const std::string& destination);

private:
    unsigned buffer_size;
    std::unique_ptr<char[]> buffer;
    std::streamsize chars_to_write;

    bool ready;
    std::mutex mtx;
    std::condition_variable cv;

    void read(const std::string& source);
    void write(const std::string& destination);
    bool rewrite(const std::string& destination);
};

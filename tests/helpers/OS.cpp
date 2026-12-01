#include "helpers/OS.hpp"

#include <gtest/gtest.h>

#include <array>
#include <thread>
#include <vector>

#include <hyprutils/os/FileDescriptor.hpp>

#include <fcntl.h>
#include <unistd.h>

using namespace Hyprutils::OS;

TEST(OS, writeAllToAPipe) {
    std::array<int, 2> fds = {};
    ASSERT_EQ(pipe2(fds.data(), O_CLOEXEC), 0);

    CFileDescriptor readEnd{fds[0]};
    CFileDescriptor writeEnd{fds[1]};

    // more than fits into a pipe at once
    std::vector<uint8_t> data(1 << 20);
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = i % 251;
    }

    std::vector<uint8_t> received;
    std::thread          reader([&] {
        std::array<uint8_t, 4096> buf = {};
        for (ssize_t len = 0; (len = read(readEnd.get(), buf.data(), buf.size())) > 0;) {
            received.insert(received.end(), buf.begin(), buf.begin() + len);
        }
    });

    const auto           WRITTEN = OS::writeAll(writeEnd.get(), data);
    writeEnd.reset();
    reader.join();

    EXPECT_TRUE(WRITTEN);
    EXPECT_EQ(received, data);
}

TEST(OS, writeAllFails) {
    EXPECT_FALSE(OS::writeAll(-1, std::vector<uint8_t>{1}));
}

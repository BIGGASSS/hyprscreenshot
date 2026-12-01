#include "output/File.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>

using namespace Output;

TEST(File, parsePicturesDir) {
    EXPECT_EQ(parsePicturesDir("XDG_PICTURES_DIR=\"$HOME/Pics\"", "/home/a"), "/home/a/Pics");
    EXPECT_EQ(parsePicturesDir("XDG_PICTURES_DIR=\"/mnt/Pics and more\"", "/home/a"), "/mnt/Pics and more");
    EXPECT_EQ(parsePicturesDir("# comment\nXDG_MUSIC_DIR=\"$HOME/Music\"\n  XDG_PICTURES_DIR=\"$HOME/Pics\"  \n", "/home/a"), "/home/a/Pics");
}

TEST(File, parsePicturesDirInvalid) {
    EXPECT_FALSE(parsePicturesDir("", "/home/a"));
    EXPECT_FALSE(parsePicturesDir("#XDG_PICTURES_DIR=\"$HOME/Pics\"", "/home/a"));
    EXPECT_FALSE(parsePicturesDir("XDG_PICTURES_DIR=", "/home/a"));
    EXPECT_FALSE(parsePicturesDir("XDG_PICTURES_DIR=\"", "/home/a"));
    EXPECT_FALSE(parsePicturesDir("XDG_PICTURES_DIR=\"relative\"", "/home/a"));
    EXPECT_FALSE(parsePicturesDir("XDG_PICTURES_DIR=\"$HOMEPics\"", "/home/a"));
}

class CFileTest : public testing::Test {
  protected:
    void SetUp() override {
        std::string path = (std::filesystem::temp_directory_path() / "hyprscreenshot-test-XXXXXX").string();
        ASSERT_TRUE(mkdtemp(path.data()));
        m_directory = path;
    }

    void TearDown() override {
        unsetenv("XDG_SCREENSHOTS_DIR");
        std::filesystem::remove_all(m_directory);
    }

    std::filesystem::path m_directory;
};

TEST_F(CFileTest, savesWithoutOverwriting) {
    constexpr uint8_t COUNT = 5;

    for (uint8_t i = 0; i < COUNT; ++i) {
        const auto PATH = save(std::vector<uint8_t>{i, 0, 255}, m_directory / "new" / "directory");
        ASSERT_TRUE(PATH) << PATH.error();
        EXPECT_EQ(PATH->extension(), ".png");

        std::ifstream              file(*PATH, std::ios::binary);
        const std::vector<uint8_t> CONTENTS{std::istreambuf_iterator<char>(file), {}};
        EXPECT_EQ(CONTENTS, (std::vector<uint8_t>{i, 0, 255}));
    }

    EXPECT_EQ(std::ranges::distance(std::filesystem::directory_iterator(m_directory / "new" / "directory")), COUNT);
}

TEST_F(CFileTest, saveFails) {
    std::ofstream(m_directory / "file") << "a";

    EXPECT_FALSE(save(std::vector<uint8_t>{1}, m_directory / "file"));
}

TEST_F(CFileTest, defaultDirectoryPrefersTheEnv) {
    setenv("XDG_SCREENSHOTS_DIR", m_directory.c_str(), 1);

    EXPECT_EQ(defaultDirectory(), m_directory);
}

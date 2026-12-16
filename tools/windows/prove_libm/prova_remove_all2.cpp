#include <cstdio>
#include <filesystem>
namespace fs = std::filesystem;
int main(int, char** argv) {
    std::error_code ec;
    for (const auto& e : fs::recursive_directory_iterator(argv[1], ec)) std::printf("  %s\n", e.path().string().c_str());
    const auto n = fs::remove_all(argv[1], ec);
    std::printf("%d %s\n", (int)n, ec ? ec.message().c_str() : "ok");
}

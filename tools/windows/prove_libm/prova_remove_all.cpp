// libc++ std::filesystem::remove_all sotto Wine: una cartella con un file e due sottocartelle vuote
#include <cstdio>
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
int main() {
    const auto d = fs::temp_directory_path() / "m688_prova_remove_all";
    std::error_code ec;
    fs::create_directories(d / "a", ec); fs::create_directories(d / "b", ec);
    std::ofstream(d / "f.lua") << "x";
    const auto n = fs::remove_all(d, ec);
    std::printf("piena: %d %s %s\n", (int)n, ec ? ec.message().c_str() : "ok", fs::exists(d) ? "resta" : "tolta");
    fs::create_directories(d, ec);
    const auto m = fs::remove_all(d, ec);
    std::printf("vuota: %d %s\n", (int)m, ec ? ec.message().c_str() : "ok");
    fs::create_directories(d / "a", ec);
    const auto k = fs::remove_all(d, ec);
    std::printf("solo cartella: %d %s\n", (int)k, ec ? ec.message().c_str() : "ok");
}

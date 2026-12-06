#include "VPKReplace.h"

#include <fstream>
#include <vector>
#include <cstddef>
#include <filesystem>
#include <vpkpp/vpkpp.h>

bool replaceVPK(
    const std::string& vpkPath,
    const std::string& entryPath,
    const std::string& filePath
) {
    std::filesystem::path vpkFile = vpkPath;
    std::filesystem::path tempDir = vpkFile.parent_path() / "VPKReplace_temp";
    std::filesystem::remove_all(tempDir);
    std::filesystem::create_directories(tempDir);

    auto vpk = vpkpp::VPK::open(vpkPath);
    if (!vpk) return false;

    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file) return false;
    auto fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<std::byte> bytes(static_cast<size_t>(fileSize));
    if (!file.read(reinterpret_cast<char*>(bytes.data()), fileSize)) return false;

    vpk->removeEntry(entryPath);
    vpkpp::EntryOptions options;
    options.vpk_saveToDirectory = true;
    vpk->addEntry(entryPath, std::move(bytes), options);

    if (!vpk->bake(tempDir.string())) return false;
    vpk.reset();
    std::filesystem::path newVpk = tempDir / vpkFile.filename();
    if (!std::filesystem::exists(newVpk)) return false;

    std::filesystem::remove(vpkFile);
    std::filesystem::rename(newVpk, vpkFile);
    std::filesystem::remove_all(tempDir);

    return true;
}

#include "VPKReplace.h"

#include <fstream>
#include <vector>
#include <cstddef>
#include <vpkpp/vpkpp.h>

bool replaceVPK(
    const std::string& vpkPath,
    const std::string& entryPath,
    const std::string& filePath
) {
    auto vpk = vpkpp::VPK::open(vpkPath);
    if (!vpk) return false;

    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file) return false;
    auto fileSize = file.tellg();
    if (fileSize <= 0) return false;
    file.seekg(0, std::ios::beg);
    std::vector<std::byte> bytes(static_cast<size_t>(fileSize));
    if (!file.read(reinterpret_cast<char*>(bytes.data()), fileSize)) return false;

    vpk->removeEntry(entryPath);
    vpkpp::EntryOptions options;
    options.vpk_saveToDirectory = true;
    vpk->addEntry(entryPath, std::move(bytes), options);

    return vpk->bake("");
}

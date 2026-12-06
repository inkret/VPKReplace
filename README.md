# VPKReplace
## Подключение (CMake)

```cmake
include(FetchContent)

FetchContent_Declare(
    VPKReplace
    GIT_REPOSITORY https://github.com/inkret/VPKReplace/
    GIT_TAG main
)
FetchContent_MakeAvailable(VPKReplace)

target_link_libraries(name PRIVATE VPKReplace)
```

## Пример

```cpp
#include "VPKReplace.h"

int main() {
    bool ok = replaceVPK(
        "pak01_dir.vpk",                                         // путь к VPK
        "resource/localization/novels/darkcarnival_russian.txt", // путь до заменяемого файла внутри VPK
        "darkcarnival_russian.txt"                               // файл который появится вместо заменяемого
    );
    return ok ? 0 : 1;
}

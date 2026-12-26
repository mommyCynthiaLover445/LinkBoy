#include <mgba/core/core.h>
#include <stdio.h>
#include <stdlib.h>

static bool checkCore(enum mPlatform expectedPlatform, const char* name) {
    struct mCore* core = mCoreCreate(expectedPlatform);
    if (!core) {
        fprintf(stderr, "[FAIL] %s core creation\n", name);
        return false;
    }
    if (!core->init(core)) {
        fprintf(stderr, "[FAIL] %s core initialization\n", name);
        free(core);
        return false;
    }

    enum mPlatform actualPlatform = core->platform(core);
    core->deinit(core);
    if (actualPlatform != expectedPlatform) {
        fprintf(stderr, "[FAIL] %s platform mismatch (expected %d, got %d)\n",
                name, (int) expectedPlatform, (int) actualPlatform);
        return false;
    }

    printf("[PASS] %s core initialized, identified and released\n", name);
    return true;
}

int main(void) {
    if (!checkCore(mPLATFORM_GB, "GB/GBC") || !checkCore(mPLATFORM_GBA, "GBA")) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

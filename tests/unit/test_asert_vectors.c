#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "zbtc/difficulty/asert.h"
#include "zbtc/pow/target.h"

#ifndef ZBTC_ASERT_VECTOR_DIR
#error ZBTC_ASERT_VECTOR_DIR must name the upstream vector directory
#endif

#define ZBTC_ASERT_VECTOR_RUNS 12U
#define ZBTC_ASERT_VECTOR_SPACING 600U
#define ZBTC_ASERT_VECTOR_HALF_LIFE 172800U
#define ZBTC_ASERT_VECTOR_EXPECTED_TOTAL 14000U

static bool zbtc_test_asert_vector_run(const char *run_name, uint64_t *checked)
{
    char path[512];
    char line[256];
    FILE *file;
    uint64_t anchor_height = 0U;
    int64_t anchor_parent_time = 0;
    uint32_t anchor_compact = 0U;
    uint32_t expected_iterations = 0U;
    bool have_anchor_height = false;
    bool have_anchor_parent_time = false;
    bool have_anchor_compact = false;
    bool have_iterations = false;
    uint8_t anchor_target[ZBTC_POW_TARGET_SIZE];
    uint8_t pow_limit[ZBTC_POW_TARGET_SIZE];
    uint32_t line_count = 0U;
    int path_length;

    path_length = snprintf(path, sizeof(path), "%s/%s",
                           ZBTC_ASERT_VECTOR_DIR, run_name);
    if (path_length < 0 || (size_t)path_length >= sizeof(path)) {
        return false;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        (void)fprintf(stderr, "Unable to open ASERT vector: %s\n", path);
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "##   anchor height: %" SCNu64,
                   &anchor_height) == 1) {
            have_anchor_height = true;
        } else if (sscanf(line, "##   anchor parent time: %" SCNd64,
                          &anchor_parent_time) == 1) {
            have_anchor_parent_time = true;
        } else if (sscanf(line, "##   anchor nBits: %" SCNx32,
                          &anchor_compact) == 1) {
            have_anchor_compact = true;
        } else if (sscanf(line, "##   iterations: %" SCNu32,
                          &expected_iterations) == 1) {
            have_iterations = true;
        }
    }

    if (ferror(file) != 0 || !have_anchor_height ||
        !have_anchor_parent_time || !have_anchor_compact ||
        !have_iterations ||
        !zbtc_compact_target_decode(anchor_compact, anchor_target) ||
        !zbtc_compact_target_decode(UINT32_C(0x1d00ffff), pow_limit)) {
        (void)fprintf(stderr, "Invalid ASERT vector metadata: %s\n", run_name);
        (void)fclose(file);
        return false;
    }

    if (fseek(file, 0L, SEEK_SET) != 0) {
        (void)fclose(file);
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        unsigned int iteration = 0U;
        uint64_t height = 0U;
        int64_t timestamp = 0;
        uint32_t expected_compact = 0U;
        uint32_t actual_compact = 0U;
        uint8_t actual_target[ZBTC_POW_TARGET_SIZE];
        int fields;

        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        fields = sscanf(line, "%u %" SCNu64 " %" SCNd64 " %" SCNx32,
                        &iteration, &height, &timestamp, &expected_compact);
        if (fields != 4 || height < anchor_height) {
            (void)fprintf(stderr, "Malformed ASERT vector row in %s: %s",
                          run_name, line);
            (void)fclose(file);
            return false;
        }
        (void)iteration;

        if (!zbtc_asert_calculate_target(
                anchor_target, pow_limit,
                timestamp - anchor_parent_time,
                height - anchor_height,
                ZBTC_ASERT_VECTOR_SPACING,
                ZBTC_ASERT_VECTOR_HALF_LIFE,
                actual_target) ||
            !zbtc_compact_target_encode(actual_target, &actual_compact) ||
            actual_compact != expected_compact) {
            (void)fprintf(stderr,
                          "ASERT mismatch in %s at height %" PRIu64
                          ": expected %08" PRIx32 ", got %08" PRIx32 "\n",
                          run_name, height, expected_compact, actual_compact);
            (void)fclose(file);
            return false;
        }

        ++line_count;
        ++(*checked);
    }

    {
        const int read_error = ferror(file);
        const int close_error = fclose(file);
        if (read_error != 0 || close_error != 0 ||
            line_count != expected_iterations) {
        (void)fprintf(stderr,
                      "ASERT vector count mismatch in %s: expected %" PRIu32
                      ", got %" PRIu32 "\n",
                      run_name, expected_iterations, line_count);
            return false;
        }
    }

    return true;
}

int main(void)
{
    static const char *const run_names[ZBTC_ASERT_VECTOR_RUNS] = {
        "run01", "run02", "run03", "run04", "run05", "run06",
        "run07", "run08", "run09", "run10", "run11", "run12"
    };
    uint64_t checked = 0U;
    size_t i;

    for (i = 0U; i < ZBTC_ASERT_VECTOR_RUNS; ++i) {
        if (!zbtc_test_asert_vector_run(run_names[i], &checked)) {
            return 1;
        }
    }

    if (checked != ZBTC_ASERT_VECTOR_EXPECTED_TOTAL) {
        (void)fprintf(stderr, "Expected %u ASERT vectors, checked %" PRIu64 "\n",
                      ZBTC_ASERT_VECTOR_EXPECTED_TOTAL, checked);
        return 1;
    }

    (void)printf("Validated %" PRIu64 " upstream ASERT vectors across %u runs\n",
                 checked, ZBTC_ASERT_VECTOR_RUNS);
    return 0;
}

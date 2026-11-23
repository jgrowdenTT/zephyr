/*
 * Copyright (c) 2026 Tenstorrent AI ULC
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_INCLUDE_COVERAGE_GCOV_TRANSPORT_H_
#define ZEPHYR_INCLUDE_COVERAGE_GCOV_TRANSPORT_H_

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Transport for one file's gcov data (CONFIG_COVERAGE_DUMP_HANDOFF).
 *
 * The dump prints the file's start marker on the console, then calls this with the file's
 * gcov buffer. The platform moves size bytes to the host and returns 0. A non-zero return
 * ends the dump. Required whenever COVERAGE_DUMP_HANDOFF is selected: a platform must provide it.
 *
 * @param filename Build-relative name of the gcda file being dumped.
 * @param buffer   Gcov data for this file, valid until the function returns.
 * @param size     Number of bytes in buffer.
 *
 * @retval 0 on success.
 * @retval -errno on failure.
 */
int coverage_transport_send(const char *filename, const uint8_t *buffer, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* ZEPHYR_INCLUDE_COVERAGE_GCOV_TRANSPORT_H_ */

/*
 * Copyright (c) 2024 Meta
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <stdbool.h>

#include <zephyr/kernel.h>
#include <zephyr/fatal.h>
#include <zephyr/debug/gcov.h>

/* The oops in func2() halts the system from the fatal path, so kernel init never reaches its
 * coverage dump. Dump it here before halting.
 */
void k_sys_fatal_error_handler(unsigned int reason, const struct arch_esf *pEsf)
{
	ARG_UNUSED(pEsf);

#if defined(CONFIG_COVERAGE_DUMP)
	gcov_coverage_dump();
#endif /* CONFIG_COVERAGE_DUMP */

	k_fatal_halt(reason);
}

static void func1(int a);
static void func2(int a);

static void __noinline func2(int a)
{
	printf("%d: %s\n", a, __func__);

	if (a >= 5) {
		k_oops();
	}

	func1(a + 1);
	printf("bottom %d: %s\n", a, __func__);
}

static void __noinline func1(int a)
{
	printf("%d: %s\n", a, __func__);
	func2(a + 1);
	printf("bottom %d: %s\n", a, __func__);
}

int main(void)
{
	printf("Hello World! %s\n", CONFIG_BOARD);

	func1(1);

	return 0;
}

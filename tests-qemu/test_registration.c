/*
 * Registration tests: verify the linker-section registration of log
 * sources/modules and shell root commands actually works on the target
 * link (this is the part the host Ceedling suite cannot cover).
 */

#include "test_harness.h"
#include "qemu_semihost.h"
#include "qemu_backend.h"

const char *ztest_itoa(unsigned int v);
#include <zep/kernel.h>
#include <zep/logging/log_ctrl.h>
#include <zep/logging/log_instance.h>
#include <zep/shell/shell.h>

LOG_MODULE_REGISTER(reg_test_a, LOG_LEVEL_INF);

/* internal API (lib/shell/shell_utils.h), declared here for the test */
const struct shell_static_entry *root_cmd_find(const char *syntax);

static int cmd_alpha(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);
	shell_print(sh, "alpha");
	return 0;
}

SHELL_CMD_REGISTER(alpha, NULL, "alpha command", cmd_alpha);

static int cmd_beta(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);
	shell_print(sh, "beta");
	return 0;
}

SHELL_CMD_REGISTER(beta, NULL, "beta command", cmd_beta);

int main(void)
{
	ztest_suite = "registration";
	ztest_asserts = 0;
	ztest_failures = 0;

	/* Forward declaration pulls the backend TU into the link; the
	 * log_backend linker section registration then becomes visible. */
	ZTEST_ASSERT_STRCONTAINS(ztest_log_backend_name, "ram");
	ZTEST_ASSERT(log_backend_count_get() == 1);

	/* debug dump of section bounds */
	{
		extern const char ztest_dbg_marker_start[];
		qemu_write0("DBG backends=");
		qemu_write0(ztest_itoa((unsigned int)log_backend_count_get()));
		qemu_write0(" sources=");
		qemu_write0(ztest_itoa(log_src_cnt_get(0)));
		qemu_write0("\n");
	}

	/* Both test modules + every LOG_MODULE_REGISTER in the library
	 * (log_core.c registers "log") are present as sources. */
	uint32_t sources = log_src_cnt_get(0);

	ZTEST_ASSERT(sources >= 3);

	int id_a = log_source_id_get("reg_test_a");
	int id_b = log_source_id_get("reg_test_b");

	ZTEST_ASSERT(id_a >= 0);
	ZTEST_ASSERT(id_b >= 0);
	ZTEST_ASSERT(id_a != id_b);
	ZTEST_ASSERT_STRCONTAINS(log_source_name_get(0, (uint32_t)id_a),
				 "reg_test_a");

	/* Root commands: alpha, beta + the built-in set from shell_cmds.c
	 * and the "log" command from log_cmds.c. */
	const struct shell_static_entry *cmd = root_cmd_find("alpha");

	ZTEST_ASSERT(cmd != NULL);
	cmd = root_cmd_find("beta");
	ZTEST_ASSERT(cmd != NULL);
	cmd = root_cmd_find("log");
	ZTEST_ASSERT(cmd != NULL);
	cmd = root_cmd_find("definitely_not_registered");
	ZTEST_ASSERT(cmd == NULL);

	qemu_exit(ztest_report());
	return 0;
}

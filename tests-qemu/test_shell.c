/*
 * Shell subsystem tests: threadless operation (CONFIG_MULTITHREADING=0)
 * with a RAM transport - commands are fed from a script and the output
 * is captured and validated.
 */

#include "test_harness.h"
#include "qemu_semihost.h"
#include "qemu_backend.h"
#include <errno.h>
#include <stdlib.h>
#include <zep/kernel.h>
#include <zep/shell/shell.h>

LOG_MODULE_REGISTER(shell_test, LOG_LEVEL_INF);

static int cmd_add(const struct shell *sh, size_t argc, char **argv)
{
	long a, b;

	if (argc != 3) {
		shell_error(sh, "usage: add <a> <b>");
		return -EINVAL;
	}
	a = strtol(argv[1], NULL, 10);
	b = strtol(argv[2], NULL, 10);
	shell_print(sh, "sum=%ld", a + b);
	return 0;
}

SHELL_CMD_REGISTER(add, NULL, "add two numbers", cmd_add);

static int cmd_hello_stub(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);
	shell_print(sh, "hello from demo");
	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_demo,
	SHELL_CMD(hello, NULL, "say hello", cmd_hello_stub),
	SHELL_SUBCMD_SET_END);

SHELL_CMD_REGISTER(demo, &sub_demo, "demo commands", NULL);

static int cmd_showargs(const struct shell *sh, size_t argc, char **argv)
{
	for (size_t i = 0; i < argc; i++) {
		shell_print(sh, "argv[%u]=%s", (unsigned int)i, argv[i]);
	}
	return 0;
}

SHELL_CMD_REGISTER(showargs, NULL, "echo arguments", cmd_showargs);

SHELL_DEFINE(ztest_shell, "zep:~$ ", &ztest_shell_transport,
	     256, 0, SHELL_FLAG_CRLF_DEFAULT);

/* Drain the scripted input through the threadless shell. */
static void run_script(const char *script)
{
	ram_in_feed(script);
	while (ram_in_pos < ram_in_len) {
		shell_process(&ztest_shell);
	}
	/* one more pass to flush the last line */
	shell_process(&ztest_shell);
}

int main(void)
{
	ztest_suite = "shell";
	ztest_asserts = 0;
	ztest_failures = 0;

	int rc = shell_init(&ztest_shell, NULL,
			    (struct shell_backend_config_flags){},
			    false, LOG_LEVEL_INF);

	ZTEST_ASSERT(rc == 0);

	/* --- simple command execution --------------------------------- */
	ram_out_reset();
	run_script("add 2 40\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "sum=42");

	/* --- negative numbers ----------------------------------------- */
	ram_out_reset();
	run_script("add -5 3\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "sum=-2");

	/* --- arguments -------------------------------------------------- */
	ram_out_reset();
	run_script("showargs a b c\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "argv[0]=showargs");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "argv[1]=a");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "argv[3]=c");

	/* --- unknown command ------------------------------------------- */
	ram_out_reset();
	run_script("nosuchcmd\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "nosuchcmd");

	/* --- wrong argument count -------------------------------------- */
	ram_out_reset();
	run_script("add 1\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "usage: add <a> <b>");

	/* --- help ------------------------------------------------------- */
	ram_out_reset();
	run_script("help\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "add");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "showargs");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "demo");

	/* --- subcommand -------------------------------------------------- */
	ram_out_reset();
	run_script("demo hello\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "hello from demo");

	/* --- command history -------------------------------------------- */
	ram_out_reset();
	run_script("add 1 1\r\nadd 2 2\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "sum=2");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "sum=4");

	/* the built-in history command lists the stored entries */
	ram_out_reset();
	run_script("history\r\n");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "add 2 2");
	ZTEST_ASSERT_STRCONTAINS(ram_out_buf, "add 1 1");

	qemu_exit(ztest_report());
	return 0;
}

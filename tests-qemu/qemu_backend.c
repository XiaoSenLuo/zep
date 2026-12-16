/*
 * Application-side backend examples for the QEMU tests.
 *
 * This file is NOT part of libzep: it demonstrates how an application
 * writes its own backends against the zep core:
 *
 *  - a RAM/console shell transport (struct shell_transport_api)
 *  - a RAM log backend (LOG_BACKEND_DEFINE + LOG_OUTPUT_DEFINE)
 *
 * The TU is pulled into the link by a forward declaration of any symbol
 * it exports (see the test files referencing ztest_backend_*).
 */

#include <errno.h>
#include <string.h>
#include <zep/kernel.h>
#include <zep/shell/shell.h>
#include <zep/logging/log_backend.h>
#include <zep/logging/log_backend_std.h>
#include <zep/logging/log_output.h>
#include "qemu_backend.h"
#include "qemu_semihost.h"

/* ------------------------------------------------------------------ */
/* RAM shell transport                                                 */
/* ------------------------------------------------------------------ */

static size_t tx_written_total;

static int ram_transport_init(const struct shell_transport *transport,
			      const void *config,
			      shell_transport_handler_t evt_handler,
			      void *context)
{
	ARG_UNUSED(transport);
	ARG_UNUSED(config);
	ARG_UNUSED(evt_handler);
	ARG_UNUSED(context);
	return 0;
}

static int ram_transport_uninit(const struct shell_transport *transport)
{
	ARG_UNUSED(transport);
	return 0;
}

static int ram_transport_enable(const struct shell_transport *transport,
				bool blocking_tx)
{
	ARG_UNUSED(transport);
	ARG_UNUSED(blocking_tx);
	return 0;
}

static int ram_transport_write(const struct shell_transport *transport,
			       const void *data, size_t length, size_t *cnt)
{
	ARG_UNUSED(transport);
	ram_out_write(data, length);
	*cnt = length;
	tx_written_total += length;
	return 0;
}

static int ram_transport_read(const struct shell_transport *transport,
			      void *data, size_t length, size_t *cnt)
{
	size_t n = 0;

	ARG_UNUSED(transport);
	while (n < length && ram_in_pos < ram_in_len) {
		((uint8_t *)data)[n++] = ram_in_buf[ram_in_pos++];
	}
	*cnt = n;
	return 0;
}

static void ram_transport_update(const struct shell_transport *transport)
{
	ARG_UNUSED(transport);
}

static const struct shell_transport_api ram_transport_api = {
	.init = ram_transport_init,
	.uninit = ram_transport_uninit,
	.enable = ram_transport_enable,
	.write = ram_transport_write,
	.read = ram_transport_read,
	.update = ram_transport_update,
};

/* Transport instance + scripted input / captured output buffers. */
struct shell_transport ztest_shell_transport = {
	.api = &ram_transport_api,
	.ctx = NULL,
};

char ram_out_buf[RAM_OUT_BUF_SIZE];
size_t ram_out_len;

const char *ram_in_buf;
size_t ram_in_len;
size_t ram_in_pos;

void ram_out_write(const void *data, size_t len)
{
	const char *p = data;

	qemu_write(p, len);
	while (len-- > 0) {
		if (ram_out_len + 1 < RAM_OUT_BUF_SIZE) {
			ram_out_buf[ram_out_len++] = *p;
			ram_out_buf[ram_out_len] = '\0';
		}
		p++;
	}
}

void ram_out_reset(void)
{
	ram_out_len = 0;
	ram_out_buf[0] = '\0';
	tx_written_total = 0;
}

void ram_in_feed(const char *script)
{
	ram_in_buf = script;
	ram_in_len = strlen(script);
	ram_in_pos = 0;
}

size_t ram_tx_total(void)
{
	return tx_written_total;
}

/* ------------------------------------------------------------------ */
/* RAM log backend                                                     */
/* ------------------------------------------------------------------ */

static char log_out_buf[RAM_OUT_BUF_SIZE];
static size_t log_out_len;

const char *log_out_get(void)
{
	return log_out_buf;
}

void log_out_reset(void)
{
	log_out_len = 0;
	log_out_buf[0] = '\0';
}

static int log_backend_out(uint8_t *data, size_t length, void *ctx)
{
	ARG_UNUSED(ctx);
	qemu_write((const char *)data, length);
	for (size_t i = 0; i < length; i++) {
		if (log_out_len + 1 < sizeof(log_out_buf)) {
			log_out_buf[log_out_len++] = data[i];
			log_out_buf[log_out_len] = '\0';
		}
	}
	return (int)length;
}

LOG_OUTPUT_DEFINE(ztest_log_output, log_backend_out, NULL, 0);

static void process(const struct log_backend *const backend,
		     union log_msg_generic *msg)
{
	ARG_UNUSED(backend);
	log_output_msg_process(&ztest_log_output, &msg->log,
				log_backend_std_get_flags());
}

static void dropped(const struct log_backend *const backend, uint32_t cnt)
{
	ARG_UNUSED(backend);
	log_output_dropped_process(&ztest_log_output, cnt);
}

static void panic(const struct log_backend *const backend)
{
	ARG_UNUSED(backend);
}

static const struct log_backend_api ztest_log_backend_api = {
	.process = process,
	.dropped = dropped,
	.panic = panic,
};

/* The zep core discovers backends through the log_backend linker section;
 * test code pulls this TU into the link with a forward declaration of
 * ztest_log_backend_name ("backend via forward declaration"). */
const char *const ztest_log_backend_name = "ram";

const struct log_backend *ztest_backend_get(void)
{
	const struct log_backend *backend = NULL;

	STRUCT_SECTION_FOREACH(log_backend, b) {
		backend = b;
		break;
	}
	return backend;
}

LOG_BACKEND_DEFINE(ztest_log_backend, ztest_log_backend_api, true);

#ifndef QEMU_BACKEND_H_
#define QEMU_BACKEND_H_

#include <stddef.h>
#include <stdbool.h>
#include <zep/shell/shell.h>
#include <zep/logging/log_backend.h>
#include <zep/logging/log_output.h>

#define RAM_OUT_BUF_SIZE 8192

/* RAM shell transport (defined in qemu_backend.c). */
extern struct shell_transport ztest_shell_transport;

extern char ram_out_buf[RAM_OUT_BUF_SIZE];
extern size_t ram_out_len;
extern const char *ram_in_buf;
extern size_t ram_in_len;
extern size_t ram_in_pos;

void ram_out_write(const void *data, size_t len);
void ram_out_reset(void);
void ram_in_feed(const char *script);
size_t ram_tx_total(void);

/* RAM log backend (registered via linker section in qemu_backend.c).
 * The instance itself is static inside the backend TU; this exported
 * name is what test code forward-declares to pull the TU into the link
 * ("backend via forward declaration"). */
extern const char *const ztest_log_backend_name;

const struct log_backend *ztest_backend_get(void);

const char *log_out_get(void);
void log_out_reset(void);

#endif /* QEMU_BACKEND_H_ */

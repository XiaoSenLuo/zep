#ifndef QEMU_SEMIHOST_H_
#define QEMU_SEMIHOST_H_

#include <stddef.h>

void qemu_write0(const char *str);
void qemu_write(const char *buf, size_t len);
void qemu_exit(int code);

#endif /* QEMU_SEMIHOST_H_ */

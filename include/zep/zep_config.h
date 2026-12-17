/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Static replacement for Zephyr's Kconfig-generated autoconf.h for the
 * logging/shell port. Every default can be overridden on the compiler
 * command line (-DCONFIG_XXX=...).
 */

#ifndef ZEP_INCLUDE_ZEP_CONFIG_H_
#define ZEP_INCLUDE_ZEP_CONFIG_H_


#include "zep_custom.h"

/* ------------------------------------------------------------------ */
/* Kernel / platform                                                   */
/* ------------------------------------------------------------------ */

/* Default: no OS, single threaded. Set to 1 when the __weak hooks in
 * lib/os/zep_kernel_weak.c are overridden with a real RTOS. */
#ifndef CONFIG_MULTITHREADING
#define CONFIG_MULTITHREADING 0
#endif



#ifndef CONFIG_PRINTK
#define CONFIG_PRINTK 1
#endif

/* ------------------------------------------------------------------ */
/* cbprintf                                                            */
/* ------------------------------------------------------------------ */

/* Exactly one of COMPLETE / NANO must be selected (see lib/cbprintf). */
#ifndef CONFIG_CBPRINTF_COMPLETE
#define CONFIG_CBPRINTF_COMPLETE 1
#endif
#ifndef CONFIG_CBPRINTF_NANO
#define CONFIG_CBPRINTF_NANO 0
#endif
#ifndef CONFIG_CBPRINTF_FP_SUPPORT
#define CONFIG_CBPRINTF_FP_SUPPORT 0
#endif
#ifndef CONFIG_CBPRINTF_FULL_INTEGRAL
#define CONFIG_CBPRINTF_FULL_INTEGRAL 1
#endif

#ifndef CONFIG_CBPRINTF_PACKAGE_LONGDOUBLE
#define CONFIG_CBPRINTF_PACKAGE_LONGDOUBLE 0
#endif
#ifndef CONFIG_CBPRINTF_PACKAGE_APPEND_RO_STR_LOC
#define CONFIG_CBPRINTF_PACKAGE_APPEND_RO_STR_LOC 0
#endif
#ifndef CONFIG_CBPRINTF_PACKAGE_HEADER_STORE_CREATION_FLAGS
#define CONFIG_CBPRINTF_PACKAGE_HEADER_STORE_CREATION_FLAGS 1
#endif

/* ------------------------------------------------------------------ */
/* smf                                                             */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_SMF_ANCESTOR_SUPPORT
#define CONFIG_SMF_ANCESTOR_SUPPORT 1
#endif

#ifndef CONFIG_SMF_INITIAL_TRANSITION
#define CONFIG_SMF_INITIAL_TRANSITION 1
#endif

#ifndef CONFIG_SMF_INSTRUMENTATION
#define CONFIG_SMF_INSTRUMENTATION 1
#endif


/* ------------------------------------------------------------------ */
/* Logging                                                             */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_LOG
#define CONFIG_LOG 1
#endif
#ifndef CONFIG_LOG_OUTPUT
#define CONFIG_LOG_OUTPUT 1
#endif

/* Deferred mode stores messages in a static mpsc_pbuf pool; the
 * application drains it by polling log_process(). */
#ifndef CONFIG_LOG_MODE_DEFERRED
#define CONFIG_LOG_MODE_DEFERRED 1
#endif
#ifndef CONFIG_LOG_MODE_IMMEDIATE
#define CONFIG_LOG_MODE_IMMEDIATE 0
#endif
#ifndef CONFIG_MPSC_PBUF
#define CONFIG_MPSC_PBUF 1
#endif
#ifndef CONFIG_LOG_BUFFER_SIZE
#define CONFIG_LOG_BUFFER_SIZE 256
#endif
/* Drop oldest messages when the buffer is full. */
#ifndef CONFIG_LOG_MODE_OVERFLOW
#define CONFIG_LOG_MODE_OVERFLOW 1
#endif

#ifndef CONFIG_LOG_PROCESS_THREAD
#define CONFIG_LOG_PROCESS_THREAD 0
#endif
#ifndef CONFIG_LOG_PROCESS_THREAD_SLEEP_MS
#define CONFIG_LOG_PROCESS_THREAD_SLEEP_MS 10
#endif
#ifndef CONFIG_LOG_PROCESS_THREAD_STACK_SIZE
#define CONFIG_LOG_PROCESS_THREAD_STACK_SIZE 2048
#endif
#ifndef CONFIG_LOG_PROCESS_THREAD_PRIORITY
#define CONFIG_LOG_PROCESS_THREAD_PRIORITY 14
#endif

#ifndef CONFIG_LOG_DOMAIN_NAME
#define CONFIG_LOG_DOMAIN_NAME ""
#endif

#ifndef CONFIG_LOG_DEFAULT_LEVEL
#define CONFIG_LOG_DEFAULT_LEVEL 3
#endif
#ifndef CONFIG_LOG_MAX_LEVEL
#define CONFIG_LOG_MAX_LEVEL 4
#endif

/* Output formatting (upstream defaults). */
#ifndef CONFIG_LOG_FUNC_NAME_PREFIX_DBG
#define CONFIG_LOG_FUNC_NAME_PREFIX_DBG 1
#endif
#ifndef CONFIG_LOG_FUNC_NAME_PREFIX_INF
#define CONFIG_LOG_FUNC_NAME_PREFIX_INF 1
#endif
#ifndef CONFIG_LOG_FUNC_NAME_PREFIX_WRN
#define CONFIG_LOG_FUNC_NAME_PREFIX_WRN 1
#endif
#ifndef CONFIG_LOG_FUNC_NAME_PREFIX_ERR
#define CONFIG_LOG_FUNC_NAME_PREFIX_ERR 1
#endif
#ifndef CONFIG_LOG_FUNC_NAME_SUFFIX
#define CONFIG_LOG_FUNC_NAME_SUFFIX "()"
#endif
#ifndef CONFIG_LOG_THREAD_NAME_PREFIX
#define CONFIG_LOG_THREAD_NAME_PREFIX 0
#endif
#ifndef CONFIG_LOG_DOMAIN_ID
#define CONFIG_LOG_DOMAIN_ID 0
#endif
#ifndef CONFIG_LOG_TAG_MAX_LEN
#define CONFIG_LOG_TAG_MAX_LEN 0
#endif
#ifndef CONFIG_LOG_SIMPLE_MSG_OPTIMIZE
#define CONFIG_LOG_SIMPLE_MSG_OPTIMIZE 0
#endif
#ifndef CONFIG_LOG_RUNTIME_FILTERING
#define CONFIG_LOG_RUNTIME_FILTERING 1
#endif
#ifndef CONFIG_LOG_FAILURE_REPORT_PERIOD
#define CONFIG_LOG_FAILURE_REPORT_PERIOD 0
#endif
#ifndef CONFIG_LOG_MEM_UTILIZATION
#define CONFIG_LOG_MEM_UTILIZATION 0
#endif
#ifndef CONFIG_LOG_PRINTK
#define CONFIG_LOG_PRINTK 0
#endif
#ifndef CONFIG_LOG_PRINTK_MAX_STRING_LENGTH
#define CONFIG_LOG_PRINTK_MAX_STRING_LENGTH 128
#endif

/* Multidomain (requires user-provided zephyr/ipc/ipc_service.h). */
#ifndef CONFIG_LOG_DOMAIN_ID
#define CONFIG_LOG_DOMAIN_ID 0
#endif

/* Frontends (require external drivers/modules when enabled). */
#ifndef CONFIG_LOG_FRONTEND
#define CONFIG_LOG_FRONTEND 0
#endif


/* ------------------------------------------------------------------ */
/* Shell                                                               */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_SHELL
#define CONFIG_SHELL 1
#endif
#ifndef CONFIG_SHELL_LOG_BACKEND
#define CONFIG_SHELL_LOG_BACKEND 1
#endif
#ifndef CONFIG_SHELL_AUTOSTART
#define CONFIG_SHELL_AUTOSTART 1
#endif
#ifndef CONFIG_SHELL_HELP
#define CONFIG_SHELL_HELP 1
#endif
#ifndef CONFIG_SHELL_CMDS
#define CONFIG_SHELL_CMDS 1
#endif
#ifndef CONFIG_SHELL_HISTORY
#define CONFIG_SHELL_HISTORY 1
#endif
#ifndef CONFIG_SHELL_HISTORY_BUFFER
#define CONFIG_SHELL_HISTORY_BUFFER 512
#endif
#ifndef CONFIG_SHELL_WILDCARD
#define CONFIG_SHELL_WILDCARD 1
#endif
#ifndef CONFIG_SHELL_STACK_SIZE
#define CONFIG_SHELL_STACK_SIZE 2048
#endif
#ifndef CONFIG_SHELL_PRINTF_BUFF_SIZE
#define CONFIG_SHELL_PRINTF_BUFF_SIZE 32
#endif
#ifndef CONFIG_SHELL_PRINTF_AUTOFLUSH
#define CONFIG_SHELL_PRINTF_AUTOFLUSH 0
#endif
#ifndef CONFIG_SHELL_LOG_LEVEL
#define CONFIG_SHELL_LOG_LEVEL 0
#endif
#ifndef CONFIG_SHELL_STATS
#define CONFIG_SHELL_STATS 1
#endif
#ifndef CONFIG_SHELL_METAKEYS
#define CONFIG_SHELL_METAKEYS 1
#endif
#ifndef CONFIG_SHELL_END_OF_LINE_ON_EOF
#define CONFIG_SHELL_END_OF_LINE_ON_EOF 1
#endif
#ifndef CONFIG_SHELL_CMD_BUFF_SIZE
#define CONFIG_SHELL_CMD_BUFF_SIZE 128
#endif

/* Optional shell device helpers (need a device model on the user side). */
#ifndef CONFIG_ZEP_DEVICE_API
#define CONFIG_ZEP_DEVICE_API 0
#endif

/* ------------------------------------------------------------------ */
/* sys_heap                                                            */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_SYS_HEAP_LOG_LEVEL
#define CONFIG_SYS_HEAP_LOG_LEVEL 0
#endif
#ifndef CONFIG_SYS_HEAP_HARDENING_LEVEL
#define CONFIG_SYS_HEAP_HARDENING_LEVEL 0
#endif
#ifndef CONFIG_SYS_HEAP_ALLOC_LOOPS
#define CONFIG_SYS_HEAP_ALLOC_LOOPS 10
#endif

#ifndef CONFIG_SPSC_PBUF_CACHE_ALWAYS
#define CONFIG_SPSC_PBUF_CACHE_ALWAYS 0
#endif
#ifndef CONFIG_SPSC_PBUF_CACHE_FLAG
#define CONFIG_SPSC_PBUF_CACHE_FLAG 0
#endif
#ifndef CONFIG_SPSC_PBUF_UTILIZATION
#define CONFIG_SPSC_PBUF_UTILIZATION 0
#endif

#ifndef CONFIG_SYS_HEAP_RUNTIME_STATS
#define CONFIG_SYS_HEAP_RUNTIME_STATS 0
#endif
#ifndef CONFIG_SYS_HEAP_INFO
#define CONFIG_SYS_HEAP_INFO 0
#endif
#ifndef CONFIG_SYS_HEAP_VALIDATE
#define CONFIG_SYS_HEAP_VALIDATE 0
#endif
#ifndef CONFIG_HEAP_LISTENER
#define CONFIG_HEAP_LISTENER 0
#endif
#ifndef CONFIG_MULTI_HEAP
#define CONFIG_MULTI_HEAP 0
#endif

/* ------------------------------------------------------------------ */
/* Auto-detected platform properties                                   */
/* ------------------------------------------------------------------ */

#if UINTPTR_MAX == 0xFFFFFFFFFFFFFFFFu
#ifndef CONFIG_64BIT
#define CONFIG_64BIT 1
#endif
#endif

#ifndef CONFIG_SYS_CLOCK_TICKS_PER_SEC
/* Matches the 1 kHz default of the weak time base in zep/kernel.h. */
#define CONFIG_SYS_CLOCK_TICKS_PER_SEC 1000
#endif

/* ------------------------------------------------------------------ */
/* Logging: additional knobs (upstream defaults)                        */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_LOG_BLOCK_IN_THREAD_TIMEOUT_MS
#define CONFIG_LOG_BLOCK_IN_THREAD_TIMEOUT_MS 1000
#endif
#ifndef CONFIG_LOG_CORE_INIT_PRIORITY
#define CONFIG_LOG_CORE_INIT_PRIORITY 0
#endif
#ifndef CONFIG_LOG_OVERRIDE_LEVEL
#define CONFIG_LOG_OVERRIDE_LEVEL 0
#endif
#ifndef CONFIG_LOG_RUNTIME_DEFAULT_LEVEL
#define CONFIG_LOG_RUNTIME_DEFAULT_LEVEL CONFIG_LOG_DEFAULT_LEVEL
#endif
#ifndef CONFIG_LOG_IMMEDIATE_CLEAN_OUTPUT
#define CONFIG_LOG_IMMEDIATE_CLEAN_OUTPUT 0
#endif
#ifndef CONFIG_LOG_TEST_CLEAR_MESSAGE_SPACE
#define CONFIG_LOG_TEST_CLEAR_MESSAGE_SPACE 0
#endif
#ifndef CONFIG_LOG_DICTIONARY_SUPPORT
#define CONFIG_LOG_DICTIONARY_SUPPORT 0
#endif
#ifndef CONFIG_LOG_CUSTOM_FORMAT_SUPPORT
#define CONFIG_LOG_CUSTOM_FORMAT_SUPPORT 0
#endif
#ifndef CONFIG_LOG_FMT_SECTION_STRIP
#define CONFIG_LOG_FMT_SECTION_STRIP 0
#endif
#ifndef CONFIG_LOG_FRONTEND_OPT_API
#define CONFIG_LOG_FRONTEND_OPT_API 0
#endif
#ifndef CONFIG_LOG_PROCESS_THREAD_STARTUP_DELAY_MS
#define CONFIG_LOG_PROCESS_THREAD_STARTUP_DELAY_MS 0
#endif
#ifndef CONFIG_LOG_PROCESS_TRIGGER_THRESHOLD
#define CONFIG_LOG_PROCESS_TRIGGER_THRESHOLD 0
#endif
#ifndef CONFIG_LOG_PROCESSING_LATENCY_US
#define CONFIG_LOG_PROCESSING_LATENCY_US 0
#endif
#ifndef CONFIG_LOG_RATELIMIT_INTERVAL_MS
#define CONFIG_LOG_RATELIMIT_INTERVAL_MS 1000
#endif
#ifndef CONFIG_LOG_RATELIMIT_FALLBACK_DROP
#define CONFIG_LOG_RATELIMIT_FALLBACK_DROP 0
#endif
#ifndef CONFIG_LOG_REMOTE_DOMAIN_MAX_COUNT
#define CONFIG_LOG_REMOTE_DOMAIN_MAX_COUNT 1
#endif
#ifndef CONFIG_LOG_SOURCE_NAME_CACHE_ENTRY_COUNT
#define CONFIG_LOG_SOURCE_NAME_CACHE_ENTRY_COUNT 4
#endif
#ifndef CONFIG_LOG_SOURCE_NAME_CACHE_ENTRY_SIZE
#define CONFIG_LOG_SOURCE_NAME_CACHE_ENTRY_SIZE 32
#endif
#ifndef CONFIG_LOG_DOMAIN_NAME_CACHE_ENTRY_COUNT
#define CONFIG_LOG_DOMAIN_NAME_CACHE_ENTRY_COUNT 4
#endif
#ifndef CONFIG_LOG_DOMAIN_NAME_CACHE_ENTRY_SIZE
#define CONFIG_LOG_DOMAIN_NAME_CACHE_ENTRY_SIZE 32
#endif
#ifndef CONFIG_LOG_FLUSH_SLEEP_US
#define CONFIG_LOG_FLUSH_SLEEP_US 1000
#endif
#ifndef CONFIG_LOG_INFO_COLOR_GREEN
#define CONFIG_LOG_INFO_COLOR_GREEN 1
#endif
#ifndef CONFIG_LOG_DBG_COLOR_BLUE
#define CONFIG_LOG_DBG_COLOR_BLUE 1
#endif
#ifndef CONFIG_LOG_OUTPUT_FORMAT_LINUX_TIMESTAMP
#define CONFIG_LOG_OUTPUT_FORMAT_LINUX_TIMESTAMP 0
#endif
#ifndef CONFIG_LOG_OUTPUT_FORMAT_CUSTOM_TIMESTAMP
#define CONFIG_LOG_OUTPUT_FORMAT_CUSTOM_TIMESTAMP 0
#endif
#ifndef CONFIG_LOG_OUTPUT_FORMAT_ISO8601_TIMESTAMP
#define CONFIG_LOG_OUTPUT_FORMAT_ISO8601_TIMESTAMP 0
#endif
#ifndef CONFIG_LOG_OUTPUT_FORMAT_DATE_TIMESTAMP
#define CONFIG_LOG_OUTPUT_FORMAT_DATE_TIMESTAMP 0
#endif
#ifndef CONFIG_LOG_BACKEND_SHOW_COLOR
#define CONFIG_LOG_BACKEND_SHOW_COLOR 1
#endif
#ifndef CONFIG_LOG_BACKEND_SHOW_LEVEL
#define CONFIG_LOG_BACKEND_SHOW_LEVEL 1
#endif
#ifndef CONFIG_LOG_BACKEND_SHOW_TIMESTAMP
#define CONFIG_LOG_BACKEND_SHOW_TIMESTAMP 1
#endif
#ifndef CONFIG_LOG_BACKEND_SKIP_SOURCE
#define CONFIG_LOG_BACKEND_SKIP_SOURCE 0
#endif
#ifndef CONFIG_LOG_BACKEND_FORMAT_TIMESTAMP
#define CONFIG_LOG_BACKEND_FORMAT_TIMESTAMP 1
#endif
#ifndef CONFIG_LOG_BACKEND_CRLF_LFONLY
#define CONFIG_LOG_BACKEND_CRLF_LFONLY 0
#endif
#ifndef CONFIG_LOG_BACKEND_CRLF_NONE
#define CONFIG_LOG_BACKEND_CRLF_NONE 0
#endif
#ifndef CONFIG_LOG_BACKEND_NET
#define CONFIG_LOG_BACKEND_NET 0
#endif
#ifndef CONFIG_LOG_MIPI_SYST_ENABLE
#define CONFIG_LOG_MIPI_SYST_ENABLE 0
#endif
#ifndef CONFIG_LOG_FRONTEND_STMESP_GUARANTEED_ACCESS
#define CONFIG_LOG_FRONTEND_STMESP_GUARANTEED_ACCESS 0
#endif
#ifndef CONFIG_LOG_FRONTEND_STMESP_TP_CHAN_BASE
#define CONFIG_LOG_FRONTEND_STMESP_TP_CHAN_BASE 0
#endif

/* ------------------------------------------------------------------ */
/* Shell: additional knobs (upstream defaults)                          */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_SHELL_ARGC_MAX
#define CONFIG_SHELL_ARGC_MAX 20
#endif
#ifndef CONFIG_SHELL_BYPASS_READ_BUF_SIZE
#define CONFIG_SHELL_BYPASS_READ_BUF_SIZE 20
#endif
#ifndef CONFIG_SHELL_DEFAULT_TERMINAL_HEIGHT
#define CONFIG_SHELL_DEFAULT_TERMINAL_HEIGHT 24
#endif
#ifndef CONFIG_SHELL_DEFAULT_TERMINAL_WIDTH
#define CONFIG_SHELL_DEFAULT_TERMINAL_WIDTH 80
#endif
#ifndef CONFIG_SHELL_ECHO_STATUS
#define CONFIG_SHELL_ECHO_STATUS 1
#endif
#ifndef CONFIG_SHELL_BACKSPACE_MODE_DELETE
#define CONFIG_SHELL_BACKSPACE_MODE_DELETE 1
#endif
#ifndef CONFIG_SHELL_ASCII_FILTER
#define CONFIG_SHELL_ASCII_FILTER 0
#endif
#ifndef CONFIG_SHELL_TAB
#define CONFIG_SHELL_TAB 1
#endif
#ifndef CONFIG_SHELL_TAB_AUTOCOMPLETION
#define CONFIG_SHELL_TAB_AUTOCOMPLETION 1
#endif
#ifndef CONFIG_SHELL_VT100_COLORS
#define CONFIG_SHELL_VT100_COLORS 1
#endif
#ifndef CONFIG_SHELL_VT100_COMMANDS
#define CONFIG_SHELL_VT100_COMMANDS 1
#endif
#ifndef CONFIG_SHELL_PROMPT_BUFF_SIZE
#define CONFIG_SHELL_PROMPT_BUFF_SIZE 32
#endif
#ifndef CONFIG_SHELL_PROMPT_CHANGE
#define CONFIG_SHELL_PROMPT_CHANGE 1
#endif
#ifndef CONFIG_SHELL_START_OBSCURED
#define CONFIG_SHELL_START_OBSCURED 0
#endif
#ifndef CONFIG_SHELL_CMD_ROOT
#define CONFIG_SHELL_CMD_ROOT ""
#endif

#ifndef CONFIG_SHELL_CMDS_RESIZE
#define CONFIG_SHELL_CMDS_RESIZE 1
#endif
#ifndef CONFIG_SHELL_CMDS_RETURN_VALUE
#define CONFIG_SHELL_CMDS_RETURN_VALUE 1
#endif
#ifndef CONFIG_SHELL_CMDS_SELECT
#define CONFIG_SHELL_CMDS_SELECT 1
#endif
#ifndef CONFIG_SHELL_MSG_CMD_NOT_FOUND
#define CONFIG_SHELL_MSG_CMD_NOT_FOUND 1
#endif
#ifndef CONFIG_SHELL_MSG_SPECIFY_SUBCOMMAND
#define CONFIG_SHELL_MSG_SPECIFY_SUBCOMMAND 1
#endif
#ifndef CONFIG_SHELL_HELP_ON_WRONG_ARGUMENT_COUNT
#define CONFIG_SHELL_HELP_ON_WRONG_ARGUMENT_COUNT 1
#endif
#ifndef CONFIG_SHELL_HELP_OPT_PARSE
#define CONFIG_SHELL_HELP_OPT_PARSE 1
#endif
#ifndef CONFIG_SHELL_THREAD_PRIORITY
#define CONFIG_SHELL_THREAD_PRIORITY 14
#endif
#ifndef CONFIG_SHELL_THREAD_PRIORITY_OVERRIDE
#define CONFIG_SHELL_THREAD_PRIORITY_OVERRIDE 0
#endif
#ifndef CONFIG_SHELL_TX_TIMEOUT_MS
#define CONFIG_SHELL_TX_TIMEOUT_MS 500
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_LEVEL
#define CONFIG_SHELL_LOG_OUTPUT_LEVEL 3
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_TIMESTAMP
#define CONFIG_SHELL_LOG_OUTPUT_TIMESTAMP 1
#endif
#ifndef CONFIG_SHELL_LOG_FORMAT_TIMESTAMP
#define CONFIG_SHELL_LOG_FORMAT_TIMESTAMP 1
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_SKIP_SOURCE
#define CONFIG_SHELL_LOG_OUTPUT_SKIP_SOURCE 0
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_CRLF_LFONLY
#define CONFIG_SHELL_LOG_OUTPUT_CRLF_LFONLY 0
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_CRLF_NONE
#define CONFIG_SHELL_LOG_OUTPUT_CRLF_NONE 0
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_THREAD
#define CONFIG_SHELL_LOG_OUTPUT_THREAD 1
#endif
#ifndef CONFIG_SHELL_LOG_OUTPUT_OVERFLOW
#define CONFIG_SHELL_LOG_OUTPUT_OVERFLOW 0
#endif

/* ------------------------------------------------------------------ */
/* Platform feature flags (defaults for the no-OS port)                */
/* ------------------------------------------------------------------ */

#ifndef CONFIG_THREAD_NAME
#define CONFIG_THREAD_NAME 0
#endif

#endif /* ZEP_INCLUDE_ZEP_CONFIG_H_ */

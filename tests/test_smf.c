/* State Machine Framework component tests (smf.h + lib/smf/smf.c). */
#include <string.h>
#include <unity.h>
#include <zep/smf.h>

#define MAX_LOG 32

struct test_ctx {
	struct smf_ctx ctx;
	int log[MAX_LOG];
	int log_idx;
};

static struct test_ctx tc;

static void log_event(char tag, int n)
{
	if (tc.log_idx < MAX_LOG) {
		/* encode: 'e'/'x'/'r' + state index */
		tc.log[tc.log_idx++] = (tag << 8) | n;
	}
}

#define DEF_STATE(_name, _idx, _parent, _initial)                                         \
	static void _name##_entry(void *o)                                                \
	{                                                                                \
		ARG_UNUSED(o);                                                           \
		log_event('e', _idx);                                                \
	}                                                                               \
	static enum smf_state_result _name##_run(void *o)                                 \
	{                                                                                \
		ARG_UNUSED(o);                                                           \
		log_event('r', _idx);                                                  \
		return SMF_EVENT_PROPAGATE;                                               \
	}                                                                               \
	static void _name##_exit(void *o)                                                \
	{                                                                                \
		ARG_UNUSED(o);                                                           \
		log_event('x', _idx);                                                 \
	}                                                                               \
	static const struct smf_state _name = SMF_CREATE_STATE(_name##_entry,        \
							      _name##_run,      \
							      _name##_exit,     \
							      _parent, _initial)

/* flat machine: A(0) <-> B(1), terminal T(2) */
DEF_STATE(state_a, 0, NULL, NULL);
DEF_STATE(state_b, 1, NULL, NULL);
DEF_STATE(state_t, 2, NULL, NULL);

/* hierarchical machine:
 * parent P(3) with children C1(4), C2(5); other root O(6)
 * P has initial transition to C1.
 */
static const struct smf_state state_p;
static const struct smf_state state_c1;
static const struct smf_state state_c2;

DEF_STATE(state_c1, 4, &state_p, NULL);
DEF_STATE(state_c2, 5, &state_p, NULL);
DEF_STATE(state_p, 3, NULL, &state_c1);
DEF_STATE(state_o, 6, NULL, NULL);

static int expect_log(const int *expected, int len)
{
	if (tc.log_idx != len) {
		return -1;
	}
	for (int i = 0; i < len; i++) {
		if (tc.log[i] != expected[i]) {
			return -1;
		}
	}
	return 0;
}

static void reset_ctx(const struct smf_state *init)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, init);
	tc.log_idx = 0;
}

void setUp(void)
{
	memset(&tc, 0, sizeof(tc));
}

void tearDown(void) {}

void test_smf_set_initial_runs_entry(void)
{
	smf_set_initial(&tc.ctx, &state_a);
	TEST_ASSERT_EQUAL_PTR(&state_a, smf_get_current_leaf_state(&tc.ctx));
	TEST_ASSERT_EQUAL_PTR(&state_a, smf_get_current_executing_state(&tc.ctx));
	TEST_ASSERT_EQUAL_INT(1, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 0, tc.log[0]);
}

void test_smf_run_state_runs_current(void)
{
	smf_set_initial(&tc.ctx, &state_a);
	tc.log_idx = 0;

	TEST_ASSERT_EQUAL_INT32(0, smf_run_state(&tc.ctx));
	TEST_ASSERT_EQUAL_INT(1, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('r' << 8) | 0, tc.log[0]);
}

void test_smf_flat_transition_exit_entry_order(void)
{
	reset_ctx(&state_a);

	smf_set_state(&tc.ctx, &state_b);
	TEST_ASSERT_EQUAL_PTR(&state_b, smf_get_current_leaf_state(&tc.ctx));
	TEST_ASSERT_EQUAL_INT(2, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 0, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 1, tc.log[1]);
}

void test_smf_self_transition_runs_exit_and_entry(void)
{
	reset_ctx(&state_a);

	smf_set_state(&tc.ctx, &state_a);
	TEST_ASSERT_EQUAL_INT(2, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 0, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 0, tc.log[1]);
}

void test_smf_terminate(void)
{
	reset_ctx(&state_a);

	smf_set_terminate(&tc.ctx, 42);
	TEST_ASSERT_EQUAL_INT32(42, smf_run_state(&tc.ctx));
	/* further runs keep returning the terminate value */
	TEST_ASSERT_EQUAL_INT32(42, smf_run_state(&tc.ctx));
}

void test_smf_null_state_is_error_no_transition(void)
{
	reset_ctx(&state_a);

	smf_set_state(&tc.ctx, NULL);
	/* current state unchanged, no exit/entry executed */
	TEST_ASSERT_EQUAL_PTR(&state_a, smf_get_current_leaf_state(&tc.ctx));
	TEST_ASSERT_EQUAL_INT(0, tc.log_idx);
}

void test_smf_hsm_initial_transition_followed(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_p);
	/* set_initial must descend into the deepest initial state */
	TEST_ASSERT_EQUAL_PTR(&state_c1, smf_get_current_leaf_state(&tc.ctx));
	/* entry order: P (parent first), then C1 */
	TEST_ASSERT_EQUAL_INT(2, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 3, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 4, tc.log[1]);
}

void test_smf_hsm_run_propagates_to_parent(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_p);
	tc.log_idx = 0;

	TEST_ASSERT_EQUAL_INT32(0, smf_run_state(&tc.ctx));
	/* child run first, then parent run */
	TEST_ASSERT_EQUAL_INT(2, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('r' << 8) | 4, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('r' << 8) | 3, tc.log[1]);
}

void test_smf_hsm_sibling_transition_skips_parent_entry_exit(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_p);
	tc.log_idx = 0;

	smf_set_state(&tc.ctx, &state_c2);
	/* sibling transition: parent entry/exit must NOT run */
	TEST_ASSERT_EQUAL_INT(2, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 4, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 5, tc.log[1]);
	TEST_ASSERT_EQUAL_PTR(&state_c2, smf_get_current_leaf_state(&tc.ctx));
}

void test_smf_hsm_transition_out_of_parent_runs_exits(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_p);
	tc.log_idx = 0;

	smf_set_state(&tc.ctx, &state_o);
	/* exits: C1 then P; entry: O */
	TEST_ASSERT_EQUAL_INT(3, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 4, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 3, tc.log[1]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 6, tc.log[2]);
}

void test_smf_hsm_transition_into_parent_runs_initial_chain(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_o);
	tc.log_idx = 0;

	smf_set_state(&tc.ctx, &state_p);
	/* entry: P then C1 (via initial transition); no exits beyond O itself */
	TEST_ASSERT_EQUAL_PTR(&state_c1, smf_get_current_leaf_state(&tc.ctx));
	TEST_ASSERT_EQUAL_INT(3, tc.log_idx);
	TEST_ASSERT_EQUAL_INT(('x' << 8) | 6, tc.log[0]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 3, tc.log[1]);
	TEST_ASSERT_EQUAL_INT(('e' << 8) | 4, tc.log[2]);
}

/* ---- instrumentation hooks ---- */

static int action_calls;
static int transition_calls;
static int error_calls;
static int last_error;
static enum smf_action_type last_action_type;

static void on_action(struct smf_ctx *ctx, const struct smf_state *state,
		      enum smf_action_type type)
{
	ARG_UNUSED(ctx);
	ARG_UNUSED(state);
	action_calls++;
	last_action_type = type;
}

static void on_transition(struct smf_ctx *ctx, const struct smf_state *source,
			  const struct smf_state *dest)
{
	ARG_UNUSED(ctx);
	TEST_ASSERT_EQUAL_PTR(&state_a, source);
	TEST_ASSERT_EQUAL_PTR(&state_b, dest);
	transition_calls++;
}

static void on_error(struct smf_ctx *ctx, int code)
{
	ARG_UNUSED(ctx);
	error_calls++;
	last_error = code;
}

static const struct smf_hooks hooks = {
	.on_transition = on_transition,
	.on_action = on_action,
	.on_error = on_error,
};

void test_smf_hooks_actions_and_transition(void)
{
	action_calls = 0;
	transition_calls = 0;
	error_calls = 0;

	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_a);
	smf_set_hooks(&tc.ctx, &hooks);
	tc.log_idx = 0;
	action_calls = 0;

	smf_set_state(&tc.ctx, &state_b);
	TEST_ASSERT_EQUAL_INT(2, action_calls); /* exit A + entry B */
	TEST_ASSERT_EQUAL_INT(1, transition_calls);
	TEST_ASSERT_EQUAL_INT(SMF_ACTION_ENTRY, last_action_type);

	action_calls = 0;
	smf_run_state(&tc.ctx);
	TEST_ASSERT_EQUAL_INT(1, action_calls);
	TEST_ASSERT_EQUAL_INT(SMF_ACTION_RUN, last_action_type);
}

void test_smf_hooks_null_hooks_are_ignored(void)
{
	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_a);
	smf_set_hooks(&tc.ctx, NULL);
	tc.log_idx = 0;

	smf_set_state(&tc.ctx, &state_b);
	TEST_ASSERT_EQUAL_PTR(&state_b, smf_get_current_leaf_state(&tc.ctx));
}

void test_smf_hooks_error_codes(void)
{
	error_calls = 0;
	last_error = 0;

	memset(&tc, 0, sizeof(tc));
	smf_set_initial(&tc.ctx, &state_a);
	smf_set_hooks(&tc.ctx, &hooks);

	smf_set_state(&tc.ctx, NULL);
	TEST_ASSERT_EQUAL_INT(1, error_calls);
	TEST_ASSERT_EQUAL_INT(SMF_ERR_NULL_TRANSITION, last_error);
}

void test_smf_previous_state_tracking(void)
{
	reset_ctx(&state_a);
	TEST_ASSERT_EQUAL_PTR(NULL, tc.ctx.previous);

	smf_set_state(&tc.ctx, &state_b);
	TEST_ASSERT_EQUAL_PTR(&state_a, tc.ctx.previous);
	TEST_ASSERT_EQUAL_PTR(&state_b, tc.ctx.current);
}

void test_smf_smf_ctx_macro(void)
{
	reset_ctx(&state_a);
	struct smf_ctx *ctx_via_macro = SMF_CTX(&tc);

	TEST_ASSERT_EQUAL_PTR(&tc.ctx, ctx_via_macro);
}

void test_smf_flat_handled_stops_propagation(void)
{
	/* A run that handles the event: nothing else must run */
	reset_ctx(&state_a);
	TEST_ASSERT_EQUAL_INT32(0, smf_run_state(&tc.ctx));
}

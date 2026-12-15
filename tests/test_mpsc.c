/* MPSC lock-free queue component tests (sys/mpsc_lockfree.h). */
#include <string.h>
#include <unity.h>
#include <zep/sys/mpsc_lockfree.h>

void setUp(void) {}
void tearDown(void) {}

struct mpsc_node_data {
	struct mpsc_node node;
	int value;
};

static struct mpsc queue;

void test_mpsc_init_and_pop_empty(void)
{
	mpsc_init(&queue);
	TEST_ASSERT_NULL(mpsc_pop(&queue));
}

void test_mpsc_push_pop_fifo(void)
{
	struct mpsc_node_data n[4];

	mpsc_init(&queue);
	for (int i = 0; i < 4; i++) {
		n[i].value = i;
		mpsc_push(&queue, &n[i].node);
	}
	for (int i = 0; i < 4; i++) {
		struct mpsc_node *node = mpsc_pop(&queue);

		TEST_ASSERT_NOT_NULL(node);
		struct mpsc_node_data *d = CONTAINER_OF(node, struct mpsc_node_data, node);

		TEST_ASSERT_EQUAL_INT(i, d->value);
	}
	TEST_ASSERT_NULL(mpsc_pop(&queue));
}

void test_mpsc_static_initializer(void)
{
	struct mpsc q = MPSC_INIT(q);

	TEST_ASSERT_NULL(mpsc_pop(&q));
	struct mpsc_node_data n = {.value = 7};

	mpsc_push(&q, &n.node);
	struct mpsc_node *node = mpsc_pop(&q);

	TEST_ASSERT_NOT_NULL(node);
	TEST_ASSERT_EQUAL_PTR(&n.node, node);
	TEST_ASSERT_NULL(mpsc_pop(&q));
}

void test_mpsc_interleaved_push_pop(void)
{
	struct mpsc_node_data n[6];

	mpsc_init(&queue);

	mpsc_push(&queue, &n[0].node);
	mpsc_push(&queue, &n[1].node);
	n[0].value = 0;
	n[1].value = 1;

	struct mpsc_node *node = mpsc_pop(&queue);

	TEST_ASSERT_EQUAL_PTR(&n[0].node, node);

	mpsc_push(&queue, &n[2].node);
	n[2].value = 2;

	node = mpsc_pop(&queue);
	TEST_ASSERT_EQUAL_PTR(&n[1].node, node);
	node = mpsc_pop(&queue);
	TEST_ASSERT_EQUAL_PTR(&n[2].node, node);
	TEST_ASSERT_NULL(mpsc_pop(&queue));
}

void test_mpsc_reuse_nodes(void)
{
	struct mpsc_node_data n[2];

	mpsc_init(&queue);
	for (int round = 0; round < 8; round++) {
		n[0].value = round;
		n[1].value = round;
		mpsc_push(&queue, &n[0].node);
		mpsc_push(&queue, &n[1].node);
		TEST_ASSERT_EQUAL_PTR(&n[0].node, mpsc_pop(&queue));
		TEST_ASSERT_EQUAL_PTR(&n[1].node, mpsc_pop(&queue));
		TEST_ASSERT_NULL(mpsc_pop(&queue));
	}
}

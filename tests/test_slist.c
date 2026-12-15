/* singly-linked list component tests (sys/slist.h + list_gen.h). */
#include <string.h>
#include <unity.h>
#include <zep/sys/slist.h>

struct item {
	int value;
	sys_snode_t node;
};

static sys_slist_t list;
static struct item items[6];

static void items_reset(void)
{
	memset(items, 0, sizeof(items));
	for (int i = 0; i < 6; i++) {
		items[i].value = i;
	}
}

void setUp(void)
{
	sys_slist_init(&list);
	items_reset();
}

void tearDown(void) {}

void test_slist_init_and_empty(void)
{
	sys_slist_t l = SYS_SLIST_STATIC_INIT(&l);

	TEST_ASSERT_TRUE(sys_slist_is_empty(&l));
	TEST_ASSERT_NULL(sys_slist_peek_head(&l));
	TEST_ASSERT_NULL(sys_slist_peek_tail(&l));
	TEST_ASSERT_EQUAL_UINT(0, sys_slist_len(&l));
	TEST_ASSERT_TRUE(sys_slist_is_empty(&list));
}

void test_slist_append_order(void)
{
	for (int i = 0; i < 3; i++) {
		sys_slist_append(&list, &items[i].node);
	}
	TEST_ASSERT_EQUAL_PTR(&items[0].node, sys_slist_peek_head(&list));
	TEST_ASSERT_EQUAL_PTR(&items[2].node, sys_slist_peek_tail(&list));
	TEST_ASSERT_EQUAL_UINT(3, sys_slist_len(&list));
}

void test_slist_prepend_order(void)
{
	for (int i = 0; i < 3; i++) {
		sys_slist_prepend(&list, &items[i].node);
	}
	TEST_ASSERT_EQUAL_PTR(&items[2].node, sys_slist_peek_head(&list));
	TEST_ASSERT_EQUAL_PTR(&items[0].node, sys_slist_peek_tail(&list));
}

void test_slist_peek_next(void)
{
	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&list, &items[1].node);
	sys_slist_append(&list, &items[2].node);

	TEST_ASSERT_EQUAL_PTR(&items[1].node, sys_slist_peek_next(&items[0].node));
	TEST_ASSERT_EQUAL_PTR(&items[2].node, sys_slist_peek_next(&items[1].node));
	TEST_ASSERT_NULL(sys_slist_peek_next(&items[2].node));
	TEST_ASSERT_NULL(sys_slist_peek_next(NULL));
}

void test_slist_insert(void)
{
	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&list, &items[1].node);

	/* insert new head */
	sys_slist_insert(&list, NULL, &items[2].node);
	TEST_ASSERT_EQUAL_PTR(&items[2].node, sys_slist_peek_head(&list));

	/* insert after items[0] */
	sys_slist_insert(&list, &items[0].node, &items[3].node);
	TEST_ASSERT_EQUAL_PTR(&items[3].node, sys_slist_peek_next(&items[0].node));
	TEST_ASSERT_EQUAL_UINT(4, sys_slist_len(&list));
}

void test_slist_get_and_get_not_empty(void)
{
	TEST_ASSERT_NULL(sys_slist_get(&list));

	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&list, &items[1].node);

	TEST_ASSERT_EQUAL_PTR(&items[0].node, sys_slist_get_not_empty(&list));
	TEST_ASSERT_EQUAL_PTR(&items[1].node, sys_slist_get(&list));
	TEST_ASSERT_TRUE(sys_slist_is_empty(&list));
}

void test_slist_remove_head_middle_tail(void)
{
	for (int i = 0; i < 3; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	/* head */
	sys_slist_remove(&list, NULL, &items[0].node);
	TEST_ASSERT_EQUAL_PTR(&items[1].node, sys_slist_peek_head(&list));

	/* tail */
	sys_slist_remove(&list, &items[1].node, &items[2].node);
	TEST_ASSERT_EQUAL_PTR(&items[1].node, sys_slist_peek_tail(&list));

	/* only node left: prev must be NULL */
	sys_slist_remove(&list, NULL, &items[1].node);
	TEST_ASSERT_TRUE(sys_slist_is_empty(&list));
}

void test_slist_find_and_find_and_remove(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	TEST_ASSERT_TRUE(sys_slist_find(&list, &items[2].node, NULL));
	TEST_ASSERT_FALSE(sys_slist_find(&list, &items[5].node, NULL));

	sys_snode_t *prev = NULL;

	TEST_ASSERT_TRUE(sys_slist_find(&list, &items[1].node, &prev));
	TEST_ASSERT_EQUAL_PTR(&items[0].node, prev);

	TEST_ASSERT_TRUE(sys_slist_find_and_remove(&list, &items[2].node));
	TEST_ASSERT_FALSE(sys_slist_find(&list, &items[2].node, NULL));
	TEST_ASSERT_EQUAL_UINT(3, sys_slist_len(&list));
	TEST_ASSERT_FALSE(sys_slist_find_and_remove(&list, &items[5].node));
}

void test_slist_append_list(void)
{
	sys_slist_t other = SYS_SLIST_STATIC_INIT(&other);

	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&list, &items[1].node);
	sys_slist_append(&other, &items[2].node);
	sys_slist_append(&other, &items[3].node);

	sys_slist_append_list(&list, &items[2].node, &items[3].node);
	TEST_ASSERT_EQUAL_PTR(&items[3].node, sys_slist_peek_tail(&list));
	TEST_ASSERT_EQUAL_UINT(4, sys_slist_len(&list));
	/* note: append_list grafts the segment; it does not empty the source
	 * list (see merge_slist for that) */
}

void test_slist_merge_slist(void)
{
	sys_slist_t other = SYS_SLIST_STATIC_INIT(&other);

	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&other, &items[1].node);
	sys_slist_append(&other, &items[2].node);

	sys_slist_merge_slist(&list, &other);
	TEST_ASSERT_EQUAL_PTR(&items[0].node, sys_slist_peek_head(&list));
	TEST_ASSERT_EQUAL_PTR(&items[2].node, sys_slist_peek_tail(&list));
	TEST_ASSERT_EQUAL_UINT(3, sys_slist_len(&list));
	TEST_ASSERT_TRUE(sys_slist_is_empty(&other));
}

void test_slist_foreach_node(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	int count = 0;
	sys_snode_t *sn;

	SYS_SLIST_FOR_EACH_NODE(&list, sn) {
		TEST_ASSERT_EQUAL_PTR(&items[count].node, sn);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(4, count);
}

void test_slist_foreach_node_safe_removes_current(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	int count = 0;
	sys_snode_t *sn;
	sys_snode_t *sns;

	SYS_SLIST_FOR_EACH_NODE_SAFE(&list, sn, sns) {
		sys_slist_remove(&list, NULL, sn);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(4, count);
	TEST_ASSERT_TRUE(sys_slist_is_empty(&list));
}

void test_slist_foreach_container(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	int count = 0;
	struct item *cit;

	SYS_SLIST_FOR_EACH_CONTAINER(&list, cit, node) {
		TEST_ASSERT_EQUAL_INT(count, cit->value);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(4, count);
}

void test_slist_foreach_container_safe(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	int count = 0;
	struct item *cit;
	struct item *cits;

	SYS_SLIST_FOR_EACH_CONTAINER_SAFE(&list, cit, cits, node) {
		sys_slist_find_and_remove(&list, &cit->node);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(4, count);
	TEST_ASSERT_TRUE(sys_slist_is_empty(&list));
}

void test_slist_container_accessors(void)
{
	sys_slist_append(&list, &items[0].node);
	sys_slist_append(&list, &items[1].node);

	struct item *head = SYS_SLIST_PEEK_HEAD_CONTAINER(&list, head, node);

	TEST_ASSERT_EQUAL_INT(0, head->value);
	struct item *tail = SYS_SLIST_PEEK_TAIL_CONTAINER(&list, tail, node);

	TEST_ASSERT_EQUAL_INT(1, tail->value);
	struct item *next = SYS_SLIST_PEEK_NEXT_CONTAINER(head, node);

	TEST_ASSERT_EQUAL_INT(1, next->value);
	TEST_ASSERT_NULL(SYS_SLIST_PEEK_NEXT_CONTAINER(tail, node));
}

void test_slist_iterate_from_node(void)
{
	for (int i = 0; i < 4; i++) {
		sys_slist_append(&list, &items[i].node);
	}

	sys_snode_t *sn = &items[2].node;
	int count = 0;

	/* iteration starts at the node AFTER the given one */
	SYS_SLIST_ITERATE_FROM_NODE(&list, sn) {
		count++;
	}
	TEST_ASSERT_EQUAL_INT(1, count);

	sn = NULL;
	count = 0;
	SYS_SLIST_ITERATE_FROM_NODE(&list, sn) {
		count++;
	}
	TEST_ASSERT_EQUAL_INT(4, count);
}

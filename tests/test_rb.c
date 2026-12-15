/* red/black tree component tests (sys/rb.h + lib/utils/rb.c). */
#include <string.h>
#include <unity.h>
#include <zep/sys/rb.h>

struct rb_item {
	int key;
	struct rbnode node;
};

static struct rbtree tree;
static struct rb_item elems[32];

static bool item_lessthan(struct rbnode *a, struct rbnode *b)
{
	struct rb_item *ia = CONTAINER_OF(a, struct rb_item, node);
	struct rb_item *ib = CONTAINER_OF(b, struct rb_item, node);

	return ia->key < ib->key;
}

static int walk_keys[32];
static int walk_idx;

static void visit_collect(struct rbnode *node, void *cookie)
{
	ARG_UNUSED(cookie);
	struct rb_item *it = CONTAINER_OF(node, struct rb_item, node);

	walk_keys[walk_idx++] = it->key;
}

static void elems_reset(void)
{
	memset(elems, 0, sizeof(elems));
	for (int i = 0; i < 32; i++) {
		elems[i].key = i;
	}
}

void setUp(void)
{
	memset(&tree, 0, sizeof(tree));
	tree.lessthan_fn = item_lessthan;
	elems_reset();
}

void tearDown(void) {}

void test_rb_insert_and_minmax(void)
{
	struct rbtree t = {
		.lessthan_fn = item_lessthan,
	};

	rb_insert(&t, &elems[20].node);
	rb_insert(&t, &elems[5].node);
	rb_insert(&t, &elems[31].node);
	rb_insert(&t, &elems[0].node);

	struct rb_item *min = CONTAINER_OF(rb_get_min(&t), struct rb_item, node);
	struct rb_item *max = CONTAINER_OF(rb_get_max(&t), struct rb_item, node);

	TEST_ASSERT_EQUAL_INT(0, min->key);
	TEST_ASSERT_EQUAL_INT(31, max->key);
}

void test_rb_insert_shuffled_walk_sorted(void)
{
	static const int order[] = {
		17, 3, 15, 1, 9, 10, 12, 6, 11, 18,
		0, 5, 19, 7, 13, 4, 16, 14, 8, 2,
	};
	struct rbtree t = {
		.lessthan_fn = item_lessthan,
	};

	for (int i = 0; i < 20; i++) {
		rb_insert(&t, &elems[order[i]].node);
	}

	/* rb_walk visits in sorted order */
	walk_idx = 0;
	rb_walk(&t, visit_collect, NULL);

	for (int i = 0; i < 20; i++) {
		TEST_ASSERT_EQUAL_INT(i, walk_keys[i]);
	}
	TEST_ASSERT_EQUAL_INT(20, walk_idx);
}

void test_rb_contains(void)
{
	rb_insert(&tree, &elems[10].node);
	rb_insert(&tree, &elems[20].node);

	TEST_ASSERT_TRUE(rb_contains(&tree, &elems[10].node));
	TEST_ASSERT_TRUE(rb_contains(&tree, &elems[20].node));
	TEST_ASSERT_FALSE(rb_contains(&tree, &elems[11].node));
}

void test_rb_remove(void)
{
	for (int i = 0; i < 20; i++) {
		rb_insert(&tree, &elems[i].node);
	}

	rb_remove(&tree, &elems[0].node);
	TEST_ASSERT_FALSE(rb_contains(&tree, &elems[0].node));

	rb_remove(&tree, &elems[19].node);
	TEST_ASSERT_FALSE(rb_contains(&tree, &elems[19].node));

	rb_remove(&tree, &elems[10].node);
	TEST_ASSERT_FALSE(rb_contains(&tree, &elems[10].node));

	struct rb_item *min = CONTAINER_OF(rb_get_min(&tree), struct rb_item, node);
	struct rb_item *max = CONTAINER_OF(rb_get_max(&tree), struct rb_item, node);

	TEST_ASSERT_EQUAL_INT(1, min->key);
	TEST_ASSERT_EQUAL_INT(18, max->key);
}

void test_rb_foreach_macro(void)
{
	for (int i = 0; i < 10; i++) {
		rb_insert(&tree, &elems[i].node);
	}

	int count = 0;
	struct rbnode *node;

	RB_FOR_EACH(&tree, node) {
		struct rb_item *it = CONTAINER_OF(node, struct rb_item, node);

		TEST_ASSERT_EQUAL_INT(count, it->key);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(10, count);
}

void test_rb_foreach_container_macro(void)
{
	for (int i = 0; i < 10; i++) {
		rb_insert(&tree, &elems[i].node);
	}

	int count = 0;
	struct rb_item *it;

	RB_FOR_EACH_CONTAINER(&tree, it, node) {
		TEST_ASSERT_EQUAL_INT(count, it->key);
		count++;
	}
	TEST_ASSERT_EQUAL_INT(10, count);
}

void test_rb_remove_all_then_foreach_empty(void)
{
	for (int i = 0; i < 16; i++) {
		rb_insert(&tree, &elems[i].node);
	}
	for (int i = 0; i < 16; i++) {
		rb_remove(&tree, &elems[i].node);
	}

	int count = 0;
	struct rbnode *node;

	RB_FOR_EACH(&tree, node) {
		count++;
	}
	TEST_ASSERT_EQUAL_INT(0, count);
	TEST_ASSERT_NULL(rb_get_min(&tree));
	TEST_ASSERT_NULL(rb_get_max(&tree));
}

void test_rb_z_helpers(void)
{
	rb_insert(&tree, &elems[1].node);
	rb_insert(&tree, &elems[0].node);
	rb_insert(&tree, &elems[2].node);

	/* root is the middle key after balancing */
	struct rbnode *root = tree.root;

	TEST_ASSERT_EQUAL_PTR(&elems[1].node, root);
	/* children accessible via z_rb_child */
	TEST_ASSERT_EQUAL_PTR(&elems[0].node, z_rb_child(root, 0));
	TEST_ASSERT_EQUAL_PTR(&elems[2].node, z_rb_child(root, 1));
	/* root must be black */
	TEST_ASSERT_EQUAL_INT(1, z_rb_is_black(root));
}

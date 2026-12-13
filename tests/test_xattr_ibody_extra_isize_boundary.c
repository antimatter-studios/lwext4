/* SPDX-License-Identifier: BSD-3-Clause */

/*
 * An i_extra_isize that leaves room for the xattr header but not the
 * required end marker (scheduled fuzzing issue #233). The old size check
 * accepted this value, then xattr initialization placed the first entry at
 * the end of the inode. ext4_xattr_ibody_find_entry() rejected it and left
 * an empty search context; ext4_xattr_set_entry() dereferenced its NULL
 * first entry. The xattr should instead be stored in an external block.
 */

#include "test_util.h"

#include <string.h>

#define F TEST_MP "a.txt"

int main(int argc, char **argv)
{
	const char *image = test_image_arg(argc, argv);
	char buf[16];
	size_t len = 0;

	TEST_ASSERT_EQ(EOK, test_mount(image, false));
	TEST_ASSERT_EQ(EOK, ext4_setxattr(F, "user.x", 6, "value", 5));
	TEST_ASSERT_EQ(EOK,
		       ext4_getxattr(F, "user.x", 6, buf, sizeof(buf), &len));
	TEST_ASSERT_EQ(5, len);
	TEST_ASSERT(memcmp(buf, "value", len) == 0);
	test_umount();
	return 0;
}

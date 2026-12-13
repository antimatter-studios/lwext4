# SPDX-License-Identifier: BSD-3-Clause
# A 256-byte inode whose extra area holds the xattr header exactly, but has
# no room for the four-byte first-entry terminator. This must use an xattr
# block when a new attribute is set.
dir="$1.d"
mkdir -p "$dir"
echo file >"$dir/a.txt"
lwext4_mke2fs -t ext4 -b 1024 -I 256 -O ^has_journal,^metadata_csum \
	-d "$dir" "$1" 8M
ino=$(debugfs -R 'stat /a.txt' "$1" 2>/dev/null |
	sed -n 's/^Inode: \([0-9][0-9]*\).*/\1/p')
[ -n "$ino" ]
debugfs -w -R "set_inode_field <$ino> extra_isize 124" "$1" \
	>/dev/null 2>&1

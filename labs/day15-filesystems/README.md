# Day 15: File Systems

## Read
- OSTEP ch 39–42 (Files and directories, FS implementation, FFS, Crash consistency/journaling)
- The Linux VFS: `struct inode`, `struct dentry`, `struct file`, `struct super_block`
- The page cache and `fsync`

## Build
1. `mytree.c`: a recursive `tree`/`du` clone using `opendir`/`readdir`/`lstat`. Handle symlinks
   and hard links (count each inode once).
2. Create a small ext4 image and inspect inodes with `debugfs`:
   ```
   dd if=/dev/zero of=fs.img bs=1M count=64 && mkfs.ext4 fs.img
   debugfs fs.img   # then: stats, ls -l, stat <inode>
   ```
3. Stretch: `memfs.c`, a tiny in-memory filesystem using **FUSE**
   (`pkg-config fuse3 --cflags --libs`). Implement getattr, readdir, read, write and create.

## Done when
- [ ] You can explain what happens on disk when you `rm` a file that another process still has open
- [ ] You can explain the difference between a hard link and a symlink at the inode level

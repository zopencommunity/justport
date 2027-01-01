# justport patches

## zos.patch (auto-applied at clone)
- `[patch.crates-io]` overlays with `@RUST_OVERLAYS@` placeholders:
  libc, getrandom 0.4 (rand 0.10) + getrandom 0.2 (uuid 1.11), nix
  (User struct GNU passwd fields cfg'd out; features.rs zos branch;
  setgroups routed to the c_int branch; getgrouplist stub), sha2 0.11
  (with #![feature(slice_as_chunks)] - rustc 1.86 vs edition-2024)
- clap `wrap_help` dropped (terminal_size -> rustix, no z/OS support)
- blake3 `mmap` feature dropped (memmap2 needs dirent.d_type); the two
  `update_mmap_rayon` call sites rewritten to read+update_rayon
- tempfile pinned `=3.3.0` (3.5+ depends on rustix)
- uuid pinned `=1.11.0` (newer uses const eq_ignore_ascii_case, unstable on 1.86)
- `#![feature(let_chains)]` + `#![feature(file_lock)]` in lib.rs/main.rs

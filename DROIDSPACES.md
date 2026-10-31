# Droidspaces support for Cybertron v19 (hanoip / liber)

This tree is the Cybertron kernel (`v19` branch, `v19.5-1-g2498c1966210`) with the
kernel-side requirements for [Droidspaces](https://github.com/ravindu644/Droidspaces-OSS)
applied, following the official guide:
`Documentation/Kernel-Configuration.md` (non-GKI path, kernels 3.18–4.19).

Device: Motorola Moto G40/G60 (`hanoip`) and One Fusion+ (`liber`), kernel 4.14.357.

## What was changed

1. **`arch/arm64/configs/vendor/hanoip_defconfig`** and **`liber_defconfig`**
   - turned on: `SYSVIPC`, `POSIX_MQUEUE`, `PID_NS`, `IPC_NS`, `USER_NS`,
     `CGROUP_DEVICE`, `CGROUP_NET_PRIO`, `CFS_BANDWIDTH`, `CGROUP_PIDS`,
     `DEVTMPFS`, `BRIDGE_NETFILTER`, `NF_TABLES`,
     `NETFILTER_XT_MATCH_ADDRTYPE`, `NF_CT_NETLINK`, `IP6_NF_NAT`,
     `IP6_NF_TARGET_MASQUERADE`, `NF_NAT_IPV6`, `MACVLAN`
   - appended: `CONFIG_IPC_NS`, `CONFIG_IP6_NF_TARGET_MASQUERADE`
     plus the optional UFW/Fail2Ban block (`IP_SET`, `IP_SET_HASH_IP`,
     `IP_SET_HASH_NET`, `NETFILTER_XT_SET`, `NETFILTER_XT_TARGET_NFLOG`,
     `NETFILTER_NETLINK_*`, `NETFILTER_XT_MATCH_*`)
   - everything else required (`NAMESPACES`, `NET_NS`, `VETH`, `BRIDGE`,
     `CGROUPS`, `MEMCG`, `MEMCG_SWAP`, `OVERLAY_FS`, `SECCOMP(_FILTER)`,
     `TMPFS_XATTR`, `TMPFS_POSIX_ACL`, ext4/loop/FUSE/TUN, …) was already on.
2. **`kernel/cgroup/cgroup.c`**: applied
   `02.fix_restore cgroup file prefix handling .patch` from the Droidspaces
   non-GKI patch set (restores the `<subsys>.<file>` links that LXC-style
   runtimes expect).
3. **`01.fix_kernel_panic_in_xt_qtaguid.patch`**: not applicable — this tree
   has no `net/netfilter/xt_qtaguid.c` at all, so the panic it fixes cannot
   happen here.

Symbols that do not exist on 4.14 were mapped to their 4.14 equivalents or
dropped: `NETFILTER_XT_TARGET_MASQUERADE` → `IP_NF_TARGET_MASQUERADE`
(already on), `NF_CONNTRACK_NETLINK` → `NF_CT_NETLINK`, `IP_SET` is a
`menuconfig`, `FW_LOADER_COMPRESS` and `IP_NF_TARGET_ULOG` do not exist.

## Build

With the repo's script (x86_64 host, downloads Neutron-Clang + ARM GCC):

```bash
./cyber.sh hanoip        # or: ./cyber.sh liber
```

Manual build (any host with clang/lld for aarch64):

```bash
export ARCH=arm64
make O=out ARCH=arm64 LLVM=1 LLVM_IAS=1 \
     CC=clang LD=ld.lld AR=llvm-ar NM=llvm-nm \
     OBJCOPY=llvm-objcopy OBJDUMP=llvm-objdump STRIP=llvm-strip READELF=llvm-readelf \
     CLANG_TRIPLE=aarch64-linux-gnu- CROSS_COMPILE=aarch64-linux-gnu- \
     vendor/hanoip_defconfig
make -j"$(nproc)" O=out ARCH=arm64 LLVM=1 LLVM_IAS=1 \
     CC=clang LD=ld.lld AR=llvm-ar NM=llvm-nm \
     OBJCOPY=llvm-objcopy OBJDUMP=llvm-objdump STRIP=llvm-strip READELF=llvm-readelf \
     CLANG_TRIPLE=aarch64-linux-gnu- CROSS_COMPILE=aarch64-linux-gnu- \
     Image.gz dtbs modules
```

Output: `out/arch/arm64/boot/Image.gz`, `out/arch/arm64/boot/dts/qcom/…`,
modules in `out/…`.

## Verify after flashing

```bash
adb shell 'droidspaces check'          # "must have" + "recommended" should pass
adb shell 'cat /proc/cgroups'          # memory/cpu/pids enabled
adb shell 'zcat /proc/config.gz | grep -E "PID_NS|IPC_NS|SYSVIPC|DEVTMPFS"'
```

In the app: **Settings → Requirements → Check Requirements**.

## Known limits on 4.14 (from the Droidspaces docs)

- **systemd 258+ does not boot** on kernels older than 5.4 (it requires
  `clone3`/`openat2`). Use Debian 12/13, Ubuntu 22.04/24.04, Alpine/OpenRC or
  Void/runit.
- A kernel bug in `grab_super()` makes systemd service sandboxing
  (`PrivateTmp`, `ProtectSystem`) hang on 4.14. The fix is upstream; this tree
  does not carry it. Avoid those sandbox directives, or use a sparse image
  rootfs.
- OverlayFS refuses f2fs as a lower layer on most Android kernels: volatile
  mode needs a sparse image (ext4) rootfs.
- Root: Magisk works; KernelSU would need this same tree with
  `drivers/kernelsu` + manual VFS hooks (kprobes are broken on this 4.14).

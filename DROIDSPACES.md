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

## Verified on device (2026-10-31)

Built with clang 18.1.3 + LLD 18.1.3 (Ubuntu, aarch64 container), flashed into
`boot_b` by repacking the Magisk-patched boot image with `magiskboot`.

```
Linux version 4.14.357-openela-Cybertron-v19.5-g2498c1966210
(droidspaces@cybertron) #2 SMP PREEMPT ... clang 18.1.3
```

`droidspaces check` (v7.1.0) on the running kernel:

```
[MUST HAVE]   root, PID/mount/UTS/IPC namespaces, pivot_root, /proc, /sys,
              seccomp ................................ all OK
[RECOMMENDED] epoll, signalfd, PTY, devpts, loop, ext4, cgroup v2,
              cgroup namespace, devtmpfs ............. all OK
[OPTIONAL]    FUSE, TUN, overlayfs, netns, bridge, veth, macvlan,
              IPv6 NAT, memory/swap/CPU/process limits,
              user namespaces ........................ all OK
```

### /proc/config.gz is intentionally the stock config

This tree builds `kernel/config_data.gz` from
`arch/arm64/configs/stock/hanoip-stock_defconfig` (see `kernel/Makefile`), not
from `.config`. So `/proc/config.gz` reports a `4.14.190` Motorola config where
`PID_NS`, `SYSVIPC`, `DEVTMPFS` etc. look disabled, even though they are
compiled in. Do not use it to verify this build; probe the running kernel
(`droidspaces check`, `/proc/self/ns/`, `/proc/cgroups`, `dmesg | grep devtmpfs`).

### Flash recipe (A/B, Magisk already installed)

```bash
adb push out/arch/arm64/boot/Image /sdcard/Download/Image-droidspaces
adb shell 'su -c "cd /data/local/tmp && mkdir -p repack && cd repack && \
  dd if=/dev/block/by-name/boot_b of=boot_current.img && \
  /data/adb/magisk/magiskboot unpack boot_current.img && \
  cp /sdcard/Download/Image-droidspaces kernel && \
  /data/adb/magisk/magiskboot repack boot_current.img new-boot.img && \
  dd if=new-boot.img of=/dev/block/by-name/boot_b && sync"'
```

Keep a copy of the previous boot image; `fastboot flash boot_b <backup>` is the
way back. The repacked image must fit the 64 MiB `boot_b` partition — the
current build leaves about 648 KiB of headroom.

> Note: the localversion is pinned to `-Cybertron-v19.5-g2498c1966210` on
> purpose. The prebuilt vendor modules (`fpc1020_mmi.ko`, `fpsensor_spi_tee.ko`)
> carry that vermagic and refuse to load otherwise (`CONFIG_MODVERSIONS` and
> `CONFIG_MODULE_SIG` are off, so vermagic is the only check).

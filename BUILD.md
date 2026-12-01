# Build — Cybertron v20.5 (hanoip)

Fork pessoal de `cool585/android_kernel_motorola_sm6150` com a camada local
(KernelSU 32737, SUSFS, qcacld inject, NetHunter, drivers USB Wi-Fi) e com
**KernelSU e os blobs de firmware versionados** — um clone limpo compila sem
passos extras.

## Requisitos

Debian/Ubuntu recente com:

```sh
sudo apt-get install -y clang lld llvm flex bison bc libssl-dev libelf-dev \
                        binutils-aarch64-linux-gnu make git ccache
```

Validado com **clang 19.1.7 + lld 19** (Debian 13). O build de referência
(`#29`) usou clang 18.1.3; a versão do compilador muda o binário final.

## Build

```sh
export ARCH=arm64
export KBUILD_BUILD_VERSION=30                  # número do build
export KBUILD_BUILD_TIMESTAMP="$(date -u '+%a %b %e %H:%M:%S UTC %Y')"

# 1. config: use o defconfig do device...
make O=out vendor/hanoip_defconfig
#    ...ou reproduza exatamente um build conhecido (config versionado):
# cp config-29.txt out/.config        # antes do primeiro make

# 2. compilar
make O=out ARCH=arm64 LLVM=1 LLVM_IAS=1 \
     CROSS_COMPILE=aarch64-linux-gnu- CC=clang CLANG_TRIPLE=aarch64-linux-gnu- \
     LD=ld.lld AR=llvm-ar NM=llvm-nm OBJCOPY=llvm-objcopy \
     OBJDUMP=llvm-objdump STRIP=llvm-strip \
     -j"$(nproc)" Image
```

Saída: `out/arch/arm64/boot/Image`.

Tempo de referência (4 vCPU / 8 GB, LTO full): **~9 min** do zero, **~1 min**
incremental.

Se o clang novo reclamar de diagnósticos que viraram erro, adicione:

```sh
KCFLAGS="-Wno-error=implicit-function-declaration -Wno-error=implicit-int \
         -Wno-error=int-conversion -Wno-error=incompatible-pointer-types \
         -Wno-error=incompatible-function-pointer-types -Wno-error=return-mismatch"
```

## Empacotar boot.img

O kernel é empacotado sobre o header/ramdisk/DTB de um boot existente, trocando
só o kernel (fluxo com `magiskboot`):

```sh
BASE=boot-base.img KERNEL=out/arch/arm64/boot/Image \
OUT=boot-v20.5-post-30.img ./pack.sh
```

Verifique o kernel interno descompactando o boot image: ele deve ter o mesmo
sha256 do `Image` usado e a string `#<build>` em `/proc/version`.

## Firmware

`CONFIG_EXTRA_FIRMWARE` do hanoip referencia 28 arquivos em `firmware/`
(ath9k_htc, carl9170, rt2870, mt7601u, mt7662, rtlwifi, rtw88, rtl_bt,
mediatek, apnv11, apbtfw11). Eles **são versionados neste fork**; se algum
faltar, o build falha em `make ... firmware` com
`No rule to make target 'firmware/...'`.

## KernelSU

Vendorizado em `KernelSU/` (commit `35a69616` sobre o fork de `3f42599f`,
KSU 32737) em vez de submodule, para que `git clone` baste. O hook
`faccessat2` fica em `KernelSU/kernel/hook/syscall_table_hook_arm64.c` e
`drivers/kernelsu` aponta para `../KernelSU/kernel`.

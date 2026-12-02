# selfMadeOS
勉強用

## 設計方針

1. Linuxなど既存OSのカーネルコードに依存しない。<br>
2. UEFIから独自カーネルを起動する。<br>
3. カーネルはC++を主体として実装する。<br>
4. ハードウェア依存処理はx86_64用のコードに分離する。<br>
5. カーネル内部の各機能はモジュール化する。<br>
6. 最初はシングルCPU・シングルコアを前提に実装する。<br>
7. 仮想マシン上で動作確認してから実機対応を進める。<br>
8. GUIは実装せず、CUIを中心とする。<br>

## DevEnvパッケージ
ビルドに必要なもの
```
sudo pacman -S --needed \
    base-devel \
    git \
    python \
    nasm \
    acpica \
    gdb \
    qemu-system-x86 \
    edk2-ovmf \
    dosfstools \
    mtools \
    xorriso \
    gptfdisk \
    elfutils
```

## ディレクトリつりー
```
.
├── build
│   ├── esp
│   │   └── EFI
│   │       └── BOOT
│   │           └── BOOTX64.EFI
│   └── uefi
│       └── OVMF_VARS.fd
├── MyOSPkg
│   ├── Boot
│   │   └── Loader
│   │       ├── Loader.c
│   │       └── Loader.inf
│   ├── Include
│   │   └── MyOS
│   ├── MyOSPkg.dec
│   └── MyOSPkg.dsc
└── README.md

11 directories, 7 files
```
`build/`はビルドしたもの専用、中身の殆どはgitignore非追跡 <br>
`MyOSPkg/` はedk2にこのディレクトリを指すシンボリックリンクを立てる。

## edk2について

リポジトリを落としたら
`git submodule update --init --recursive`

その後
`make -c BaseTools`

その後edk2の中の
`edksetup.sh`
をsourceで実行

### edk2ビルド

edk2で

`build -p [.dscへのパス] -a X64 -t GCC`

## qemuでuefi実行、現状bootloader

edk2の`OVMF_VARS.fd`を`boot/uefi/`に置く
```
qemu-system-x86_64 \
    -machine q35 \
    -m 1024 \
    -drive if=pflash,format=raw,readonly=on,file=/usr/share/edk2/x64/OVMF_CODE.4m.fd \
    -drive if=pflash,format=raw,file=OVMF_VARS.fd \
    -drive format=raw,file=fat:rw:../esp
```
このとき、`/esp`より下のディレクトリはリムーバブルメディアである。